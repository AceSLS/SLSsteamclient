#include "apps.hpp"

#include "../input.hpp"
#include "../utils.hpp"

#include <algorithm>
#include <cctype>


CTaskSyncCloud::CTaskSyncCloud(const AppId_t appId, const ERemoteStorageSyncDirection direction) : appId(appId), direction(direction) {}

bool CTaskSyncCloud::run()
{
	const ERemoteStorageSyncFlags flags =
		direction == ERemoteStorageSyncDirection::Up
		? ERemoteStorageSyncFlags::ACExit : ERemoteStorageSyncFlags::ACLaunch;

	if (!Steam::storage->isCloudEnabledForAccount() || !Steam::storage->isCloudEnabledForApp(appId))
	{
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

	const auto syncCb = reinterpret_cast<RemoteStorageSynced_t*>(cb.callback);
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

	Input::print("Cloud sync for %u %s\n", appId, __failed ? "failed!" : "succeeded");

	CTask::run();
	return true;
}

CTaskLaunchApp::CTaskLaunchApp(const AppId_t appId, const int32_t launchOption) : appId(appId), launchOption(launchOption) { }

bool CTaskLaunchApp::run()
{
	const auto gameId = CGameId(appId);
	uint32_t option = launchOption;

	if (option == -1)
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

	if (!Steam::appMan->launchApp(&gameId, option, 100, ""))
	{
		Input::print("Failed to launch app %u!\n", appId);
		goto failed;
	}

	Input::print("Launched %u with launch option %u\n", appId, option);
	__waitingForCallback = true;
	goto done;

failed:
	__failed = true;

done:
	CTask::run();
	return true;
}

bool CTaskLaunchApp::onCallback(const CCallback& cb)
{
	if (cb.type != ECallback::GameProcessListChanged)
	{
		return false;
	}

	const auto gpcCb = reinterpret_cast<GameProcessListChanged_t*>(cb.callback);
	if (gpcCb->gameId != appId)
	{
		return false;
	}

	bool isRunning = false;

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
	if (!__waitingForCallback)
	{
		return false;
	}

	if (cb.type != ECallback::AppOwnershipTicketReceived)
	{
		return false;
	}

	const auto ticketCb = reinterpret_cast<AppOwnershipTicketReceived_t*>(cb.callback);
	if (ticketCb->appId != appId)
	{
		return false;
	}

	if (ticketCb->result == EResult::OK)
	{
		__completed = true;
	}
	else
	{
		__failed = true;
	}

	return true;
}

CTaskListLaunchApp::CTaskListLaunchApp(const AppId_t appId) : appId(appId)
{
	tasks.emplace_back(std::make_shared<CTaskUpdateTicket>(appId));
	tasks.emplace_back(std::make_shared<CTaskSyncCloud>(appId, ERemoteStorageSyncDirection::Down));
	tasks.emplace_back(std::make_shared<CTaskLaunchApp>(appId));
	tasks.emplace_back(std::make_shared<CTaskSyncCloud>(appId, ERemoteStorageSyncDirection::Up));
}

std::vector<App_t> Apps::getApps(const bool installedOnly)
{
	auto appIds = std::vector<AppId_t>();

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

	auto apps = std::vector<App_t>();

	for (const auto& appId : appIds)
	{
		const auto title = getName(appId);
		apps.emplace_back(App_t { title, appId });
	}

	std::sort(apps.begin(), apps.end(), [](const App_t& lhs, const App_t& rhs)
	{
		std::string lname = lhs.name;
		std::string rname = rhs.name;

		std::transform(lname.begin(), lname.end(), lname.begin(), [](const auto& ch)
		{
			return std::tolower(ch);
		});
		std::transform(rname.begin(), rname.end(), rname.begin(), [](const auto& ch)
		{
			return std::tolower(ch);
		});

		return lname < rname;
	});

	return apps;
}

std::vector<LaunchOption_t> Apps::getLaunchOptions(const AppId_t appId)
{
	uint32_t optionNums[MAX_LAUNCH_OPTIONS];
	const auto num = Steam::apps->getAvailableLaunchOptions(appId, optionNums, MAX_LAUNCH_OPTIONS);

	auto options = std::vector<LaunchOption_t>();

	for (auto i = 0u; i < num; i++)
	{
		char name[MAX_TITLE_LENGTH];
		char type[32];
		char description[64];

		std::string nameKey = "config/" + std::to_string(i) + "";
	}

	return options;
}

std::string Apps::getName(const AppId_t appId)
{
	constexpr const char* NAME_KEY = "common/name";

	char nameBuf[MAX_TITLE_LENGTH];

	if (!Steam::apps->getAppData(appId, NAME_KEY, nameBuf, MAX_TITLE_LENGTH))
	{
		return "UnknownApp_" + std::to_string(appId);
	}

	return nameBuf;
}

bool Apps::launchApp(const GameId_t gameId, const int32_t launchOption)
{
	if (!Steam::user->isSubscribed(gameId))
	{
		Input::print("Not subscribed to %lu!\n", gameId);
		return false;
	}

	//TODO: Add handling for non-steam games
	Tasks::addTask(std::make_shared<CTaskListLaunchApp>(gameId));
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

bool Apps::getApp(App_t& app, const std::string& identifier, const bool installedOnly)
{
	AppId_t appId;

	if (Utils::tryConvertToNumber<AppId_t>(identifier, appId))
	{
		app = { getName(appId), appId };
		return true;
	}

	const auto apps = getApps(installedOnly);

	for (const auto& ownedApp : apps)
	{
		if (ownedApp.name == identifier)
		{
			app = ownedApp;
			return true;
		}
	}

	return false;
}
