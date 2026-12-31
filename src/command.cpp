#include "command.hpp"

#include "helpers/apps.hpp"
#include "helpers/compat.hpp"
#include "helpers/config.hpp"
#include "helpers/friends.hpp"
#include "helpers/keyvalues.hpp"

#include "io.hpp"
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

static std::string help(const CommandBase& cmd, const std::optional<const CommandBase*>& verbose)
{
	if (verbose.has_value())
	{
		return verbose.value()->getHelp();
	}

	std::ostringstream ss;

	for (const auto& cmd : Commands::commands)
	{
		ss << cmd->getHelp() << "\n";
	}

	return ss.str();
}

static std::string exit(const CommandBase& cmd)
{
	if (Steam::exit == 0)
	{
		Steam::exit = 1;
		return "Queueing exit\n";
	}

	return Steam::exit == 2 ? "Shutdown already pending\n" : "Exit already pending\n";
}

static std::string shutdown(const CommandBase& cmd)
{
	if (Steam::exit == 0)
	{
		Steam::exit = 2;
		return "Queueing shutdown\n";
	}

	return Steam::exit == 2 ? "Shutdown already pending\n" : "Exit already pending\n";
}

static std::string status(const CommandBase& cmd)
{
	char name[128];
	Steam::user->getAccountName(name, sizeof(name));

	return Utils::format("%s is %s", name, ELogonState_ToString(Steam::user->getLogonState()));
}

static std::string apps_info(const CommandBase& cmd, const App& app)
{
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

		KeyValues kv { };
		if (!KeyValues::readAsBinary(binary.data(), kv))
		{
			out << "Failed to parse " << tpl.second << "\n";
			continue;
		}

		out << kv.toString() << "\n";
	}

	return out.str();
}

static std::string apps_list(const CommandBase& cmd)
{
	const auto apps = Apps::getApps();
	std::ostringstream ss;

	for (const auto& app : apps)
	{
		ss << Utils::format("%s -> %lu\n", app.name.c_str(), app.gameId);
	}

	return ss.str();
}

static std::string apps_name(const CommandBase& cmd, const App& app)
{
	return Utils::format("%s\n", app.name.c_str());
}

