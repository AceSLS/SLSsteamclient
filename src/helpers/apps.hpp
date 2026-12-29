#pragma once

#include "../sdk/sdk.hpp"

#include "../task.hpp"

#include <string>


struct App_t
{
	GameId_t gameId;
	std::string name;

	App_t() { }
	App_t(const GameId_t gameId);
	App_t(const GameId_t gameId, const std::string& name) : gameId(gameId), name(name) { };
};

struct DownloadInfo_t : App_t
{
	AppUpdateInfo_t info;
	int32_t downloadQueueIndex;
	EAppState stateFlags;

	DownloadInfo_t() { }
	DownloadInfo_t(const GameId_t gameId) : App_t(gameId) { };

	bool update();
};

struct LaunchOption_t
{
	int32_t index;
	std::string exe;
	std::string descrption;
};

struct Library_t
{
	std::string label;
	std::string path;
	uint32_t index;

	Library_t() { }
	Library_t(const uint32_t index);
};

namespace Apps
{
	constexpr size_t MAX_TITLE_LENGTH = 128;
	constexpr size_t MAX_LAUNCH_OPTIONS = 16;

	std::vector<App_t> getApps(const bool installedOnly = false);
	bool getDownloadInfo(const AppId_t appId, DownloadInfo_t& info);
	std::vector<LaunchOption_t> getLaunchOptions(const AppId_t appId);
	std::vector<Library_t> getLibraries();
	std::string getName(const AppId_t appId);
	Task_t launchApp(const App_t& app, const LaunchOption_t& launchOption);
	Task_t syncCloud(const App_t& app, const ERemoteStorageSyncDirection direction);

	SymmetricTask_t<EResult> asyncSyncCloud(const App_t app, const ERemoteStorageSyncDirection direction);
	SymmetricTask_t<bool> asyncLaunchApp(const App_t app, const LaunchOption_t option);
	SymmetricTask_t<EResult> asyncUpdateTicket(const App_t app);
}
