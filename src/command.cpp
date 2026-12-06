#include "command.hpp"

#include "sdk/sdk.hpp"

#include "helpers/apps.hpp"

#include "input.hpp"
#include "utils.hpp"

#include <iomanip>
#include <sstream>
#include <unistd.h>
#include <vector>


CCommand::CCommand(const std::string& cmd) : command(cmd)
{
	Commands::commands.emplace_back(this);
	Input::print("Registered new command %s\n", cmd.c_str());
}

std::string CCommand_Apps_List::run(const std::vector<std::string>& args)
{
	const auto apps = Apps::getApps();
	auto ss = std::ostringstream();

	for (const auto& app : apps)
	{
		ss << Utils::format("%s -> %lu\n", app.name.c_str(), app.gameId);
	}

	return ss.str();
}

std::string CCommand_Apps_Name::run(const std::vector<std::string>& args)
{
	if (args.size() < 1)
	{
		return Utils::format("%s appId: Print app name", command.c_str());
	}

	AppId_t appId;
	if (!Utils::tryConvertToNumber<AppId_t>(args[0], appId))
	{
		return Utils::format("Invalid appId %s!\n", args[0].c_str());
	}

	const auto name = Apps::getName(appId);
	return Utils::format("%s\n", name.c_str());
}

std::string CCommand_AppManager_Installed_List::run(const std::vector<std::string>& args)
{
	//TODO: Fix unowned stuff not launching
	const auto apps = Apps::getApps(true);

	std::ostringstream out;

	for (const auto& app : apps)
	{
		const auto str = Utils::format("%s -> %lu\n", app.name.c_str(), app.gameId);
		out << str;
	}

	return out.str();
}

std::string CCommand_AppManager_LaunchId::run(const std::vector<std::string>& args)
{
	if (args.size() < 1)
	{
		return Utils::format("%s gameId [launchOption]: Launch game\n", command.c_str());
	}

	GameId_t gameId;
	int32_t launchOption = -1;

	if (!Utils::tryConvertToNumber<GameId_t>(args[0], gameId))
	{
		return Utils::format("Failed to parse gameId %s!\n", args[0].c_str());
	}
	
	if (args.size() >= 2 && !Utils::tryConvertToNumber<int32_t>(args[1], launchOption))
	{
		return Utils::format("Failed to parse launchOption %s!\n", args[1].c_str());
	}

	Apps::launchApp(gameId, launchOption);
	return Utils::format("Queued applaunch for %lu %i\n", gameId, launchOption);
}

std::vector<std::string> CCommand_AppManager_LaunchName::autocomplete(const std::string& input, const size_t index)
{
	auto suggestions = std::vector<std::string>();

	if (index == 0)
	{
		const auto apps = Apps::getApps(true);

		for (const auto& app : apps)
		{
			if (app.name.compare(0, input.size(), input) == 0)
			{
				suggestions.emplace_back(app.name);
			}
		}
	}

	return suggestions;
}

std::string CCommand_AppManager_LaunchName::run(const std::vector<std::string>& args)
{
	if (args.size() < 1)
	{
		return Utils::format("%s name [launchOption]: Start game\n", command.c_str());
	}

	const auto apps = Apps::getApps(true);

	for (const auto& app : apps)
	{
		if (app.name == args[0])
		{
			Apps::launchApp(app.gameId);
			return Utils::format("Queeud applaunch for %s\n", app.name.c_str());
		}
	}

	return Utils::format("No installed app with name %s found\n", args[0].c_str());
}

std::vector<std::string> CCommand_Cloud_Sync::autocomplete(const std::string& input, const size_t index)
{
	auto suggestions = std::vector<std::string>();

	if (index == 0)
	{
		const std::string up = "up";
		const std::string down = "down";

		if (up.starts_with(input))
		{
			suggestions.emplace_back(up);
		}
		else if(down.starts_with(input))
		{
			suggestions.emplace_back(down);
		}
	}

	return suggestions;
}

std::string CCommand_Cloud_Sync::run(const std::vector<std::string>& args)
{
	if (args.size() < 2)
	{
		return Utils::format("%s up/down appId: Synchronize cloud", command.c_str());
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
		return Utils::format("Unknown cloud sync direction %s!\n", args[0].c_str());
	}

	AppId_t appId;

	if (!Utils::tryConvertToNumber<AppId_t>(args[1], appId))
	{
		return Utils::format("Failed to parse appId %s!\n", args[1].c_str());
	}

	Apps::syncCloud(appId, direction);

	return "";
}

namespace Commands
{
	CCommand_Apps_List apps_List;
	CCommand_Apps_Name apps_Name;

	CCommand_AppManager_Installed_List appManager_Installed_List;
	CCommand_AppManager_LaunchId appManager_LaunchId;
	CCommand_AppManager_LaunchName appManager_LaunchName;

	CCommand_Cloud_Sync cloud_Sync;

	std::vector<CCommand*> commands = std::vector<CCommand*>();
}

CCommand* Commands::getCmd(const std::string& input, std::vector<std::string>& argsOut)
{
	if (input.size() < 1)
	{
		return nullptr;
	}

	auto split = std::vector<std::string>();

	auto is = std::istringstream(input);
	auto buf = std::string();

	while (is >> std::quoted(buf))
	{
		split.emplace_back(buf);
	}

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
