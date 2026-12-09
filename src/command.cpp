#include "command.hpp"

#include "sdk/sdk.hpp"

#include "helpers/apps.hpp"
#include "helpers/config.hpp"
#include "helpers/friends.hpp"

#include "utils.hpp"

#include <algorithm>
#include <cstring>
#include <iomanip>
#include <sstream>
#include <unistd.h>
#include <utility>
#include <vector>


const std::unordered_map<ECommandArgument, const char*> ECommandArgumentStrings
{
	std::make_pair(ECommandArgument::Boolean, "boolean"),
	std::make_pair(ECommandArgument::Number, "number"),
	std::make_pair(ECommandArgument::String, "string"),

	std::make_pair(ECommandArgument::InstalledApp, "app"),
	std::make_pair(ECommandArgument::App, "app"),
	std::make_pair(ECommandArgument::Library, "library"),

	std::make_pair(ECommandArgument::ConfigStore, "store"),

	std::make_pair(ECommandArgument::CloudDirection, "direction"),

	std::make_pair(ECommandArgument::PersonaState, "state")
};

const char* ECommandArgument_ToString(const ECommandArgument type)
{
	if (ECommandArgumentStrings.contains(type))
	{
		return ECommandArgumentStrings.at(type);
	}

	return "unknown";
}

Argument_t::Argument_t(const ECommandArgument type, const bool optional) : type(type), optional(optional) { }

bool Argument_t::parseApp(const std::string& arg, App_t& out, std::string& err) const
{
	const auto installedOnly = type == ECommandArgument::InstalledApp;
	const auto apps = Apps::getApps(installedOnly);

	for (const auto& app : apps)
	{
		if (app.name == arg || arg == std::to_string(app.gameId))
		{
			out = app;
			return true;
		}
	}

	err = Utils::format("App %s not found!\n", arg.c_str());
	return false;
}

bool Argument_t::parseLibrary(const std::string& arg, Library_t& out, std::string& err) const
{
	const auto libraries = Apps::getLibraries();

	for (const auto& library : libraries)
	{
		if (library.path == arg || arg == std::to_string(library.index))
		{
			out = library;
			return true;
		}

	}

	err = Utils::format("Library %s not found!\n", arg.c_str());
	return false;
}

bool Argument_t::parseConfigStore(const std::string& arg, EConfigStore& out, std::string& err) const
{
	for (const auto& store : EConfigStoreStrings)
	{
		if (store.second == arg)
		{
			out = store.first;
			return true;
		}
	}

	err = Utils::format("ConfigStore %s not found!\n", arg.c_str());
	return false;
}

bool Argument_t::parseCloudDirection(const std::string& arg, ERemoteStorageSyncDirection& out, std::string& err) const
{
	if (arg == "up")
	{
		out = ERemoteStorageSyncDirection::Up;
	}
	else if (arg == "down")
	{
		out = ERemoteStorageSyncDirection::Down;
	}
	else
	{
		err = Utils::format("Invalid cloud sync direction %s!\n", arg.c_str());
		return false;
	}


	return true;
}

bool Argument_t::parsePersonaState(const std::string& arg, EPersonaState& out, std::string& err) const
{
	for (const auto& state : EPersonaStateStrings)
	{
		if (arg == state.second)
		{
			out = state.first;
			return true;
		}
	}

	err = Utils::format("No persona state %s!\n", arg.c_str());
	return false;
}

bool Argument_t::parseBoolean(const std::string& arg, bool& out, std::string& err) const
{
	if (arg == "true" || arg == "yes")
	{
		out = true;
	}
	else if (arg == "false" || arg == "no")
	{
		out = false;
	}
	else
	{
		err = Utils::format("%s is not a boolean!\n", arg.c_str());
		return false;
	}

	return true;
}

std::string Argument_t::toString() const
{
	if (optional)
	{
		return Utils::format("[%s]", ECommandArgument_ToString(type));
	}

	return Utils::format("%s", ECommandArgument_ToString(type));
}

CCommand::CCommand(const std::string& cmd, const std::string& description, const std::vector<Argument_t>& args, const RunFn_t runFn)
: command(cmd), description(description), args(args), runFn(runFn) { }

