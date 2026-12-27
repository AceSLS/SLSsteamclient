#include "apps.hpp"

#include "../input.hpp"
#include "../utils.hpp"

#include <algorithm>
#include <cstring>
#include <unordered_map>


App_t::App_t(const GameId_t gameId) : gameId(gameId)
{
	name = Apps::getName(gameId);
}

bool DownloadInfo_t::update()
{
	memset(&info, 0, sizeof(info));

	if (!Steam::appMan->getUpdateInfo(gameId, &info))
	{
		return false;
	}

	stateFlags = Steam::appMan->getAppInstallState(gameId);
	downloadQueueIndex = Steam::appMan->getAppDownloadQueueIndex(gameId);

	return true;
}

Library_t::Library_t(const uint32_t index) : index(index)
{
	const auto labelSize = Steam::appMan->getLibraryFolderLabel(index, nullptr, 0);
	const auto pathSize = Steam::appMan->getLibraryFolderPath(index, nullptr, 0);

	//Reserve space for \0
	label.resize(labelSize + 1);
	path.resize(pathSize + 1);

	Steam::appMan->getLibraryFolderLabel(index, label.data(), label.size());
	Steam::appMan->getLibraryFolderPath(index, path.data(), path.size());

	label.resize(labelSize);
	path.resize(pathSize);
}

CTaskSyncCloud::CTaskSyncCloud(const AppId_t appId, const ERemoteStorageSyncDirection direction) : appId(appId), direction(direction) {}

bool CTaskSyncCloud::run()
{
	const ERemoteStorageSyncFlags flags =
		direction == ERemoteStorageSyncDirection::Up
		? ERemoteStorageSyncFlags::ACExit : ERemoteStorageSyncFlags::ACLaunch;

	if (!Steam::storage->isCloudEnabledForAccount() || !Steam::storage->isCloudEnabledForApp(appId))
	{
		Input::print("Cloud disabled for %u. Skipping\n", appId);
		__completed = true;
		goto done;
	}

	uint64_t quota, maxFiles;

	//No quota usually means cloud is disabled
	if (!Steam::storage->getQuota(appId, &quota, &maxFiles))
	{
		Input::print("Failed to get quota for %u! Skipping\n", appId);
		__completed = true;
		goto done;
	}

	if (!Steam::storage->synchronizeApp(appId, direction, flags))
	{
		Input::print("Failed to synchronize cloud for %u!\n", appId);
		__failed = true;
	}
	else
	{
		Input::print("Started cloud sync for %u\n", appId);
		__waitingForCallback = true;
	}

done:
	CTask::run();
	return true;
}

bool CTaskSyncCloud::onCallback(const CCallback& cb)
{
	if (direction == ERemoteStorageSyncDirection::Down && cb.type != ECallback::RemoteStorageAppSyncedClient)
	{
		return false;
	}
	else if (direction == ERemoteStorageSyncDirection::Up && cb.type != ECallback::RemoteStorageAppSyncedServer)
	{
		return false;
	}

	const auto syncCb = reinterpret_cast<const RemoteStorageSynced_t*>(cb.callback);
	if (syncCb->appId != appId)
	{
		return false;
	}

	if (syncCb->result == EResult::OK)
	{
		__completed = true;
	}
	else
	{
		__failed = true;
	}

	Input::print("Cloud sync for %u %s\n", appId, EResult_ToString(syncCb->result));

	CTask::run();
	return true;
}

CTaskLaunchApp::CTaskLaunchApp(const AppId_t appId, const int32_t launchOption) : appId(appId), launchOption(launchOption) { }

