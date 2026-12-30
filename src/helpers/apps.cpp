#include "apps.hpp"

#include "../io.hpp"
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

Task_t Apps::launchApp(const App_t& app, const LaunchOption_t& launchOption)
{
	if (launchOption.index != -1)
	{
		co_await asyncLaunchApp(app, launchOption);
		co_return;
	}

	const auto options = getLaunchOptions(app.gameId);
	if (options.size() < 1)
	{
		IO::print("Failed to get default launch option for %s!\n", app.name.c_str());
		co_return;
	}

	co_await asyncLaunchApp(app.gameId, options[0]);
}

Task_t Apps::syncCloud(const App_t& app, const ERemoteStorageSyncDirection direction)
{
	co_await asyncSyncCloud(app, direction);
}

SymmetricTask_t<EResult> Apps::asyncSyncCloud(const App_t app, const ERemoteStorageSyncDirection direction)
{
	if (!Steam::storage->isCloudEnabledForAccount())
	{
		IO::print("Cloud is disabled globally. Skipping sync\n");
		co_return EResult::OK;
	}

	if (!Steam::storage->isCloudEnabledForApp(app.gameId))
	{
		IO::print("Cloud is disabled for %s. Skipping sync\n", app.name.c_str());
		co_return EResult::OK;
	}

	uint64_t quota, files;
	if (!Steam::storage->getQuota(app.gameId, &quota, &files) || !quota)
	{
		IO::print("Failed to get remote storage quota for %s. Skipping sync\n", app.name.c_str());
		co_return EResult::OK;
	}

	const auto type = direction == ERemoteStorageSyncDirection::Down ? ECallback::RemoteStorageAppSyncedClient : ECallback::RemoteStorageAppSyncedServer;
	const auto flags = direction == ERemoteStorageSyncDirection::Down ? ERemoteStorageSyncFlags::ACLaunch : ERemoteStorageSyncFlags::ACExit;

	if (!Steam::storage->synchronizeApp(app.gameId, direction, flags))
	{
		IO::print("Failed to start sync for %s!\n", app.name.c_str());
		co_return EResult::Failure;
	}

	IO::print("Cloud %s started for %s\n", direction == ERemoteStorageSyncDirection::Up ? "upload" : "download", app.name.c_str());

	const auto cb = co_await WaitForCallback_t<RemoteStorageSynced_t>(type, [&app](const RemoteStorageSynced_t* cb)
	{
		return cb->appId == app.gameId;
	});

	IO::print("Cloud sync result for %s: %s\n", app.name.c_str(), EResult_ToString(cb->result));

	co_return cb->result;
}

SymmetricTask_t<bool> Apps::asyncLaunchApp(const App_t app, const LaunchOption_t option)
{
	co_await asyncUpdateTicket(app);
	const auto cloud = co_await asyncSyncCloud(app, ERemoteStorageSyncDirection::Down);

	if (cloud != EResult::OK)
	{
		IO::print("Failed to sync cloud!\n");
		co_return false;
	}

	const CGameId id(app.gameId);
	const auto launchHandle = Steam::appMan->launchApp(&id, option.index, 100, "");

	AppLaunchResult_t launchCb { };
	const auto launchRes = co_await WaitForAPICall_t(EAPICall::LaunchApp, launchHandle, &launchCb, sizeof(launchCb));

	if (launchRes.failed || !launchRes.hasResult)
	{
		IO::print("Failed launching %s: %u", app.name.c_str(), static_cast<uint32_t>(launchRes.failureReason));
		co_return false;
	}

	if (launchCb.error != EAppUpdateError::NoError)
	{
		IO::print("Failed launching %s: %s\n", app.name.c_str(), EAppUpdateError_ToString(launchCb.error));
		co_return false;
	}

	co_await WaitForCallback_t<GameProcessListChanged_t>(ECallback::GameProcessListChange, [&app](const GameProcessListChanged_t* cb)
	{
		if (cb->gameId != app.gameId)
		{
			return false;
		}

		const auto num = Steam::user->getNumRunningGames();
		auto running = false;

		for (auto i = 0u; i < num; i++)
		{
			const auto game = Steam::user->getRunningGameId(i);
			if (game.gameId == app.gameId)
			{
				running = true;
				break;
			}
		}

		return !running;
	});

	IO::print("App %s exited\n", app.name.c_str());

	co_await asyncSyncCloud(app, ERemoteStorageSyncDirection::Up);

	co_return true;
}

SymmetricTask_t<EResult> Apps::asyncUpdateTicket(const App_t app)
{
	if (!Steam::user->updateAppOwnershipTicket(app.gameId, true))
	{
		co_return EResult::OK;
	}

	const auto ticketRes = co_await WaitForCallback_t<AppOwnershipTicketReceived_t>(ECallback::AppOwnershipTicketReceived, [&app](const AppOwnershipTicketReceived_t* cb)
	{
		return cb->appId == app.gameId;
	});

	IO::print("Ticket response for %s -> %s\n", app.name.c_str(), EResult_ToString(ticketRes->result));

	co_return ticketRes->result;
}
