#include "command.hpp"

#include "helpers/apps.hpp"
#include "helpers/compat.hpp"
#include "helpers/config.hpp"
#include "helpers/friends.hpp"
#include "helpers/keyvalues.hpp"

#include "utils.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <sstream>
#include <unistd.h>
#include <utility>
#include <vector>

#include <readline/readline.h>

#include "tree-sitter-slssteamclient.h"
#include <tree_sitter/api.h>


constexpr static const char* TIME_FORMAT = "%Y-%m-%d %H:%M:%S";

const std::unordered_map<ECommandArgument, const char*> ECommandArgumentStrings
{
	std::make_pair(ECommandArgument::Boolean, "boolean"),
	std::make_pair(ECommandArgument::Number, "number"),
	std::make_pair(ECommandArgument::String, "string"),

	std::make_pair(ECommandArgument::Command, "cmd"),

	std::make_pair(ECommandArgument::App, "app"),
	std::make_pair(ECommandArgument::InstalledApp, "app"),
	std::make_pair(ECommandArgument::CompatTool, "tool"),
	std::make_pair(ECommandArgument::LaunchOption, "exe"),
	std::make_pair(ECommandArgument::Library, "library"),

	std::make_pair(ECommandArgument::ConfigStore, "store"),

	std::make_pair(ECommandArgument::CloudDirection, "direction"),

	std::make_pair(ECommandArgument::Friend, "friend"),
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

Argument_t::Argument_t(const ECommandArgument type, const std::string& description, const bool optional) : type(type), description(description), optional(optional) { }

bool Argument_t::parseApp(const std::string& arg, App_t& out, std::string& err) const
{
	const auto installedOnly = type == ECommandArgument::InstalledApp;
	const auto apps = Apps::getApps(installedOnly);

	for (const auto& app : apps)
	{
		if (arg == app.name || arg == std::to_string(app.gameId))
		{
			out = app;
			return true;
		}
	}

	err = Utils::format("App %s not found!\n", arg.c_str());
	return false;
}
	
bool Argument_t::parseCompat(const std::string& arg, CompatTool_t& out, std::string& err) const
{
	const auto tools = Compat::getTools();
	for (const auto& tool : tools)
	{
		if (tool.name == arg || tool.displayName == arg)
		{
			out = tool;
			return true;
		}
	}

	err = Utils::format("Compatibility tool %s not found!\n", arg.c_str());
	return false;
}

bool Argument_t::parseLaunchOption(const std::string& arg, const App_t& app, LaunchOption_t& out, std::string& err) const
{
	const auto options = Apps::getLaunchOptions(app.gameId);
	for (const auto& option : options)
	{
		if (arg == option.exe || arg == option.descrption || std::to_string(option.index) == arg)
		{
			out = option;
			return true;
		}
	}

	err = Utils::format("Launch option %s not found!\n", arg.c_str());
	return false;
}

bool Argument_t::parseLibrary(const std::string& arg, Library_t& out, std::string& err) const
{
	const auto libraries = Apps::getLibraries();

	for (const auto& library : libraries)
	{
		if (arg == library.path || arg == std::to_string(library.index))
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
		if (arg == store.second)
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

bool Argument_t::parseFriend(const std::string& arg, Friend_t& out, std::string& err) const
{
	const auto friends = Friends::getFriends(true);

	for (const auto& frnd : friends)
	{
		if (arg == frnd.name || arg == std::to_string(frnd.steamId.id64))
		{
			out = frnd;
			return true;
		}
	}

	err = Utils::format("Friend %s not found!\n", arg.c_str());
	return false;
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

std::string Argument_t::toString(const bool verbose) const
{
	std::string ret;

	if (verbose)
	{
		ret = Utils::format("%s -> %s", description.c_str(), ECommandArgument_ToString(type));
	}
	else
	{
		ret = Utils::format("%s", ECommandArgument_ToString(type));
	}

	if (optional)
	{
		return Utils::format("[%s]", ret.c_str());
	}

	return ret;
}

CCommand::CCommand(const std::string& cmd, const std::string& description, const std::vector<Argument_t>& args, const RunFn_t runFn)
: command(cmd), description(description), args(args), runFn(runFn) { }

std::vector<std::string> CCommand::autocomplete(const std::vector<std::string>& inputArgs, const std::string& input) const
{
	const auto index = inputArgs.size() - 1;
	if (args.size() <= index)
	{
		return { };
	}

	std::vector<std::string> matches;

	const auto collectArg = [&matches, &input](const std::string& arg)
	{
		if (arg.compare(0, input.size(), input) == 0)
		{
			matches.emplace_back(arg);
		}
	};

	const auto& arg = args.at(index);

	if (arg.type == ECommandArgument::Boolean)
	{
		const auto options = std::vector<std::string> { "true", "yes", "false", "no" };
		for (const auto& option : options)
		{
			collectArg(option);
		}
	}
	else if (arg.type == ECommandArgument::Command)
	{
		for (const auto& option : Commands::commands)
		{
			collectArg(option.command);
		}
	}
	else if (arg.type == ECommandArgument::App || arg.type == ECommandArgument::InstalledApp)
	{
		const bool installedOnly = arg.type == ECommandArgument::InstalledApp;
		const auto apps = Apps::getApps(installedOnly);

		for (const auto& app : apps)
		{
			collectArg(app.name);
			collectArg(std::to_string(app.gameId));
		}
	}
	else if (arg.type == ECommandArgument::CompatTool)
	{
		const auto tools = Compat::getTools();
		for (const auto& tool : tools)
		{
			collectArg(tool.displayName);
			collectArg(tool.name);
		}
	}
	else if (arg.type == ECommandArgument::LaunchOption)
	{
		//Specify int since index is size_t
		for (int i = index - 1; i >= 0; i--)
		{
			const auto& arg = args.at(i);
			if (arg.type != ECommandArgument::App && arg.type != ECommandArgument::InstalledApp)
			{
				continue;
			}

			App_t app;
			std::string err;

			if (!arg.parseApp(inputArgs[i], app, err))
			{
				break;
			}

			const auto options = Apps::getLaunchOptions(app.gameId);

			for (const auto& option : options)
			{
				collectArg(option.exe);
				collectArg(option.descrption);
				collectArg(std::to_string(option.index));
			}

			break;
		}
	}
	else if (arg.type == ECommandArgument::Library)
	{
		const auto libraries = Apps::getLibraries();

		for (const auto& library : libraries)
		{
			collectArg(library.path);
			collectArg(std::to_string(library.index));
		}
	}
	else if (arg.type == ECommandArgument::ConfigStore)
	{
		for (const auto& store : EConfigStoreStrings)
		{
			collectArg(store.second);
		}
	}
	else if (arg.type == ECommandArgument::CloudDirection)
	{
		const auto dirs = std::vector<std::string> { "up", "down" };
		for (const auto& dir : dirs)
		{
			collectArg(dir);
		}
	}
	else if (arg.type == ECommandArgument::Friend)
	{
		const auto friends = Friends::getFriends(true);
		for (const auto& frnd : friends)
		{
			collectArg(frnd.name);
			collectArg(std::to_string(frnd.steamId.id64));
		}
	}
	else if (arg.type == ECommandArgument::PersonaState)
	{
		for (const auto& state : EPersonaStateStrings)
		{
			collectArg(state.second);
		}
	}

	return matches;
}

std::string CCommand::getHelp(const bool verbose) const
{
	std::ostringstream argsSS;

	for (const auto& arg : args)
	{
		if (argsSS.str().size() > 0)
		{
			argsSS << (verbose ? ", " : " ");
		}

		argsSS << arg.toString(verbose);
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
	if (args.size() < 1)
	{
		std::ostringstream ss;

		for (const auto& cmd : Commands::commands)
		{
			ss << cmd.getHelp();
		}

		return ss.str();
	}

	for (const auto& icmd : Commands::commands)
	{
		if (icmd.command == args[0])
		{
			return icmd.getHelp(true);
		}
	}

	return Utils::format("Command %s not found!\n", args[0].c_str());
}

static std::string exit(const CCommand& cmd, const std::vector<std::string>& args)
{
	Steam::shutdown();
	return "Bye\n";
}

static std::string shutdown(const CCommand& cmd, const std::vector<std::string>& args)
{
	Steam::shutdown(true);
	return "Shutting down. Bye\n";
}

static std::string status(const CCommand& cmd, const std::vector<std::string>& args)
{
	char name[128];
	Steam::user->getAccountName(name, sizeof(name));

	return Utils::format("%s is %s", name, ELogonState_ToString(Steam::user->getLogonState()));
}

static std::string apps_info(const CCommand& cmd, const std::vector<std::string>& args)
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

	std::ostringstream out;

	for (const auto& tpl : EAppInfoSectionStrings)
	{
		std::vector<uint8_t> binary;
		const auto size = Steam::apps->getAppDataSection(app.gameId, tpl.first, nullptr, 0, false);

		if (size < 1)
		{
			continue;
		}

		binary.resize(size);
		Steam::apps->getAppDataSection(app.gameId, tpl.first, binary.data(), binary.size(), false);

		KeyValues_t kv { };
		if (!KeyValues_t::readAsBinary(binary.data(), kv))
		{
			out << "Failed to parse " << tpl.second << "\n";
			continue;
		}

		out << kv.toString() << "\n";
	}

	return out.str();
}

static std::string apps_list(const CCommand& cmd, const std::vector<std::string>& args)
{
	const auto apps = Apps::getApps();
	std::ostringstream ss;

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

static std::string am_betas(const CCommand& cmd, const std::vector<std::string>& args)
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

	char active[64];
	const bool hasActive = Steam::appMan->getActiveBeta(app.gameId, active, sizeof(active));

	if (args.size() < 2)
	{
		uint32_t pub, priv;
		const auto num = Steam::appMan->getNumBetas(app.gameId, &pub, &priv);

		std::ostringstream out;

		for (auto i = 0u; i < num; i++)
		{
			uint32_t flags, buildId;
			char name[32];
			char description[64];
			timestamp_t timestamp;

			if (!Steam::appMan->getBetaInfo(app.gameId, i, &flags, &buildId, name, sizeof(name), description, sizeof(description), &timestamp))
			{
				out << "Failed info for beta" << i << "\n";
				continue;
			}

			const bool isActive = hasActive && strcmp(name, active) == 0;
			const time_t time(timestamp);

			if (isActive)
			{
				out << "[" << name << "]";
			}
			else
			{
				out << name;
			}

			out << ": ";

			if (strlen(description) > 0)
			{
				out << description << ", ";
			}

			out << "build id " << buildId << ", updated at " << std::put_time(std::localtime(&time), TIME_FORMAT) << "\n";
		}

		return out.str();
	}

	if (!Steam::appMan->setActiveBeta(app.gameId, args[1].c_str()))
	{
		return Utils::format("Failed to set beta for %s!\n", app.name.c_str());
	}

	return Utils::format("Set beta to %s for %s\n", args[1].c_str(), app.name.c_str());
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
Connections: %u
Speed: %s/s
Total Downloaded: %s
)";

	std::ostringstream out;

	out << Utils::format
	(
		format,
		stats.connections,
		Utils::bytesToString(stats.bytesPerSecond).c_str(),
		Utils::bytesToString(stats.totalBytesDownloaded).c_str()
	);

	const auto apps = Apps::getApps();

	std::vector<DownloadInfo_t> queue;
	std::vector<DownloadInfo_t> needsUpdate;

	for (const auto& app : apps)
	{
		DownloadInfo_t info { };
		if (!Apps::getDownloadInfo(app.gameId, info))
		{
			continue;
		}

		if (info.downloadQueueIndex != -1)
		{
			queue.emplace_back(info);
		}
		else if (static_cast<bool>(info.stateFlags & EAppState::UpdateRequired))
		{
			needsUpdate.emplace_back(info);
		}
	}

	std::sort(queue.begin(), queue.end(), [](const DownloadInfo_t& lhs, const DownloadInfo_t& rhs)
	{
		return lhs.downloadQueueIndex < rhs.downloadQueueIndex;
	});

	if (queue.size() > 0)
	{
		out << " \nQueue:";
	}

	uint64_t totalBytes = 0;
	uint64_t totalDownloaded = 0;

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
		totalDownloaded += info.info.download.bytesDownloaded;

		const auto eta = (static_cast<double>(totalBytes - totalDownloaded) / stats.bytesPerSecond) * 1000.0;
		if (std::isnan(eta) || std::isinf(eta))
		{
			continue;
		}

		out << " (" << Utils::durationToString(eta) << ")";
	}

	if (totalBytes)
	{
		out << "\n \nTotal bytes to download: " << Utils::bytesToString(totalDownloaded) << "/" << Utils::bytesToString(totalBytes);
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
	std::vector<App_t> needsUpdate;

	if (args.size() < 1)
	{
		const auto apps = Apps::getApps(true);
		for (const auto& app : apps)
		{
			DownloadInfo_t info { };
			if (!Apps::getDownloadInfo(app.gameId, info) || !static_cast<bool>(info.stateFlags & EAppState::UpdateRequired))
			{
				continue;
			}

			needsUpdate.emplace_back(app);
		}
	}
	else
	{
		App_t app;
		std::string err;

		if (!cmd.args[0].parseApp(args[0], app, err))
		{
			return err;
		}

		needsUpdate.emplace_back(app);
	}

	std::ostringstream out;

	for (const auto& app : needsUpdate)
	{
		const auto library = Steam::appMan->getAppLibraryFolder(app.gameId);
		const auto error = Steam::appMan->installApp(app.gameId, library, false);
		if (error != EAppUpdateError::NoError)
		{
			out << "Failed updating " << app.name << ": " << EAppUpdateError_ToString(error);
			continue;
		}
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
	LaunchOption_t opt { -1, "Default" };
	std::string err;

	if (!cmd.args[0].parseApp(args[0], app, err))
	{
		return err;
	}

	if (args.size() >= 2 && !cmd.args[1].parseLaunchOption(args[1], app, opt, err))
	{
		return err;
	}

	Apps::launchApp(app.gameId, opt.index);
	return Utils::format("Queued applaunch for %s with %s\n", app.name.c_str(), opt.exe.c_str());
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
	std::vector<App_t> apps;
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
	std::ostringstream out;

	for (const auto& app : apps)
	{
		std::ostringstream keySS;
		keySS << "Software\\Valve\\Steam\\Apps\\" << app.gameId << "\\LaunchOptions";

		const auto storedArgs = Steam::config->getString(EConfigStore::UserLocal, keySS.str().c_str(), "");

		if (singleApp && args.size() > 1)
		{
			Steam::config->setString(EConfigStore::UserLocal, keySS.str().c_str(), args[1].c_str());
			Steam::config->flushToDisk(false);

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

static std::string cloud_enable(const CCommand& cmd, const std::vector<std::string>& args)
{
	std::vector<App_t> apps;

	if (args.size() < 1)
	{
		apps = Apps::getApps(true);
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

	if (args.size() < 2)
	{
		std::ostringstream out;

		for (const auto& app : apps)
		{
			out << app.name << ": " << (Steam::storage->isCloudEnabledForApp(app.gameId) ? "yes" : "no") << "\n";
		}

		return out.str();
	}

	bool enable;
	std::string err;
	if (!cmd.args[1].parseBoolean(args[1], enable, err))
	{
		return err;
	}

	const auto& app = apps[0];
	Steam::storage->setCloudEnabledForApp(app.gameId, enable);

	return Utils::format("%s cloud for %s\n", Steam::storage->isCloudEnabledForApp(app.gameId) ? "Enabled" : "Disabled", app.name.c_str());
}

static std::string cloud_enable_account(const CCommand& cmd, const std::vector<std::string>& args)
{
	bool enable;
	std::string err;

	if (args.size() < 1)
	{
		goto done;
	}

	if (!cmd.args[0].parseBoolean(args[0], enable, err))
	{
		return err;
	}

	Steam::storage->setCloudEnabledForAccount(enable);

done:
	return Utils::format("Cloud %s globally\n", Steam::storage->isCloudEnabledForAccount() ? "enabled" : "disabled");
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

	if (!cmd.args[0].parseCloudDirection(args[0], direction, err) || !cmd.args[1].parseApp(args[1], app, err))
	{
		return err;
	}

	Apps::syncCloud(app.gameId, direction);
	return "";
}

static std::string compat_tool(const CCommand& cmd, const std::vector<std::string>& args)
{
	if (!Steam::compat->isCompatLayerEnabled())
	{
		return "Compatibility layer is disabled!\n";
	}


	if (args.size() < 1)
	{
		auto apps = Apps::getApps(true);
		apps.emplace_back(0, "Default");

		std::ostringstream out;

		for (const auto& app : apps)
		{
			const auto tool = Steam::compat->getCompatToolName(app.gameId);
			out << app.name << ": ";

			if (!tool)
			{
				out << "Default\n";
				continue;
			}

			const auto name = Steam::compat->getDisplayName(tool);
			out << name << " (" << tool << ")\n";
		}

		return out.str();
	}

	App_t app;
	std::string err;
	if (!cmd.args[0].parseApp(args[0], app, err))
	{
		return err;
	}

	if (args.size() < 2)
	{
		Steam::compat->specifyCompatTool(app.gameId, "", "", 250);
		return Utils::format("Cleared compat tool for %s\n", app.name.c_str());
	}

	CompatTool_t tool;
	if (!cmd.args[1].parseCompat(args[1], tool, err))
	{
		return err;
	}

	Steam::compat->specifyCompatTool(app.gameId, tool.name.c_str(), "", 250);
	return Utils::format("Set compat tool for %s to %s\n", app.name.c_str(), tool.displayName.c_str());
}

static std::string compat_tool_list(const CCommand& cmd, const std::vector<std::string>& args)
{
	std::ostringstream out;
	const auto tools = Compat::getTools();

	for (const auto& tool : tools)
	{
		out << tool.displayName << " (" << tool.name << ")\n";
	}

	return out.str();
}

static std::string friends_invite(const CCommand& cmd, const std::vector<std::string>& args)
{
	GamePlayed_t gamePlayed { };
	if (!Steam::friends->getFriendGamePlayed(Steam::user->getSteamId(), &gamePlayed))
	{
		return "Failed to get game played on self!\n";
	}

	if (args.size() < 1)
	{
		return Friends::getInviteLink(gamePlayed);
	}

	Friend_t frnd;
	std::string err;

	if (!cmd.args[0].parseFriend(args[0], frnd, err))
	{
		return err;
	}

	if (!Friends::invite(frnd.steamId, gamePlayed))
	{
		return Utils::format("Failed to invite %s to %lu!\n", frnd.name.c_str(), gamePlayed.gameId);
	}

	return Utils::format("Invited %s to %lu!\n", frnd.name.c_str(), gamePlayed.gameId);
}

static std::string friends_list(const CCommand& cmd, const std::vector<std::string>& args)
{
	auto includeOffline = false;

	if (args.size() > 0)
	{
		std::string err;

		if (!cmd.args[0].parseBoolean(args[0], includeOffline, err))
		{
			return err;
		}
	}

	const auto friends = Friends::getFriends(includeOffline);
	std::ostringstream out;

	for (const auto& frnd : friends)
	{
		out << frnd.name << " " << EPersonaState_ToString(frnd.personaState) << " -> " << frnd.steamId.id64 << "\n";
	}

	return out.str();
}

static std::string friends_message(const CCommand& cmd, const std::vector<std::string>& args)
{
	if (args.size() < 1)
	{
		std::ostringstream ss;
		std::vector<Friend_t::Message_t> msgs;

		Friends::messageHistoryMutex.lock_shared();
		for (const auto& tpl : Friends::messageHistory)
		{
			for (const auto& msg : tpl.second)
			{
				msgs.emplace_back(msg);
			}
		}
		Friends::messageHistoryMutex.unlock_shared();

		std::sort(msgs.begin(), msgs.end(), [](const auto& lhs, const auto& rhs)
		{
			return lhs.timestamp < rhs.timestamp;
		});

		std::unordered_map<uint64_t, const char*> names;
		std::ostringstream out;
		for (const auto& msg : msgs)
		{
			if (!names.contains(msg.chat.id64))
			{
				names[msg.chat.id64] = Steam::friends->getFriendPersonaName(msg.chat.id64);
			}
			if (!names.contains(msg.sender.id64))
			{
				names[msg.sender.id64] = Steam::friends->getFriendPersonaName(msg.chat.id64);
			}

			const auto chat = Steam::friends->getFriendPersonaName(msg.chat);
			const auto sender = Steam::friends->getFriendPersonaName(msg.sender);
			const time_t time(msg.timestamp);

			out << std::put_time(std::localtime(&time), TIME_FORMAT) << ": " << chat << " -> " << sender << " -> " << msg.content << "\n";
		}

		return out.str();
	}

	Friend_t frnd;
	std::string err;

	if (!cmd.args[0].parseFriend(args[0], frnd, err))
	{
		return err;
	}

	if (args.size() < 2)
	{
		const auto msgs = frnd.fetchMessages();

		std::unordered_map<uint64_t, const char*> names;
		std::ostringstream out;

		for (const auto& msg : msgs)
		{
			//Cache to avoid spamming IPC calls
			if (!names.contains(msg.sender.id64))
			{
				names[msg.sender.id64] = Steam::friends->getFriendPersonaName(msg.sender);
			}

			const time_t time(msg.timestamp);
			out << std::put_time(std::localtime(&time), TIME_FORMAT) << ": " << names.at(msg.sender.id64) << " -> " << msg.content << "\n";
		}

		return out.str();
	}

	if (!Steam::friends->sendMsgToFriend(frnd.steamId, EChatMessageFlags::Message, args[1].c_str()))
	{
		return Utils::format("Failed to message to %s!", frnd.name.c_str());
	}

	return Utils::format("Sent message to %s\n", frnd.name.c_str());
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

	if (args.size() < 3)
	{
		std::ostringstream out;

		for (const auto& setting : settings)
		{
			out << setting.key << ": " << setting.value << "\n";
		}

		return out.str();
	}

	if (settings.size() > 1)
	{
		return Utils::format("%s has %lu children! Not setting\n", args[1].c_str(), settings.size());
	}

	if (!Steam::config->setString(store, args[1].c_str(), args[2].c_str()))
	{
		return Utils::format("Failed to set %s to %s!\n", args[1].c_str(), args[2].c_str());
	}

	return Utils::format("Set %s to %s\n", args[1].c_str(), args[2].c_str());
}

std::vector<CCommand> Commands::commands = std::vector<CCommand>();

void Commands::init()
{
	addCommand
	(
		"help",
		"Get brief overview of all commands or verbose overview of a single command",
		{
			Argument_t(ECommandArgument::Command, "command", true)
		},
		help
	);

	addCommand
	(
		"exit",
		"Exit the current IPC client",
		{ },
		exit
	);

	addCommand
	(
		"shutdown",
		"Logoff and stop the global steam instance",
		{ },
		shutdown
	);

	addCommand
	(
		"status",
		"Display status",
		{ },
		status
	);

	addCommand
	(
		"ai",
		"Print appInfo",
		{
			Argument_t(ECommandArgument::App, "app")
		},
		apps_info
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
			Argument_t(ECommandArgument::App, "app")
		},
		apps_name
	);

	addCommand
	(
		"amb",
		"List beta(s) or set beta",
		{
			Argument_t(ECommandArgument::InstalledApp, "installed app"),
			Argument_t(ECommandArgument::String, "beta name", true)
		},
		am_betas
	);

	addCommand
	(
		"ami",
		"List installed apps or install app",
		{
			Argument_t(ECommandArgument::App, "app to install", true),
			Argument_t(ECommandArgument::Library, "library", true)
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
			Argument_t(ECommandArgument::App, "app"),
			Argument_t(ECommandArgument::Number, "queue index")
		},
		am_downloads_priority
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
		"amdu",
		"Update app(s)",
		{
			Argument_t(ECommandArgument::InstalledApp, "installed app", true)
		},
		am_downloads_update
	);

	addCommand
	(
		"aml",
		"Launch app",
		{
			Argument_t(ECommandArgument::InstalledApp, "installed app"),
			Argument_t(ECommandArgument::LaunchOption, "launch option", true)
		},
		am_launch
	);

	addCommand
	(
		"amla",
		"Get or set app launch options",
		{
			Argument_t(ECommandArgument::App, "app", true),
			Argument_t(ECommandArgument::String, "launch arguments", true)
		},
		am_launch_args
	);

	addCommand
	(
		"amu",
		"Uninstall app",
		{
			Argument_t(ECommandArgument::InstalledApp, "installed app")
		},
		am_uninstall
	);

	addCommand
	(
		"ce",
		"Get or set cloud enabled for apps",
		{
			Argument_t(ECommandArgument::InstalledApp, "installed app", true),
			Argument_t(ECommandArgument::Boolean, "enable", true)
		},
		cloud_enable
	);

	addCommand
	(
		"cea",
		"Get or set cloud enabled for the currently logged in account",
		{
			Argument_t(ECommandArgument::Boolean, "enable", true)
		},
		cloud_enable_account
	);

	addCommand
	(
		"cs",
		"Synchronize cloud for app",
		{
			Argument_t(ECommandArgument::CloudDirection, "up/down"),
			Argument_t(ECommandArgument::InstalledApp, "installed app")
		},
		cloud_sync
	);

	addCommand
	(
		"ct",
		"List, clear or set game(s)' compatibility tools",
		{
			Argument_t(ECommandArgument::InstalledApp, "installed app", true),
			Argument_t(ECommandArgument::CompatTool, "compat-tool", true)
		},
		compat_tool
	);

	addCommand
	(
		"ctl",
		"List installed compatibility tools",
		{ },
		compat_tool_list
	);

	addCommand
	(
		"fi",
		"Print invite link or invite friend",
		{
			Argument_t(ECommandArgument::Friend, "friend", true)
		},
		friends_invite
	);

	addCommand
	(
		"fl",
		"List friends",
		{
			Argument_t(ECommandArgument::Boolean, "show offline", true)
		},
		friends_list
	);

	addCommand
	(
		"fm",
		"List all messages, a friend's chat room or send message to friend",
		{
			Argument_t(ECommandArgument::Friend, "friend", true),
			Argument_t(ECommandArgument::String, "message", true)
		},
		friends_message
	);

	addCommand
	(
		"fp",
		"Get or set own persona state",
		{
			Argument_t(ECommandArgument::PersonaState, "state", true)
		},
		friends_persona
	);

	addCommand
	(
		"s",
		"Recursively list config store keys or set value",
		{
			Argument_t(ECommandArgument::ConfigStore, "config store"),
			Argument_t(ECommandArgument::String, "key"),
			Argument_t(ECommandArgument::String, "value", true)
		},
		store
	);
}

void Commands::addCommand(const std::string& cmd, const std::string& desc, const std::vector<Argument_t>& args, const CCommand::RunFn_t run)
{
	commands.emplace_back(cmd, desc, args, run);
}

const CCommand* Commands::getCmd(const std::string& input, std::vector<std::string>& args, std::vector<std::string>* grep, const bool stripQuotes, const bool keepTrailingSpace)
{
	if (input.size() < 1)
	{
		return nullptr;
	}

	const auto cleanQuotes = [&stripQuotes](std::string& string, const char kind)
	{
		if (!stripQuotes || string.size() < 2)
		{
			return;
		}

		if (!string.starts_with(kind) || !string.ends_with(kind))
		{
			return;
		}

		const auto escaped = std::string("\\") + kind;
		size_t pos;

		while ((pos = string.find(escaped)) != std::string::npos)
		{
			string.erase(pos, 1);
		}

		string = string.substr(1, string.size() - 2);
	};

	std::vector<std::string> statements;
	std::vector<std::string> _grep;

	auto parser = ts_parser_new();
	ts_parser_set_language(parser, tree_sitter_slssteamclient());

	const auto tree = ts_parser_parse_string(parser, nullptr, input.c_str(), input.size());
	const auto root = ts_tree_root_node(tree);

	auto appendEmpty = false;

	for (auto i = 0u; i < ts_node_child_count(root); i++)
	{
		const auto node = ts_node_child(root, i);
		const auto start = ts_node_start_byte(node);
		const auto end = ts_node_end_byte(node);
		const auto size = end - start;

		auto val = input.substr(start, size);

		if (strcmp(ts_node_type(node), "statement") == 0)
		{
			cleanQuotes(val, '\"');
			cleanQuotes(val, '\'');
			statements.emplace_back(std::move(val));
		}
		else if (strcmp(ts_node_type(node), "grep") == 0)
		{
			_grep.emplace_back(std::move(val.substr(1)));
		}
		else if (keepTrailingSpace && strcmp(ts_node_type(node), "space") == 0)
		{
			appendEmpty = true;
			continue;
		}

		appendEmpty = false;
	}

	ts_tree_delete(tree);
	ts_parser_delete(parser);

	if (appendEmpty)
	{
		statements.emplace_back("");
	}

	for (const auto& cmd : commands)
	{
		if (statements[0] == cmd.command)
		{
			statements.erase(statements.begin());

			args = std::move(statements);
			if (grep)
			{
				*grep = std::move(_grep);
			}

			return &cmd;
		}
	}

	return nullptr;
}