std::vector<std::string> CCommand::autocomplete(const std::string& input, const size_t index) const
{
	auto suggestions = std::vector<std::string>();

	if (args.size() <= index)
	{
		return { };
	}

	//TODO: Use fuzzy matching for suggestions

	const auto& arg = args.at(index);

	if (arg.type == ECommandArgument::Boolean)
	{
		const auto options = std::vector<std::string> { "true", "yes", "false", "no" };
		for (const auto& option : options)
		{
			if (option.compare(0, input.size(), input) == 0)
			{
				suggestions.emplace_back(option);
			}
		}
	}
	else if (arg.type == ECommandArgument::App || arg.type == ECommandArgument::InstalledApp)
	{
		const bool installedOnly = arg.type == ECommandArgument::InstalledApp;
		const auto apps = Apps::getApps(installedOnly);

		for (const auto& app : apps)
		{
			if (app.name.compare(0, input.size(), input) == 0)
			{
				suggestions.emplace_back(app.name);
				continue;
			}

			const auto gameIdStr = std::to_string(app.gameId);
			if (gameIdStr.compare(0, input.size(), input) == 0)
			{
				suggestions.emplace_back(gameIdStr);
			}
		}
	}
	else if (arg.type == ECommandArgument::Library)
	{
		const auto libraries = Apps::getLibraries();

		for (const auto& library : libraries)
		{
			if (library.path.compare(0, input.size(), input) == 0)
			{
				suggestions.emplace_back(library.path);
				continue;
			}

			const auto indexStr = std::to_string(library.index);
			if (indexStr.compare(0, input.size(), input) == 0)
			{
				suggestions.emplace_back(indexStr);
			}
		}
	}
	else if (arg.type == ECommandArgument::ConfigStore)
	{
		for (const auto& store : EConfigStoreStrings)
		{
			if (strncmp(store.second, input.c_str(), input.size()) == 0)
			{
				suggestions.emplace_back(store.second);
			}
		}
	}
	else if (arg.type == ECommandArgument::CloudDirection)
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
	else if (arg.type == ECommandArgument::PersonaState)
	{
		for (const auto& state : EPersonaStateStrings)
		{
			if (strncmp(state.second, input.c_str(), input.size()) == 0)
			{
				suggestions.emplace_back(state.second);
			}
		}
	}

	return suggestions;
}

std::string CCommand::getHelp() const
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

std::string CCommand::run(const std::vector<std::string>& args) const
{
	return runFn(*this, args);
}

static std::string help(const CCommand& cmd, const std::vector<std::string>& args)
{
	std::ostringstream ss;

	for (const auto& cmd : Commands::commands)
	{
		ss << cmd.getHelp();
	}

	return ss.str();
}

static std::string apps_list(const CCommand& cmd, const std::vector<std::string>& args)
{
	const auto apps = Apps::getApps();
	auto ss = std::ostringstream();

	for (const auto& app : apps)
	{
		ss << Utils::format("%s -> %lu\n", app.name.c_str(), app.gameId);
	}

	return ss.str();
}

static std::string apps_name(const CCommand& cmd, const std::vector<std::string>& args)
{
	if (args.size() < 1)
	{
		return cmd.getHelp();
	}

	App_t app;
	std::string err;

	if (!cmd.args[0].parseApp(args[0], app, err))
	{
		return err;
	}

	return Utils::format("%s\n", app.name.c_str());
}

