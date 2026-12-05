#include "command.hpp"
#include "helpers/apps.hpp"
#include "sdk/steam.hpp"
#include "utils.hpp"

#include "sdk/sdk.hpp"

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

	CGameId gameId;
	int32_t launchOption = -1;

	if (!Utils::tryConvertToNumber<GameId_t>(args[0], gameId.gameId))
	{
		printf("Failed to parse gameId %s!\n", args[0].c_str());
		return false;
	}
	
	if (args.size() >= 2)
	{
		if (!Utils::tryConvertToNumber<int32_t>(args[1], launchOption))
		{
			printf("Failed to parse launchOption %s!\n", args[1].c_str());
			return false;
		}
	}
	else
	{
		uint32_t options[16];
		//TODO: Check for non-steam games and skip
		steamsize_t loSize = Steam::apps->getAvailableLaunchOptions(gameId.gameId, options, sizeof(options));

		if (loSize < 1)
		{
			printf("getAvailableLaunchOptions returned 0 elements! Try specifying one manually\n");
			return false;
		}

		//Pick default when none is supplied
		launchOption = options[0];
	}

	//const HAPICall hCall = Steam::appMan->launchApp(&gameId, launchOption, 100, "");
	Apps::launchApp(gameId, launchOption);

	return true;
}

namespace Commands
{
	CCommand_AppManager_Installed_List appManager_Installed_List;
	CCommand_AppManager_LaunchId appManager_LaunchId;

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
