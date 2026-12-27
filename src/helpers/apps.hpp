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

class CTaskSyncCloud : public CTask
{
public:

	const AppId_t appId;
	const ERemoteStorageSyncDirection direction;
	CTaskSyncCloud(const AppId_t appId, const ERemoteStorageSyncDirection direction);

	bool run() override;
	bool onCallback(const CCallback& cb) override;
};

class CTaskLaunchApp : public CTask
{
public:

	const AppId_t appId;
	const int32_t launchOption;
	HAPICall launchHandle;

	CTaskLaunchApp(const AppId_t appId, const int32_t launchOption = -1);

	bool run() override;
	bool onAPICallResult() override;
	bool onCallback(const CCallback& cb) override;
};

class CTaskUpdateTicket : public CTask
{
public:

	const AppId_t appId;
	CTaskUpdateTicket(const AppId_t appId);

	bool run() override;
	bool onCallback(const CCallback& cb) override;
};

class CTaskListLaunchApp : public CTaskList
{
public:

	const AppId_t appId;
	const int32_t launchOption;
	CTaskListLaunchApp(const AppId_t appId, const int32_t launchOption = -1);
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
	bool launchApp(const GameId_t gameId, const int32_t launchOption = -1);
	bool syncCloud(const AppId_t appId, const ERemoteStorageSyncDirection direction);
}
