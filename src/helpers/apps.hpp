#pragma once

#include "../sdk/sdk.hpp"

#include "../task.hpp"

#include <string>


struct App
{
	GameId_t gameId;
	std::string name;

	App() { }
	App(const GameId_t gameId);
	App(const GameId_t gameId, const std::string& name) : gameId(gameId), name(name) { };
};

struct DownloadInfo : App
{
	AppUpdateInfo info;
	int32_t downloadQueueIndex;
	EAppState stateFlags;

	DownloadInfo() { }
	DownloadInfo(const GameId_t gameId) : App(gameId) { };

	bool update();
};

struct LaunchOption
{
	int32_t index;
	std::string exe;
	std::string descrption;
};

struct Library
{
	std::string label;
	std::string path;
	uint32_t index;

	Library() { }
	Library(const uint32_t index);
};

namespace Apps
{
	constexpr size_t MAX_TITLE_LENGTH = 128;
	constexpr size_t MAX_LAUNCH_OPTIONS = 16;

	std::vector<App> getApps(const bool installedOnly = false);
	bool getDownloadInfo(const AppId_t appId, DownloadInfo& info);
	std::vector<LaunchOption> getLaunchOptions(const AppId_t appId);
	std::vector<Library> getLibraries();
	std::string getName(const AppId_t appId);
	Task launchApp(const App& app, const LaunchOption& launchOption);
	Task syncCloud(const App& app, const ERemoteStorageSyncDirection direction);

	SymmetricTask_t<EResult> asyncSyncCloud(const App app, const ERemoteStorageSyncDirection direction);
	SymmetricTask_t<bool> asyncLaunchApp(const App app, const LaunchOption option);
	SymmetricTask_t<EResult> asyncUpdateTicket(const App app);
}
