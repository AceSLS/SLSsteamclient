#pragma once

#include <string>
#include <vector>


class CCommand
{
public:
	const std::string command;
	const std::string args;
	const std::string description;

	CCommand(const std::string& cmd, const std::string& args, const std::string& description);

	constexpr virtual std::vector<std::string> autocomplete(const std::string& input, const size_t index) { return { }; }
	virtual std::string getHelp();
	virtual std::string run(const std::vector<std::string>& args) = 0;
};

class CCommand_Help : CCommand
{
public:
	CCommand_Help() : CCommand("help", "", "Display this help text") { }

	std::string run(const std::vector<std::string>& args) override;
};

class CCommand_Apps_List : CCommand
{
public:
	CCommand_Apps_List() : CCommand("al", "", "List all apps this account owns") { }

	std::string run(const std::vector<std::string>& args) override;
};

class CCommand_Apps_Name : CCommand
{
public:
	CCommand_Apps_Name() : CCommand("an", "appId", "Get name for app") { }

	std::string run(const std::vector<std::string>& args) override;
};

class CCommand_AppManager_Installed_List : CCommand
{
public:
	CCommand_AppManager_Installed_List() : CCommand("amil", "", "List all installed apps") { }

	std::string run(const std::vector<std::string>& args) override;
};

class CCommand_AppManager_Launch : CCommand
{
public:
	CCommand_AppManager_Launch() : CCommand("aml", "app [launchOption]", "Launch game") { }

	std::vector<std::string> autocomplete(const std::string& input, const size_t index) override;
	std::string run(const std::vector<std::string>& args) override;
};

class CCommand_AppManager_LaunchArguments : CCommand
{
public:

	CCommand_AppManager_LaunchArguments() : CCommand("amla", "app [arguments]", "Get or set an app's launch arguments") { }

	std::vector<std::string> autocomplete(const std::string& input, const size_t index) override;
	std::string run(const std::vector<std::string>& args) override;
};

class CCommand_Cloud_Sync : CCommand
{
public:

	CCommand_Cloud_Sync() : CCommand("cs", "down/up app", "Synchronize cloud") { }

	std::vector<std::string> autocomplete(const std::string& input, const size_t index) override;
	std::string run(const std::vector<std::string>& args) override;
};

class CCommand_Friends_Persona : CCommand
{
public:

	CCommand_Friends_Persona() : CCommand("fp", "state", "Get or set own persona state") { }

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
