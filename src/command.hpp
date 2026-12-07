#pragma once

#include <string>
#include <vector>


enum class EArgument
{
	Number,
	String,

	InstalledApp,
	App,

	CloudDirection
};

const char* EArgument_ToString(const EArgument type);

struct Argument_t
{
	const EArgument type;
	const bool optional;

	Argument_t(const EArgument type, const bool optional = false);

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
