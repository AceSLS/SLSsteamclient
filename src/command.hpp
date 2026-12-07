#pragma once

#include "helpers/apps.hpp"
#include "utils.hpp"

#include <string>
#include <vector>


enum class EArgument
{
	Number,
	String,

	//Apps
	InstalledApp,
	App,

	//Cloud
	CloudDirection,

	//Friends
	PersonaState
};

const char* EArgument_ToString(const EArgument type);

struct Argument_t
{
	const EArgument type;
	const bool optional;

	Argument_t(const EArgument type, const bool optional = false);

	bool parseApp(const std::string& arg, App_t& out, std::string& err) const;
	bool parseCloudDirection(const std::string& arg, ERemoteStorageSyncDirection& out, std::string& err) const;
	bool parsePersonaState(const std::string& arg, EPersonaState& out, std::string& err) const;

	template<typename T> constexpr bool parseNumber(const std::string& arg, T& out, std::string& err) const
	{
		if (!Utils::tryConvertToNumber(arg, out))
		{
			err = Utils::format("%s is not a number!\n", arg.c_str());
			return false;
		}

		return true;
	}

	std::string toString() const;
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

	std::vector<std::string> autocomplete(const std::string& input, const size_t index) const;
	std::string getHelp() const;
	std::string run(const std::vector<std::string>& args) const;
};

namespace Commands
{
	extern std::vector<CCommand> commands;

	constexpr const char* SEPERATOR = "\\s";

	void init();

	void addCommand(const std::string& cmd, const std::string& desc, const std::vector<Argument_t>& args, const CCommand::RunFn_t run);
	const CCommand* getCmd(const std::string& input, std::vector<std::string>& argsOut);
}
