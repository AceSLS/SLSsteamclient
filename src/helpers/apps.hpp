#pragma once

#include "../sdk/sdk.hpp"

#include "../task.hpp"

#include <string>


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

struct App_t
{
	std::string name;
	GameId_t gameId;
	int32_t downloadQueueIndex;
	EAppState stateFlags;
};

struct DownloadInfo_t
{
	AppId_t appId;
	AppUpdateInfo_t info;
};

struct LaunchOption_t
{
	std::string exe;
	int32_t index;
};

struct Library_t
{
	std::string name;
	std::string path;
	uint32_t index;
};

namespace Apps
{
	constexpr steamsize_t MAX_LAUNCH_OPTIONS = 16;
	constexpr steamsize_t MAX_TITLE_LENGTH = 128;

	std::vector<App_t> getApps(const bool installedOnly = false);
	bool getDownloadInfo(const AppId_t appId, DownloadInfo_t& info);
	std::vector<LaunchOption_t> getLaunchOptions(const AppId_t appId);
	std::vector<Library_t> getLibraries();
	std::string getName(const AppId_t appId);
	bool launchApp(const GameId_t gameId, const int32_t launchOption = -1);
	bool syncCloud(const AppId_t appId, const ERemoteStorageSyncDirection direction);
}
