#pragma once

#include "../sdk/sdk.hpp"

#include <string>
#include <unordered_map>
#include <vector>


struct App_t
{
	std::string name;
	CGameId gameId;
};

struct AppLaunch_t
{
	enum class EAppLaunchStage
	{
		None,
		RequestTicket,
		WaitingForTicket,
		SyncCloud,
		WaitingForCloud,
		Launching,
		WaitingForLaunch,
	};

	CGameId gameId;
	int32_t launchOption;
	EAppLaunchStage stage;

	AppLaunch_t();
	AppLaunch_t(const GameId_t& gameId, const int32_t launchOption = -1);

	void requestTicket();	//Stage 1
	void syncCloud();		//Stage 2
	void launch();			//Stage 3

	void onTicketReceived(const AppOwnershipTicketReceived_t& cb);
	void onCloudSyncComplete(const RemoteStorageSynced_t& cb);
	void onCallback(const CCallback& cb);

	void runFrame();
};

namespace Apps
{
	constexpr steamsize_t MAX_LAUNCH_OPTIONS = 16;
	constexpr steamsize_t MAX_TITLE_LENGTH = 128;

	extern std::unordered_map<GameId_t, AppLaunch_t> runningApps;

	std::vector<App_t> getInstalledApps();
	std::string getName(const AppId_t appId);
	bool launchApp(const CGameId& gameId, const int32_t launchOption = -1);
	void uploadSaves(const CGameId& gameId);

	void onGameProcessListChanged(const GameProcessListChanged_t& cb);
	void onCallback(const CCallback& cb);
}
