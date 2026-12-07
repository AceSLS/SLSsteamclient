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
	const std::string command;
	const std::string description;
	const std::vector<Argument_t> args;

	CCommand(const std::string& cmd, const std::vector<Argument_t>& args, const std::string& description);

	virtual std::vector<std::string> autocomplete(const std::string& input, const size_t index);
	virtual std::string getHelp();
	virtual std::string run(const std::vector<std::string>& args) = 0;
};

class CCommand_Help : CCommand
{
public:
	CCommand_Help() : CCommand("help", {}, "Display this help text") { }

	std::string run(const std::vector<std::string>& args) override;
};

class CCommand_Apps_List : CCommand
{
public:
	CCommand_Apps_List() : CCommand("al", {}, "List all apps this account owns") { }

	std::string run(const std::vector<std::string>& args) override;
};

class CCommand_Apps_Name : CCommand
{
public:
	CCommand_Apps_Name()
	: CCommand
	(
		"an",
		{ Argument_t(EArgument::App) },
		"Get name for app"
	) { }

	std::string run(const std::vector<std::string>& args) override;
};

class CCommand_AppManager_Installed_List : CCommand
{
public:
	CCommand_AppManager_Installed_List() : CCommand("amil", { }, "List all installed apps") { }

	std::string run(const std::vector<std::string>& args) override;
};

class CCommand_AppManager_Launch : CCommand
{
public:
	CCommand_AppManager_Launch()
	: CCommand
	(
		"aml",
		{ EArgument::InstalledApp, EArgument::Number },
		"Launch game"
	) { }

	std::string run(const std::vector<std::string>& args) override;
};

class CCommand_AppManager_LaunchArguments : CCommand
{
public:

	CCommand_AppManager_LaunchArguments()
	: CCommand
	(
		"amla",
		{ Argument_t(EArgument::App, true), Argument_t(EArgument::String, true) },
		"Get or set an app's launch arguments"
	) { }

	std::string run(const std::vector<std::string>& args) override;
};

class CCommand_Cloud_Sync : CCommand
{
public:

	CCommand_Cloud_Sync()
	: CCommand
	(
		"cs",
		{ Argument_t(EArgument::CloudDirection), Argument_t(EArgument::App) },
		"Synchronize cloud"
	) { }

	std::string run(const std::vector<std::string>& args) override;
};

class CCommand_Friends_Persona : CCommand
{
public:

	CCommand_Friends_Persona()
	: CCommand
	(
		"fp",
		{ Argument_t(EArgument::Number, true) },
		"Get or set own persona state"
	) { }

	std::string run(const std::vector<std::string>& args) override;
};

namespace Commands
{
	extern CCommand_Help help;

	extern CCommand_Apps_List apps_List;
	extern CCommand_Apps_Name apps_Name;

	extern CCommand_AppManager_Installed_List appManager_Installed_List;
	extern CCommand_AppManager_Launch appManager_Launch;
	extern CCommand_AppManager_LaunchArguments appManager_LaunchArguments;

	extern CCommand_Cloud_Sync cloud_Sync;

	extern CCommand_Friends_Persona friends_SetPersona;

	extern std::vector<CCommand*> commands;

	constexpr const char* SEPERATOR = "\\s";

	CCommand* getCmd(const std::string& input, std::vector<std::string>& argsOut);
}
