#include "command.hpp"

#include "sdk/sdk.hpp"

#include "helpers/apps.hpp"

#include "utils.hpp"

#include <unistd.h>
#include <vector>


CCommand::CCommand(const std::string& cmd) : command(cmd)
{
	Commands::commands.emplace_back(this);
	printf("Registered new command %s\n", cmd.c_str());
}

bool CCommand_AppManager_Installed_List::run(const std::vector<std::string>& args)
{
	//TODO: Synchronize cloud
	//TODO: Fix unowned stuff not launching
	const auto apps = Apps::getInstalledApps();

	for (const auto& app : apps)
	{
		printf("%s -> %lu\n", app.name.c_str(), app.gameId.gameId);
	}

	return true;
}

bool CCommand_AppManager_LaunchId::run(const std::vector<std::string>& args)
{
	if (args.size() < 1)
	{
		printf("%s gameId [launchOption]\n", command.c_str());
		return false;
	}

	GameId_t gameId;
	int32_t launchOption = -1;

	if (!Utils::tryConvertToNumber<GameId_t>(args[0], gameId))
	{
		printf("Failed to parse gameId %s!\n", args[0].c_str());
		return false;
	}
	
	if (args.size() >= 2 && !Utils::tryConvertToNumber<int32_t>(args[1], launchOption))
	{
		printf("Failed to parse launchOption %s!\n", args[1].c_str());
		return false;
	}

	Apps::launchApp(gameId, launchOption);

	return true;
}

bool CCommand_Cloud_Sync::run(const std::vector<std::string>& args)
{
	if (args.size() < 2)
	{
		printf("%s up/down appId\n", command.c_str());
		return false;
	}

	ERemoteStorageSyncDirection direction;

	if (args[0] == "up")
	{
		direction = ERemoteStorageSyncDirection::Up;
	}
	else if (args[0] == "down")
	{
		direction = ERemoteStorageSyncDirection::Down;
	}
	else
	{
		printf("Unknown cloud sync direction %s!\n", args[0].c_str());
		return false;
	}

	AppId_t appId;

	if (!Utils::tryConvertToNumber<AppId_t>(args[1], appId))
	{
		printf("Failed to parse appId %s!\n", args[1].c_str());
		return false;
	}

	Apps::syncCloud(appId, direction);

	return true;
}

namespace Commands
{
	CCommand_AppManager_Installed_List appManager_Installed_List;
	CCommand_AppManager_LaunchId appManager_LaunchId;

	CCommand_Cloud_Sync cloud_Sync;

	std::vector<CCommand*> commands = std::vector<CCommand*>();
}

CCommand* Commands::getCmd(const std::string& input, std::vector<std::string>& argsOut)
{
	auto split = Utils::strsplit(input, "\\s");

	for (auto cmd : commands)
	{
		if (split[0] == cmd->command)
		{
			split.erase(split.begin());
			argsOut = split;

			return cmd;
		}
	}

	return nullptr;
}