static std::string am_betas(const CommandBase& cmd, const App& app, const std::optional<std::string>& beta)
{
	if (beta.has_value())
	{
		if (!Steam::appMan->setActiveBeta(app.gameId, beta->c_str()))
		{
			return Utils::format("Failed to set beta for %s!\n", app.name.c_str());
		}

		return Utils::format("Set beta to %s for %s\n", beta->c_str(), app.name.c_str());
	}

	char active[64];
	const bool hasActive = Steam::appMan->getActiveBeta(app.gameId, active, sizeof(active));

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

static std::string am_downloads(const CommandBase& cmd)
{
	DownloadStats stats { };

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

	std::vector<DownloadInfo> queue;
	std::vector<DownloadInfo> needsUpdate;

	for (const auto& app : apps)
	{
		DownloadInfo info { };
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

	std::sort(queue.begin(), queue.end(), [](const DownloadInfo& lhs, const DownloadInfo& rhs)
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

		DownloadInfo info;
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

static std::string am_downloads_priority(const CommandBase& cmd, const App& app, const int32_t queueIndex)
{
	Steam::appMan->setAppDownloadQueueIndex(app.gameId, queueIndex);
	return Utils::format("Set download queue index for %s to %i\n", app.name.c_str(), queueIndex);
}

static std::string am_downloads_start_stop(const CommandBase& cmd)
{
	const bool newState = !Steam::appMan->isDownloadingEnabled();
	Steam::appMan->setDownloadingEnabled(newState);

	return Utils::format("Downloads %s\n", newState ? "enabled" : "disabled");
}

static std::string am_downloads_update(const CommandBase& cmd, const std::optional<App>& app)
{
	std::vector<App> needsUpdate;

	if (app.has_value())
	{
		needsUpdate.emplace_back(*app);
	}
	else
	{
		const auto apps = Apps::getApps(true);
		for (const auto& app : apps)
		{
			DownloadInfo info { };
			if (!Apps::getDownloadInfo(app.gameId, info) || !static_cast<bool>(info.stateFlags & EAppState::UpdateRequired))
			{
				continue;
			}

			needsUpdate.emplace_back(app);
		}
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

static std::string am_install(const CommandBase& cmd, const std::optional<App>& app, const std::optional<Library>& library)
{
	if (app.has_value())
	{
		if (!library.has_value())
		{
			throw MissingArgumentException("Missing library argument");
		}

		const auto installErr = Steam::appMan->installApp(app->gameId, library->index, false);
		if (installErr == EAppUpdateError::NoError)
		{
			return Utils::format("Installing %s into %s\n", app->name.c_str(), library->path.c_str());
		}

		return Utils::format("Failed installing %s, %s!\n", app->name.c_str(), EAppUpdateError_ToString(installErr));
	}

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

static std::string am_launch(const CommandBase& cmd, const InstalledApp& app, const std::optional<LaunchOption>& option)
{
	const auto opt = option.value_or(LaunchOption { -1, "Default" });
	Apps::launchApp(app, opt);
	return Utils::format("Queued applaunch for %s with %s\n", app.name.c_str(), opt.exe.c_str());
}

static std::string am_uninstall(const CommandBase& cmd, const App& app)
{
	const auto uninstallErr = Steam::appMan->uninstallApp(app.gameId);
	if (uninstallErr == EAppUpdateError::NoError)
	{
		return Utils::format("Uninstalling %s...\n", app.name.c_str());
	}

	return Utils::format("Failed uninstalling %s, %s!\n", app.name.c_str(), EAppUpdateError_ToString(uninstallErr));
}

static std::string am_launch_args(const CommandBase& cmd, const std::optional<App>& app, const std::optional<std::string>& args)
{
	std::vector<App> apps;
	std::string err;

	if (app.has_value())
	{
		apps.emplace_back(*app);
	}
	else
	{
		apps = Apps::getApps();
	}

	const bool singleApp = apps.size() == 1;
	std::ostringstream out;

	for (const auto& app : apps)
	{
		std::ostringstream keySS;
		keySS << "Software\\Valve\\Steam\\Apps\\" << app.gameId << "\\LaunchOptions";

		const auto storedArgs = Steam::config->getString(EConfigStore::UserLocal, keySS.str().c_str(), "");

		if (singleApp && args.has_value())
		{
			Steam::config->setString(EConfigStore::UserLocal, keySS.str().c_str(), args->c_str());
			Steam::config->flushToDisk(false);

			out << Utils::format("Set launch arguments for %s to %s\n", app.name.c_str(), args->c_str());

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

static std::string cloud_enable(const CommandBase& cmd, const std::optional<App>& app, const std::optional<bool>& enable)
{
	std::vector<App> apps;

	if (app.has_value())
	{
		if (enable.has_value())
		{
			const auto& app = apps[0];
			Steam::storage->setCloudEnabledForApp(app.gameId, *enable);

			return Utils::format("%s cloud for %s\n", Steam::storage->isCloudEnabledForApp(app.gameId) ? "Enabled" : "Disabled", app.name.c_str());
		}

		apps.emplace_back(*app);
	}
	else
	{
		apps = Apps::getApps(true);
	}

	std::ostringstream out;

	for (const auto& app : apps)
	{
		out << app.name << ": " << (Steam::storage->isCloudEnabledForApp(app.gameId) ? "yes" : "no") << "\n";
	}

	return out.str();
}

static std::string cloud_enable_account(const CommandBase& cmd, const bool enable)
{
	Steam::storage->setCloudEnabledForAccount(enable);
	return Utils::format("Cloud %s globally\n", Steam::storage->isCloudEnabledForAccount() ? "enabled" : "disabled");
}

static std::string cloud_sync(const CommandBase& cmd, const ERemoteStorageSyncDirection dir, const App& app)
{
	Apps::syncCloud(app, dir);
	return "";
}

static std::string compat_tool(const CommandBase& cmd, const std::optional<InstalledApp>& app, const std::optional<CompatTool>& tool)
{
	if (!Steam::compat->isCompatLayerEnabled())
	{
		return "Compatibility layer is disabled!\n";
	}

	if (app.has_value())
	{
		if (tool.has_value())
		{
			Steam::compat->specifyCompatTool(app->gameId, tool->name.c_str(), "", 250);
			return Utils::format("Set compat tool for %s to %s\n", app->name.c_str(), tool->displayName.c_str());
		}

		Steam::compat->specifyCompatTool(app->gameId, "", "", 250);
		return Utils::format("Cleared compat tool for %s\n", app->name.c_str());
	}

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

static std::string compat_tool_list(const CommandBase& cmd)
{
	std::ostringstream out;
	const auto tools = Compat::getTools();

	for (const auto& tool : tools)
	{
		out << tool.displayName << " (" << tool.name << ")\n";
	}

	return out.str();
}

static std::string friends_invite(const CommandBase& cmd, const std::optional<Friend>& frnd)
{
	GamePlayed gamePlayed { };
	if (!Steam::friends->getFriendGamePlayed(Steam::user->getSteamId(), &gamePlayed))
	{
		return "Failed to get game played on self!\n";
	}

	if (frnd.has_value())
	{
		if (Friends::invite(frnd->steamId, gamePlayed))
		{
			return Utils::format("Invited %s to %lu!\n", frnd->name.c_str(), gamePlayed.gameId);
		}

		return Utils::format("Failed to invite %s to %lu!\n", frnd->name.c_str(), gamePlayed.gameId);
	}

	return Friends::getInviteLink(gamePlayed);
}

static std::string friends_list(const CommandBase& cmd, const std::optional<bool> includeOffline)
{
	const auto friends = Friends::getFriends(includeOffline.value_or(false));
	std::ostringstream out;

	for (const auto& frnd : friends)
	{
		out << frnd.name << " " << EPersonaState_ToString(frnd.personaState) << " -> " << frnd.steamId.id64 << "\n";
	}

	return out.str();
}

static std::string friends_message(const CommandBase& cmd, std::optional<Friend>& frnd, const std::optional<std::string>& msg)
{
	if (frnd.has_value())
	{
		if (msg.has_value())
		{
			if (Steam::friends->sendMsgToFriend(frnd->steamId, EChatMessageFlags::Message, msg->c_str()))
			{
				return Utils::format("Sent message to %s\n", frnd->name.c_str());
			}

			return Utils::format("Failed to message to %s!", frnd->name.c_str());
		}
		
		const auto msgs = frnd->fetchMessages();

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

	std::ostringstream ss;
	std::vector<Friend::Message> msgs;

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

static std::string friends_persona(const CommandBase& cmd, const std::optional<EPersonaState>& newState)
{
	if (newState.has_value())
	{
		Steam::friends->setPersonaState(*newState);
		return Utils::format("Set persona state to %s\n", EPersonaState_ToString(*newState));
	}

	const auto steamId = Steam::user->getSteamId();
	const auto state = Steam::friends->getFriendPersonaState(steamId);

	return Utils::format
	(
		"%s persona state %s\n",
		Steam::friends->getPersonaName(),
		EPersonaState_ToString(state)
	);
}

static std::string store(const CommandBase& cmd, const EConfigStore store, const std::string& key, const std::optional<std::string>& value)
{
	const auto settings = Config::getSettings(store, key);

	if (value.has_value())
	{
		if (settings.size() > 1)
		{
			return Utils::format("%s has %lu children! Not setting\n", key.c_str(), settings.size());
		}

		if (!Steam::config->setString(store, key.c_str(), value->c_str()))
		{
			return Utils::format("Failed to set %s to %s!\n", key.c_str(), value->c_str());
		}

		return Utils::format("Set %s to %s\n", key.c_str(), value->c_str());
	}

	std::ostringstream out;

	for (const auto& setting : settings)
	{
		out << setting.key << ": " << setting.value << "\n";
	}

	return out.str();
}

namespace Commands
{
	std::vector<std::shared_ptr<const CommandBase>> commands;
}

void Commands::init()
{
	//General
	addCommand("help", "Get brief overview of all commands or verbose overview of a single command", help);
	addCommand("exit", "Exit the current IPC client", exit);
	addCommand("shutdown", "Logoff and stop the global steam instance", shutdown);
	addCommand("status", "Display status", status);

	//Apps
	addCommand("ai", "Print appInfo", apps_info, { "app" });
	addCommand("al", "List all apps the logged in account owns", apps_list);
	addCommand("an", "Get app name", apps_name, { "app" });

	//AppManager
	addCommand("amb", "List beta(s) or set beta", am_betas, { "app", "beta" });
	addCommand("ami", "List installed apps or install app", am_install, { "app", "library" });
	addCommand("amd", "Display downloads stats", am_downloads);
	addCommand("amdp", "Set downloading app's queue index", am_downloads_priority, { "app", "queue_index" });
	addCommand("amds", "Start/stop downloading", am_downloads_start_stop);
	addCommand("amdu", "Update app(s)", am_downloads_update, { "app" });
	addCommand("aml", "Launch app", am_launch, { "app", "launch_option" });
	addCommand("amla", "Get or set app launch options", am_launch_args, { "app", "arguments" });
	addCommand("amu", "Uninstall app", am_uninstall, { "app" });

	//Cloud
	addCommand("ce", "Get or set cloud enabled for apps", cloud_enable, { "app", "enable" });
	addCommand("cea", "Get or set cloud enabled for the currently logged in account", cloud_enable_account, { "enable" });
	addCommand("cs", "Synchronize cloud for app", cloud_sync, { "up/down", "app" });

	//Compat
	addCommand("ct", "List, clear or set game(s)' compatibility tools", compat_tool, { "app", "tool" });
	addCommand("ctl", "List installed compatibility tools", compat_tool_list);

	//Friends
	addCommand("fi", "Print invite link or invite friend", friends_invite, { "friend" });
	addCommand("fl", "List friends", friends_list, { "show_offline" });
	addCommand("fm", "List all messages, a friend's chat room or send message to friend", friends_message, { "friend", "message" });
	addCommand("fp", "Get or set own persona state", friends_persona, { "state" });

	//ConfigStore
	addCommand("s", "Recursively list config store keys or set value", store, { "store", "key", "value" });
}

std::shared_ptr<const CommandBase> Commands::getCmd(const std::string& input, std::vector<std::string>& args, std::vector<std::string>* grep, const bool stripQuotes, const bool keepTrailingSpace)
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
		if (statements[0] == cmd->getName())
		{
			statements.erase(statements.begin());

			args = std::move(statements);
			if (grep)
			{
				*grep = std::move(_grep);
			}

			return cmd;
		}
	}

	return nullptr;
}
