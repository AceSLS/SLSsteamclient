#include "command.hpp"

#include "sdk/sdk.hpp"

#include "helpers/apps.hpp"

#include "utils.hpp"

#include <cstring>
#include <iomanip>
#include <sstream>
#include <unistd.h>
#include <vector>


const char* EArgument_ToString(const EArgument type)
{
	switch (type)
	{
		case EArgument::Number:
			return "number";

		case EArgument::String:
			return "string";

		case EArgument::InstalledApp:
			return "app";

		case EArgument::App:
			return "app";

		case EArgument::CloudDirection:
			return "up/down";
	}

	return "Unknown";
}

Argument_t::Argument_t(const EArgument type, const bool optional) : type(type), optional(optional) { }

std::string Argument_t::toString() const
{
	if (optional)
	{
		return Utils::format("[%s]", EArgument_ToString(type));
	}

	return Utils::format("%s", EArgument_ToString(type));
}

CCommand::CCommand(const std::string& cmd, const std::vector<Argument_t>& args, const std::string& description) : command(cmd), args(args), description(description)
{
	Commands::commands.emplace_back(this);
}

std::vector<std::string> CCommand::autocomplete(const std::string& input, const size_t index)
{
	auto suggestions = std::vector<std::string>();

	if (args.size() <= index)
	{
		return { };
	}

	const auto& arg = args.at(index);

	if (arg.type == EArgument::App || arg.type == EArgument::InstalledApp)
	{
		const bool installedOnly = arg.type == EArgument::InstalledApp;
		const auto apps = Apps::getApps(installedOnly);

		for (const auto& app : apps)
		{
			//TODO: Add support for appId completion
			if (app.name.compare(0, input.size(), input) == 0)
			{
				suggestions.emplace_back(app.name);
			}
		}
	}
	else if (arg.type == EArgument::CloudDirection)
	{
		const auto dirs = std::vector<std::string> { "up", "down" };
		for (const auto& dir : dirs)
		{
			if (dir.compare(0, input.size(), input) == 0)
			{
				suggestions.emplace_back(dir);
			}
		}
	}

	return suggestions;
}

std::string CCommand::getHelp()
{
	auto argsSS = std::ostringstream();

	for (const auto& arg : args)
	{
		if (argsSS.str().size() > 0)
		{
			argsSS << " ";
		}

		argsSS << arg.toString();
	}

	auto argsStr = argsSS.str();
	if (argsStr.size() > 0)
	{
		return Utils::format("%s %s: %s\n", command.c_str(), argsStr.c_str(), description.c_str());
	}

	return Utils::format("%s: %s\n", command.c_str(), description.c_str());

}

std::string CCommand_Help::run(const std::vector<std::string>& args)
{
	std::ostringstream ss;

	for (const auto& cmd : Commands::commands)
	{
		ss << cmd->getHelp();
	}

	return ss.str();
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

std::string CCommand_AppManager_Launch::run(const std::vector<std::string>& args)
{
	if (args.size() < 1)
	{
		return Utils::format("%s name/appId [launchOption]: Start game\n", command.c_str());
	}

	App_t app;

	if (!Apps::getApp(app, args[0], true))
	{
		return Utils::format("App %s not found!\n", args[0].c_str());
	}

	int32_t launchOption = -1;

	if (args.size() >= 2 && !Utils::tryConvertToNumber<int32_t>(args[1], launchOption))
	{
		return Utils::format("Launch option %s not a number!\n", args[1].c_str());
	}

	Apps::launchApp(app.gameId);
	return Utils::format("Queued applaunch for %s %i\n", app.name.c_str(), launchOption);
}

std::string CCommand_AppManager_LaunchArguments::run(const std::vector<std::string>& args)
{
	auto apps = std::vector<App_t>();

	if (args.size() < 1)
	{
		apps = Apps::getApps();
	}
	else
	{
		App_t app;
		if (!Apps::getApp(app, args[0], true))
		{
			return Utils::format("App %s not found!\n", args[0].c_str());
		}

		apps.emplace_back(app);
	}

	const bool singleApp = apps.size() == 1;
	auto out = std::ostringstream();

	for (const auto& app : apps)
	{
		auto keySS = std::ostringstream();
		keySS << "Software\\Valve\\Steam\\Apps\\" << app.gameId << "\\LaunchOptions";

		const auto storedArgs = Steam::configStore->getString(EConfigStore::UserLocal, keySS.str().c_str(), "");

		if (singleApp && args.size() > 1)
		{
			Steam::configStore->setString(EConfigStore::UserLocal, keySS.str().c_str(), args[1].c_str());
			Steam::configStore->flushToDisk(false);

			out << Utils::format("Set launch arguments for %s to %s\n", app.name.c_str(), args[1].c_str());

			break;
		}
		else if (!singleApp && strlen(storedArgs) < 1)
		{
			continue;
		}

		out << Utils::format("Launch options for %s -> %lu: %s\n", app.name.c_str(), app.gameId, storedArgs);
	}

	return out.str();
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

	App_t app;
	if (!Apps::getApp(app, args[1], true))
	{
		return Utils::format("App %s not found!\n", args[1].c_str());
	}

	Apps::syncCloud(app.gameId, direction);

	return "";
}

std::string CCommand_Friends_Persona::run(const std::vector<std::string>& args)
{
	if (args.size() < 1)
	{
		return Utils::format
		(
			"%s persona state %s\n",
			Steam::friends->getPersonaName(),
			EPersonaState_ToString(Steam::friends->getFriendPersonaState(Steam::user->getSteamId()))
		);
	}

	uint32_t state;
	if (!Utils::tryConvertToNumber<uint32_t>(args[0], state))
	{
		return Utils::format("Failed to parse persona state %s!\n", args[0].c_str());
	}

	Steam::friends->setPersonaState(static_cast<EPersonaState>(state));
	return "Set persona state!";
}

namespace Commands
{
	CCommand_Help help;

	CCommand_Apps_List apps_List;
	CCommand_Apps_Name apps_Name;

	CCommand_AppManager_Installed_List appManager_Installed_List;
	CCommand_AppManager_Launch appManager_Launch;
	CCommand_AppManager_LaunchArguments appManager_LaunchArguments;

	CCommand_Cloud_Sync cloud_Sync;

	CCommand_Friends_Persona friends_SetPersona;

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

	//Hack for autocompletion to work properly when new arg begins yet has no characters
	if (input.ends_with(" "))
	{
		split.emplace_back("");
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
