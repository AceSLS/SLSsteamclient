#pragma once

#include "helpers/apps.hpp"
#include "helpers/compat.hpp"
#include "helpers/friends.hpp"

#include "utils.hpp"

#include <string>
#include <unordered_map>
#include <vector>


enum class ECommandArgument
{
	Boolean,
	Number,
	String,

	Command,

	//Apps
	App,
	InstalledApp,
	CompatTool,
	LaunchOption,
	Library,

	ConfigStore,

	//Cloud
	CloudDirection,

	//Friends
	Friend,
	PersonaState
};

extern const std::unordered_map<ECommandArgument, const char*> ECommandArgumentStrings;
const char* ECommandArgument_ToString(const ECommandArgument type);

struct Argument_t
{
	const ECommandArgument type;
	const std::string description;
	const bool optional;

	Argument_t(const ECommandArgument type, const std::string& description, const bool optional = false);

	//Apps
	bool parseApp(const std::string& arg, App_t& out, std::string& err) const;
	bool parseCompat(const std::string& arg, CompatTool_t& out, std::string& err) const;
	bool parseLaunchOption(const std::string& arg, const App_t& app, LaunchOption_t& out, std::string& err) const;
	bool parseLibrary(const std::string& arg, Library_t& out, std::string& err) const;

	//Cloud
	bool parseCloudDirection(const std::string& arg, ERemoteStorageSyncDirection& out, std::string& err) const;

	//ConfigStore
	bool parseConfigStore(const std::string& arg, EConfigStore& out, std::string& err) const;

	//Friends
	bool parseFriend(const std::string& arg, Friend_t& out, std::string& err) const;
	bool parsePersonaState(const std::string& arg, EPersonaState& out, std::string& err) const;

	bool parseBoolean(const std::string& arg, bool& out, std::string& err) const;
	template<typename T> constexpr bool parseNumber(const std::string& arg, T& out, std::string& err) const
	{
		if (!Utils::tryConvertToNumber(arg, out))
		{
			err = Utils::format("%s is not a number!\n", arg.c_str());
			return false;
		}

		return true;
	}

	std::string toString(const bool verbose = false) const;
};

class CCommand
{
public:
	typedef std::string (*RunFn_t)(const CCommand& cmd, const std::vector<std::string>& args);

	const std::string command;
	const std::string description;
	const std::vector<Argument_t> args;
	const RunFn_t runFn;

	CCommand(const std::string& cmd, const std::string& description, const std::vector<Argument_t>& args, const RunFn_t runFn);

	std::vector<std::string> autocomplete(const std::vector<std::string>& args, const std::string& input) const;
	std::string getHelp(const bool verbose = false) const;
	std::string run(const std::vector<std::string>& args) const;
};

namespace Commands
{
	extern std::vector<CCommand> commands;

	constexpr const char* SEPERATOR = "\\s";

	void init();

	void addCommand(const std::string& cmd, const std::string& desc, const std::vector<Argument_t>& args, const CCommand::RunFn_t run);
	const CCommand* getCmd(const std::string& input, std::vector<std::string>& args, std::vector<std::string>* grep = nullptr, const bool stripQuotes = true, const bool keepTrailingSpace = false);
}