static std::string am_downloads(const CCommand& cmd, const std::vector<std::string>& args)
{
	DownloadStats_t stats { };

	if (!Steam::appMan->getDownloadStats(&stats))
	{
		return "Failed to get download stats!\n";
	}

	constexpr const char* format =
R"(
Connections %u
Speed: %s/s
Total Downloaded: %s
)";

	auto out = std::ostringstream();

	out << Utils::format
	(
		format,
		stats.connections,
		Utils::bytesToString(stats.bytesPerSecond).c_str(),
		Utils::bytesToString(stats.totalBytesDownloaded).c_str()
	);

	auto queue = Apps::getApps();
	auto needsUpdate = queue;

	queue.erase(std::remove_if(queue.begin(), queue.end(), [](const App_t& app)
	{
		return app.downloadQueueIndex == -1;
	}), queue.end());
	needsUpdate.erase(std::remove_if(needsUpdate.begin(), needsUpdate.end(), [](const App_t& app)
	{
		return !static_cast<bool>(app.stateFlags & EAppState::UpdateRequired);
	}), needsUpdate.end());

	std::sort(queue.begin(), queue.end(), [](const App_t& lhs, const App_t& rhs)
	{
		return lhs.downloadQueueIndex < rhs.downloadQueueIndex;
	});

	if (queue.size() > 0)
	{
		out << " \nQueue:";
	}

	uint64_t totalBytes = 0;

	for (const auto& app : queue)
	{
		out << "\n" << app.downloadQueueIndex << ": " << app.name;

		DownloadInfo_t info;
		if (!Apps::getDownloadInfo(app.gameId, info))
		{
			continue;
		}

		//TODO: Print state flags
		out << " " << Utils::bytesToString(info.info.download.bytesDownloaded)
			<< "/" << Utils::bytesToString(info.info.download.bytesTotal);

		if (info.info.updateError != EAppUpdateError::NoError)
		{
			out << " " << EAppUpdateError_ToString(info.info.updateError);
		}
		
		totalBytes += info.info.download.bytesTotal;
	}

	if (totalBytes)
	{
		out << "\n \nTotal bytes to download: " << Utils::bytesToString(totalBytes);
	}

	if (needsUpdate.size() > 0)
	{
		out << "\n \nUpdate required:";
	}

	for (const auto& app : needsUpdate)
	{
		out << "\n" << app.name.c_str();
	}

	out <<  "\n";
	return out.str();
}

static std::string am_downloads_priority(const CCommand& cmd, const std::vector<std::string>& args)
{
	if (args.size() < 2)
	{
		return cmd.getHelp();
	}

	App_t app;
	int32_t queueIndex;
	std::string err;

	if (!cmd.args[0].parseApp(args[0], app, err) || !cmd.args[1].parseNumber(args[1], queueIndex, err))
	{
		return err;
	}

	Steam::appMan->setAppDownloadQueueIndex(app.gameId, queueIndex);
	return Utils::format("Set download queue index for %s to %i\n", app.name.c_str(), queueIndex);
}

static std::string am_downloads_start_stop(const CCommand& cmd, const std::vector<std::string>& args)
{
	const bool newState = !Steam::appMan->isDownloadingEnabled();
	Steam::appMan->setDownloadingEnabled(newState);

	return Utils::format("Downloads %s\n", newState ? "enabled" : "disabled");
}

static std::string am_downloads_update(const CCommand& cmd, const std::vector<std::string>& args)
{
	auto apps = std::vector<App_t>();

	if (args.size() < 1)
	{
		apps = Apps::getApps(true);
		apps.erase(std::remove_if(apps.begin(), apps.end(), [](const App_t& app)
		{
			return !static_cast<bool>(app.stateFlags & EAppState::UpdateRequired);
		}), apps.end());
	}
	else
	{
		App_t app;
		std::string err;

		if (!cmd.args[0].parseApp(args[0], app, err))
		{
			return err;
		}

		apps.emplace_back(app);
	}

	auto out = std::ostringstream();

	for (const auto& app : apps)
	{
		const auto library = Steam::appMan->getAppLibraryFolder(app.gameId);
		Steam::appMan->installApp(app.gameId, library, false);
		out << "Updating " << app.name << "\n";
	}

	return out.str();
}

static std::string am_install(const CCommand& cmd, const std::vector<std::string>& args)
{
	if (args.size() < 1)
	{
		const auto apps = Apps::getApps(true);
		const auto libs = Apps::getLibraries();

		std::ostringstream out;

		for (const auto& app : apps)
		{
			char installDir[MAX_PATH_SIZE];
			Steam::appMan->getAppInstallDir(app.gameId, installDir, sizeof(installDir));

			out << Utils::format("%s -> %s\n", app.name.c_str(), installDir);
		}

		return out.str();
	}

	if (args.size() < 2)
	{
		return cmd.getHelp();
	}

	App_t app;
	Library_t library;
	std::string err;

	if (!cmd.args[0].parseApp(args[0], app, err) || !cmd.args[1].parseLibrary(args[1], library, err))
	{
		return err;
	}

	const auto installErr = Steam::appMan->installApp(app.gameId, library.index, false);
	if (installErr == EAppUpdateError::NoError)
	{
		return Utils::format("Installing %s into %s\n", app.name.c_str(), library.path.c_str());
	}

	return Utils::format("Failed installing %s, %s!\n", app.name.c_str(), EAppUpdateError_ToString(installErr));
}

