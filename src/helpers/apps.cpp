#include "apps.hpp"

#include <algorithm>
#include <cctype>
#include <unistd.h>
#include <unordered_map>


AppLaunch_t::AppLaunch_t()
{
	stage = EAppLaunchStage::RequestTicket;
}

AppLaunch_t::AppLaunch_t(const GameId_t& gameId, const int32_t launchOption) : gameId(gameId), launchOption(launchOption)
{
	stage = EAppLaunchStage::RequestTicket;
}

void AppLaunch_t::requestTicket()
{
	stage = EAppLaunchStage::RequestTicket;

	const bool success = Steam::user->updateAppOwnershipTicket(gameId.appId, false);

	if (success)
	{
		stage = EAppLaunchStage::WaitingForTicket;
	}
	else
	{
		syncCloud();
	}
}

void AppLaunch_t::syncCloud()
{
	stage = EAppLaunchStage::SyncCloud;

	const bool success = Steam::storage->synchronizeApp
	(
		gameId.appId,
		ERemoteStorageSyncDirection::Down,
		ERemoteStorageSyncFlags::ACLaunch
	);

	if (success)
	{
		stage = EAppLaunchStage::WaitingForCloud;
		printf("Waiting for cloud sync...\n");
	}
	else
	{
		printf("Cloud sync failed!\n");
		launch();
	}
}

void AppLaunch_t::launch()
{
	stage = EAppLaunchStage::WaitingForLaunch;

	if (launchOption == -1)
	{
		uint32_t options[Apps::MAX_LAUNCH_OPTIONS];
		const steamsize_t size = Steam::apps->getAvailableLaunchOptions(gameId.appId, options, sizeof(options));

		if (!size)
		{
			printf("No launch options found! Aborting\n");
			return;
		}

		launchOption = options[0];
	}

	Steam::appMan->launchApp(&gameId, launchOption, 100, "");
	printf("Launching %u!\n", gameId.appId);
}

void AppLaunch_t::onTicketReceived(const AppOwnershipTicketReceived_t& cb)
{
	if (cb.appId != gameId.appId)
	{
		return;
	}

	printf("Received ticket for %u with result %u\n", cb.appId, cb.result);

	syncCloud();
}

void AppLaunch_t::onCloudSyncComplete(const RemoteStorageSynced_t& cb)
{
	if (cb.appId != gameId.appId)
	{
		return;
	}

	printf("Cloud storage sync completed for %u with %u!\n", gameId.appId, cb.result);
	launch();
}

void AppLaunch_t::onCallback(const CCallback& cb)
{
	switch (stage)
	{
		case EAppLaunchStage::WaitingForTicket:
			if (cb.type == ECallback::AppOwnershipTicketReceived)
			{
				onTicketReceived(*reinterpret_cast<AppOwnershipTicketReceived_t*>(cb.callback));
			}

			break;

		case EAppLaunchStage::WaitingForCloud:
			if (cb.type == ECallback::RemoteStorageAppSyncedClient)
			{
				onCloudSyncComplete(*reinterpret_cast<RemoteStorageSynced_t*>(cb.callback));
			}

			break;

		default:
			break;
	}
}

std::unordered_map<GameId_t, AppLaunch_t> Apps::runningApps = std::unordered_map<GameId_t, AppLaunch_t>();

std::vector<App_t> Apps::getInstalledApps()
{
	const steamsize_t appsNum = Steam::appMan->getNumInstalledApps();

	auto appIds = std::vector<AppId_t>();
	appIds.resize(appsNum);

	Steam::appMan->getInstalledApps(appIds.data(), appIds.size());

	auto apps = std::vector<App_t>();

	for (unsigned int i = 0; i < appsNum; i++)
	{
		const AppId_t appId = appIds.at(i);
		const auto title = getName(appId);

		apps.emplace_back(App_t { title, CGameId(appId) });
	}

	std::sort(apps.begin(), apps.end(), [](const App_t& lhs, const App_t& rhs)
	{
		std::string lname = lhs.name;
		std::string rname = rhs.name;

		std::transform(lname.begin(), lname.end(), lname.begin(), [](const unsigned char& ch)
		{
			return std::tolower(ch);
		});
		std::transform(rname.begin(), rname.end(), rname.begin(), [](const unsigned char& ch)
		{
			return std::tolower(ch);
		});

		return lname < rname;
	});
	return apps;
}

std::string Apps::getName(const AppId_t appId)
{
	constexpr const char* NAME_KEY = "common/name";

	const steamsize_t size = Steam::apps->getAppData(appId, NAME_KEY, nullptr, MAX_TITLE_LENGTH);

	auto name = std::string();
	name.resize(size);

	if (!Steam::apps->getAppData(appId, NAME_KEY, name.data(), name.size()))
	{
		return "UnknownApp_" + std::to_string(appId);
	}

	return name;
}

bool Apps::launchApp(const CGameId& gameId, const int32_t launchOption)
{
	if (!Steam::user->isSubscribed(gameId.appId))
	{
		printf("Can't launch %u! User doesn't own it\n", gameId.appId);
		return false;
	}

	auto launch = AppLaunch_t(gameId.gameId, launchOption);
	launch.requestTicket();

	runningApps[gameId.gameId] = launch;

	printf("Queued applaunch for %s\n", getName(gameId.appId).c_str());

	return true;
}

void Apps::uploadSaves(const CGameId& gameId)
{
	printf("Uploading cloud saves for %s\n", getName(gameId.appId).c_str());
	const bool success = Steam::storage->synchronizeApp(gameId.appId, ERemoteStorageSyncDirection::Up, ERemoteStorageSyncFlags::ACExit);

	if (!success)
	{
		printf("Failed to upload saves for %u!\n", gameId.appId);
	}
}

void Apps::onGameProcessListChanged(const GameProcessListChanged_t& cb)
{
	const uint32_t num = Steam::user->getNumRunningGames();

	for (unsigned int i = 0; i < num; i++)
	{
		const CGameId gameId = Steam::user->getRunningGameId(i);

		if (runningApps.contains(gameId.gameId))
		{
			uploadSaves(gameId);
			runningApps.erase(gameId.gameId);
		}
	}
}

void Apps::onCallback(const CCallback& cb)
{
	for (auto& launch : runningApps)
	{
		launch.second.onCallback(cb);
	}

	switch (cb.type)
	{
		case ECallback::GameProcessListChanged:
			onGameProcessListChanged(*reinterpret_cast<GameProcessListChanged_t*>(cb.callback));
			break;

		default:
			break;
	}
}
