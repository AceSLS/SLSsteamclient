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
	CTaskLaunchApp(const AppId_t appId, const int32_t launchOption = -1);

	bool run() override;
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
	CTaskListLaunchApp(const AppId_t appId);
};

struct App_t
{
	std::string name;
	GameId_t gameId;
};

struct LaunchOption_t
{
	std::string exe;
	std::string args;
	std::string type;
	std::string description;
};

namespace Apps
{
	constexpr steamsize_t MAX_LAUNCH_OPTIONS = 16;
	constexpr steamsize_t MAX_TITLE_LENGTH = 128;

	std::vector<App_t> getApps(const bool installedOnly = false);
	std::vector<LaunchOption_t> getLaunchOptions(const AppId_t appId);
	std::string getName(const AppId_t appId);
	bool launchApp(const GameId_t gameId, const int32_t launchOption = -1);
	bool syncCloud(const AppId_t appId, const ERemoteStorageSyncDirection direction);

	//Command helpers
	bool getApp(App_t& app, const std::string& identifier, const bool installedOnly = false);
}