static std::string am_launch(const CCommand& cmd, const std::vector<std::string>& args)
{
	if (args.size() < 1)
	{
		return cmd.getHelp();
	}

	App_t app;
	std::string err;

	if (!cmd.args[0].parseApp(args[0], app, err))
	{
		return err;
	}

	int32_t launchOption = -1;

	if (args.size() >= 2 && !cmd.args[1].parseNumber(args[1], launchOption, err))
	{
		return err;
	}

	Apps::launchApp(app.gameId);
	return Utils::format("Queued applaunch for %s %i\n", app.name.c_str(), launchOption);
}

static std::string am_uninstall(const CCommand& cmd, const std::vector<std::string>& args)
{
	if (args.size() < 1)
	{
		return cmd.getHelp();
	}

	App_t app;
	std::string err;
	if (!cmd.args[0].parseApp(args[0], app, err))
	{
		return err;
	}

	const auto uninstallErr = Steam::appMan->uninstallApp(app.gameId);
	if (uninstallErr == EAppUpdateError::NoError)
	{
		return Utils::format("Uninstalling %s...\n", app.name.c_str());
	}

	return Utils::format("Failed uninstalling %s, %s!\n", app.name.c_str(), EAppUpdateError_ToString(uninstallErr));
}

static std::string am_launch_args(const CCommand& cmd, const std::vector<std::string>& args)
{
	auto apps = std::vector<App_t>();
	std::string err;

	if (args.size() < 1)
	{
		apps = Apps::getApps();
	}
	else
	{
		App_t app;
		if (!cmd.args[0].parseApp(args[0], app, err))
		{
			return err;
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

static std::string cloud_sync(const CCommand& cmd, const std::vector<std::string>& args)
{
	if (args.size() < 2)
	{
		return cmd.getHelp();
	}

	ERemoteStorageSyncDirection direction;
	App_t app;
	std::string err;

	if (!cmd.args[0].parseCloudDirection(args[0], direction, err))
	{
		return err;
	}
	else if (!cmd.args[1].parseApp(args[1], app, err))
	{
		return err;
	}

	Apps::syncCloud(app.gameId, direction);
	return "";
}

static std::string friends_list(const CCommand& cmd, const std::vector<std::string>& args)
{
	bool includeOffline = false;

	if (args.size() > 0)
	{
		std::string err;

		if (!cmd.args[0].parseBoolean(args[0], includeOffline, err))
		{
			return err;
		}
	}

	const auto friends = Friends::getFriends(includeOffline);
	auto out = std::ostringstream();

	for (const auto& frnd : friends)
	{
		out << frnd.name << " " << EPersonaState_ToString(frnd.personaState) << " -> " << frnd.steamId.id64 << "\n";
	}

	return out.str();
}

static std::string friends_persona(const CCommand& cmd, const std::vector<std::string>& args)
{
	if (args.size() < 1)
	{
		const auto steamId = Steam::user->getSteamId();
		const auto state = Steam::friends->getFriendPersonaState(steamId);

		return Utils::format
		(
			"%s persona state %s\n",
			Steam::friends->getPersonaName(),
			EPersonaState_ToString(state)
		);
	}

	EPersonaState state;
	std::string err;

	if (!cmd.args[0].parsePersonaState(args[0], state, err))
	{
		return err;
	}

	Steam::friends->setPersonaState(state);
	return Utils::format("Set persona state to %s\n", args[0].c_str());
}

static std::string status(const CCommand& cmd, const std::vector<std::string>& args)
{
	char name[128];
	Steam::user->getAccountName(name, sizeof(name));

	return Utils::format("%s is %s", name, ELogonState_ToString(Steam::user->getLogonState()));
}

static std::string store(const CCommand& cmd, const std::vector<std::string>& args)
{
	if (args.size() < 2)
	{
		return cmd.getHelp();
	}

	EConfigStore store;
	std::string err;
	if (!cmd.args[0].parseConfigStore(args[0], store, err))
	{
		return err;
	}

	const auto settings = Config::getSettings(store, args[1]);
	auto out = std::ostringstream();

	for (const auto& setting : settings)
	{
		out << setting << "\n";
	}

	return out.str();
}

static std::string store_bool(const CCommand& cmd, const std::vector<std::string>& args)
{
	if (args.size() < 2)
	{
		return cmd.getHelp();
	}

	const auto& name = args[1];
	EConfigStore store;
	std::string err;

	if (!cmd.args[0].parseConfigStore(args[0], store, err))
	{
		return err;
	}

	if (args.size() < 3)
	{
		return Utils::format("%s is %i\n", name.c_str(), Steam::configStore->getBool(store, name.c_str(), false));
	}

	uint32_t value;
	if (!cmd.args[2].parseNumber(args[2], value, err))
	{
		return err;
	}

	if (!Steam::configStore->setBool(store, name.c_str(), value))
	{
		return Utils::format("Failed to set %s to %s!\n", name.c_str(), value ? "true" : "false");
	}

	Steam::configStore->flushToDisk(false);

	return Utils::format("Set %s to %s\n", name.c_str(), value ? "true" : "false");
}

static std::string store_int(const CCommand& cmd, const std::vector<std::string>& args)
{
	if (args.size() < 2)
	{
		return cmd.getHelp();
	}

	const auto& name = args[1];
	EConfigStore store;
	std::string err;

	if (!cmd.args[0].parseConfigStore(args[0], store, err))
	{
		return err;
	}

	if (args.size() < 3)
	{
		return Utils::format("%s is %i\n", name.c_str(), Steam::configStore->getInt(store, name.c_str(), 0));
	}

	int32_t value;
	if (!cmd.args[2].parseNumber(args[2], value, err))
	{
		return err;
	}

	if (!Steam::configStore->setInt(store, name.c_str(), value))
	{
		return Utils::format("Failed to set %s to %i!\n", name.c_str(), value);
	}

	Steam::configStore->flushToDisk(false);

	return Utils::format("Set %s to %i\n", name.c_str(), value);
}

static std::string store_uint(const CCommand& cmd, const std::vector<std::string>& args)
{
	if (args.size() < 2)
	{
		return cmd.getHelp();
	}

	const auto& name = args[1];
	EConfigStore store;
	std::string err;

	if (!cmd.args[0].parseConfigStore(args[0], store, err))
	{
		return err;
	}

	if (args.size() < 3)
	{
		return Utils::format("%s is %lu\n", name.c_str(), Steam::configStore->getUInt64(store, name.c_str(), 0));
	}

	uint64_t value;
	if (!cmd.args[2].parseNumber(args[2], value, err))
	{
		return err;
	}

	if (!Steam::configStore->setUInt64(store, name.c_str(), value))
	{
		return Utils::format("Failed to set %s to %lu!\n", name.c_str(), value);
	}

	Steam::configStore->flushToDisk(false);

	return Utils::format("Set %s to %lu\n", name.c_str(), value);
}

static std::string store_float(const CCommand& cmd, const std::vector<std::string>& args)
{
	if (args.size() < 2)
	{
		return cmd.getHelp();
	}

	const auto& name = args[1];
	EConfigStore store;
	std::string err;

	if (!cmd.args[0].parseConfigStore(args[0], store, err))
	{
		return err;
	}

	if (args.size() < 3)
	{
		return Utils::format("%s is %f\n", name.c_str(), Steam::configStore->getFloat(store, name.c_str(), 0));
	}

	float value;
	if (!cmd.args[2].parseNumber(args[2], value, err))
	{
		return err;
	}

	if (!Steam::configStore->setFloat(store, name.c_str(), value))
	{
		return Utils::format("Failed to set %s to %f!\n", name.c_str(), value);
	}

	Steam::configStore->flushToDisk(false);

	return Utils::format("Set %s to %f\n", name.c_str(), value);
}

static std::string store_string(const CCommand& cmd, const std::vector<std::string>& args)
{
	if (args.size() < 2)
	{
		return cmd.getHelp();
	}

	const auto& name = args[1];
	const auto& value = args[2];
	EConfigStore store;
	std::string err;

	if (!cmd.args[0].parseConfigStore(args[0], store, err))
	{
		return err;
	}

	if (args.size() < 3)
	{
		return Utils::format("%s is %s\n", name.c_str(), Steam::configStore->getString(store, name.c_str(), ""));
	}

	if (!Steam::configStore->setString(store, name.c_str(), value.c_str()))
	{
		return Utils::format("Failed to set %s to %s!\n", name.c_str(), value.c_str());
	}

	Steam::configStore->flushToDisk(false);

	return Utils::format("Set %s to %s\n", name.c_str(), value.c_str());
}

std::vector<CCommand> Commands::commands = std::vector<CCommand>();

void Commands::init()
{
	addCommand
	(
		"help",
		"List all commands",
		{ },
		help
	);

	addCommand
	(
		"al",
		"List all apps the logged in account owns",
		{ },
		apps_list
	);

	addCommand
	(
		"an",
		"Get app name",
		{
			Argument_t(ECommandArgument::App)
		},
		apps_name
	);

	addCommand
	(
		"ami",
		"List installed apps or install app",
		{
			Argument_t(ECommandArgument::App, true),
			Argument_t(ECommandArgument::Library, true)
		},
		am_install
	);

	addCommand
	(
		"amd",
		"Display downloads stats",
		{ },
		am_downloads
	);

	addCommand
	(
		"amdp",
		"Set downloading app's queue index",
		{
			Argument_t { ECommandArgument::App },
			Argument_t { ECommandArgument::Number }
		},
		am_downloads_priority
	);

	addCommand
	(
		"amdu",
		"Update app(s)",
		{
			Argument_t { ECommandArgument::InstalledApp, true }
		},
		am_downloads_update
	);

	addCommand
	(
		"amds",
		"Start/stop downloading",
		{ },
		am_downloads_start_stop
	);

	addCommand
	(
		"aml",
		"Launch app",
		{
			Argument_t(ECommandArgument::InstalledApp)
		},
		am_launch
	);

	addCommand
	(
		"amla",
		"Get or set app launch options",
		{
			Argument_t(ECommandArgument::App, true),
			Argument_t(ECommandArgument::String, true)
		},
		am_launch_args
	);

	addCommand
	(
		"amu",
		"Uninstall app",
		{
			Argument_t(ECommandArgument::InstalledApp)
		},
		am_uninstall
	);

	addCommand
	(
		"cs",
		"Synchronize cloud for app",
		{
			Argument_t(ECommandArgument::CloudDirection),
			Argument_t(ECommandArgument::InstalledApp)
		},
		cloud_sync
	);

	addCommand
	(
		"fl",
		"List friends",
		{
			Argument_t { ECommandArgument::Boolean, true }
		},
		friends_list
	);

	addCommand
	(
		"fp",
		"Get or set own persona state",
		{
			Argument_t(ECommandArgument::PersonaState, true)
		},
		friends_persona
	);

	addCommand
	(
		"s",
		"Recursively list config store keys",
		{
			Argument_t { ECommandArgument::ConfigStore },
			Argument_t { ECommandArgument::String }
		},
		store
	);
	addCommand
	(
		"sb",
		"Get or set boolean value",
		{
			Argument_t { ECommandArgument::ConfigStore },
			Argument_t { ECommandArgument::String },
			Argument_t { ECommandArgument::Number, true }
		},
		store_bool
	);
	addCommand
	(
		"si",
		"Get or set integer value",
		{
			Argument_t { ECommandArgument::ConfigStore },
			Argument_t { ECommandArgument::String },
			Argument_t { ECommandArgument::Number, true }
		},
		store_int
	);
	addCommand
	(
		"su",
		"Get or set unsigned long value",
		{
			Argument_t { ECommandArgument::ConfigStore },
			Argument_t { ECommandArgument::String },
			Argument_t { ECommandArgument::Number, true }
		},
		store_uint
	);
	addCommand
	(
		"sf",
		"Get or set floating point value",
		{
			Argument_t { ECommandArgument::ConfigStore },
			Argument_t { ECommandArgument::String },
			Argument_t { ECommandArgument::Number, true }
		},
		store_float
	);
	addCommand
	(
		"ss",
		"Get or set string value",
		{
			Argument_t { ECommandArgument::ConfigStore },
			Argument_t { ECommandArgument::String },
			Argument_t { ECommandArgument::Number, true }
		},
		store_string
	);

	addCommand
	(
		"status",
		"Display status",
		{ },
		status
	);
}

void Commands::addCommand(const std::string& cmd, const std::string& desc, const std::vector<Argument_t>& args, const CCommand::RunFn_t run)
{
	commands.emplace_back(cmd, desc, args, run);
}

const CCommand* Commands::getCmd(const std::string& input, std::vector<std::string>& argsOut, const bool includePadding)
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
	if (includePadding && input.ends_with(" "))
	{
		split.emplace_back("");
	}

	for (const auto& cmd : commands)
	{
		if (split[0] == cmd.command)
		{
			split.erase(split.begin());
			argsOut = split;

			return &cmd;
		}
	}

	return nullptr;
}