bool CTaskLaunchApp::run()
{
	const CGameId gameId(appId);
	uint32_t option = 0;

	if (launchOption == -1)
	{
		uint32_t options[Apps::MAX_LAUNCH_OPTIONS];
		const steamsize_t num = Steam::apps->getAvailableLaunchOptions(appId, options, Apps::MAX_LAUNCH_OPTIONS);

		if (!num)
		{
			Input::print("No launch options for %u found!\n", appId);
			goto failed;
		}

		option = options[0];
	}
	else
	{
		option = launchOption;
	}

	launchHandle = Steam::appMan->launchApp(&gameId, option, 100, "");

	if (!launchHandle)
	{
		Input::print("Failed to launch app %u!\n", appId);
		goto failed;
	}

	Input::print("Launching %u with launch option %u\n", appId, option);
	__waitingForAPICallResult = true;
	goto done;

failed:
	__failed = true;

done:
	CTask::run();
	return true;
}

bool CTaskLaunchApp::onAPICallResult()
{
	auto failed = false;

	if (!Steam::utils->isAPICallCompleted(launchHandle, &failed) && failed)
	{
		return false;
	}

	AppLaunchResult_t result { };

	if (failed)
	{
		const auto reason = Steam::utils->getAPICallFailureReason(launchHandle);
		Input::print("Launch app failed with reason %u!\n", static_cast<uint32_t>(reason));
		goto failed;
	}

	if (!Steam::utils->getAPIcallResult(launchHandle, &result, sizeof(result), EAPICall::LaunchApp, &failed))
	{
		Input::print("Failed to get API call result for app launch of %u!\n", appId);
		goto failed;
	}

	if (result.error != EAppUpdateError::NoError)
	{
		Input::print("App launch failed for %u with %s\n", appId, EAppUpdateError_ToString(result.error));
		goto failed;
	}

	__waitingForCallback = true;
	goto done;

failed:
	__failed = true;

done:
	CTask::onAPICallResult();
	return true;
}

bool CTaskLaunchApp::onCallback(const CCallback& cb)
{
	if (cb.type != ECallback::GameProcessListChange)
	{
		return false;
	}

	const auto gpcCb = reinterpret_cast<const GameProcessListChanged_t*>(cb.callback);
	if (gpcCb->gameId != appId)
	{
		return false;
	}

	auto isRunning = false;

	const auto numGames = Steam::user->getNumRunningGames();
	for (auto i = 0u; i < numGames; i++)
	{
		const auto game = Steam::user->getRunningGameId(i);
		if (game.appId == appId)
		{
			isRunning = true;
		}
	}

	if (isRunning)
	{
		return false;
	}

	Input::print("Game %lu stopped!\n", gpcCb->gameId);
	__completed = true;
	return true;
}

CTaskUpdateTicket::CTaskUpdateTicket(const AppId_t appId) : appId(appId) { }

bool CTaskUpdateTicket::run()
{
	if (Steam::user->updateAppOwnershipTicket(appId, true))
	{
		Input::print("Requested AppTicket for %u\n", appId);
		__waitingForCallback = true;
	}
	else
	{
		__completed = true;
	}

	CTask::run();
	return true;
}

bool CTaskUpdateTicket::onCallback(const CCallback& cb)
{
	if (cb.type != ECallback::AppOwnershipTicketReceived)
	{
		return false;
	}

	const auto ticketCb = reinterpret_cast<const AppOwnershipTicketReceived_t*>(cb.callback);
	if (ticketCb->appId != appId)
	{
		return false;
	}

	//Steam does not check the result, and we shouldn't either
	//if (ticketCb->result == EResult::OK)
	//{
	//	__completed = true;
	//}
	//else
	//{
	//	__failed = true;
	//}

	Input::print("Update AppOwnershipTicket for %u %s\n", ticketCb->appId, EResult_ToString(ticketCb->result));

	__completed = true;
	return true;
}

CTaskListLaunchApp::CTaskListLaunchApp(const AppId_t appId, const int32_t launchOption) : appId(appId), launchOption(launchOption)
{
	tasks.emplace_back(std::make_shared<CTaskUpdateTicket>(appId));
	tasks.emplace_back(std::make_shared<CTaskSyncCloud>(appId, ERemoteStorageSyncDirection::Down));
	tasks.emplace_back(std::make_shared<CTaskLaunchApp>(appId, launchOption));
	tasks.emplace_back(std::make_shared<CTaskSyncCloud>(appId, ERemoteStorageSyncDirection::Up));
}

std::vector<App_t> Apps::getApps(const bool installedOnly)
{
	std::vector<AppId_t> appIds;

	if (installedOnly)
	{
		appIds.resize(Steam::appMan->getNumInstalledApps());
		Steam::appMan->getInstalledApps(appIds.data(), appIds.size());
	}
	else
	{
		const auto size = Steam::user->getSubscribedApps(nullptr, 0, false);
		appIds.resize(size);
		Steam::user->getSubscribedApps(appIds.data(), appIds.size(), false);
	}

	std::vector<App_t> apps;

	for (const auto& appId : appIds)
	{
		apps.emplace_back(appId);
	}

	std::sort(apps.begin(), apps.end(), [](const App_t& lhs, const App_t& rhs)
	{
		const auto lname = Utils::tolower(lhs.name);
		const auto rname = Utils::tolower(rhs.name);

		return lname < rname;
	});

	return apps;
}

bool Apps::getDownloadInfo(const AppId_t appId, DownloadInfo_t& info)
{
	info = DownloadInfo_t(appId);
	return info.update();
}

std::vector<LaunchOption_t> Apps::getLaunchOptions(const AppId_t appId)
{
	uint32_t optionNums[MAX_LAUNCH_OPTIONS];
	const auto num = Steam::apps->getAvailableLaunchOptions(appId, optionNums, MAX_LAUNCH_OPTIONS);

	std::vector<LaunchOption_t> options;

	for (auto i = 0u; i < num; i++)
	{
		const auto& option = optionNums[i];
		const auto exeKey = "config/launch/" + std::to_string(option) + "/executable";
		const auto descKey = "config/launch/" + std::to_string(option) + "/description";
		const auto typeKey = "config/launch/" + std::to_string(option) + "/type";

		char exe[128];
		char desc[256] { };

		if (Steam::apps->getAppData(appId, exeKey.c_str(), exe, sizeof(exe)) < 1)
		{
			continue;
		}

		if (Steam::apps->getAppData(appId, descKey.c_str(), desc, sizeof(desc)) < 1)
		{
			Steam::apps->getAppData(appId, typeKey.c_str(), desc, sizeof(desc));
		}

		options.emplace_back(option, std::move(exe), std::move(desc));
	}

	return options;
}

std::vector<Library_t> Apps::getLibraries()
{
	std::vector<Library_t> libraries;

	for (auto i = 0u; i < Steam::appMan->getNumLibraryFolders(); i++)
	{
		libraries.emplace_back(i);
	}

	return libraries;
}

std::string Apps::getName(const AppId_t appId)
{
	constexpr const char* NAME_KEY = "common/name";

	static std::unordered_map<AppId_t, std::string> cache;

	if (!cache.contains(appId))
	{
		char nameBuf[MAX_TITLE_LENGTH];

		if (Steam::apps->getAppData(appId, NAME_KEY, nameBuf, MAX_TITLE_LENGTH) < 1)
		{
			snprintf(nameBuf, sizeof(nameBuf), "UnknownApp_%u", appId);
		}

		cache[appId] = nameBuf;
	}

	return cache.at(appId);
}

bool Apps::launchApp(const GameId_t gameId, const int32_t launchOption)
{
	//TODO: Add handling for non-steam games
	Tasks::addTask(std::make_shared<CTaskListLaunchApp>(gameId, launchOption));
	return true;
}

bool Apps::syncCloud(const AppId_t appId, const ERemoteStorageSyncDirection direction)
{
	if (!Steam::user->isSubscribed(appId))
	{
		Input::print("Not subscribed to %u!\n", appId);
		return false;
	}

	Tasks::addTask(std::make_shared<CTaskSyncCloud>(appId, direction));
	return true;
}
