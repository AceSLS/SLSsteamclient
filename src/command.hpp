#pragma once

#include <string>
#include <vector>


class CCommand
{
public:
	const std::string command;

	CCommand(const std::string& cmd);

	constexpr virtual std::vector<std::string> autocomplete(const std::string& input, const size_t index) { return { }; }
	virtual std::string run(const std::vector<std::string>& args) = 0;
};

class CCommand_Apps_List : CCommand
{
public:
	CCommand_Apps_List() : CCommand("al") { }

	std::string run(const std::vector<std::string>& args) override;
};

class CCommand_Apps_Name : CCommand
{
public:
	CCommand_Apps_Name() : CCommand("an") { }

	std::string run(const std::vector<std::string>& args) override;
};

class CCommand_AppManager_Installed_List : CCommand
{
public:
	CCommand_AppManager_Installed_List() : CCommand("amil") { }

	std::string run(const std::vector<std::string>& args) override;
};

class CCommand_AppManager_LaunchName : CCommand
{
public:
	CCommand_AppManager_LaunchName() : CCommand("aml") { }

	std::vector<std::string> autocomplete(const std::string& input, const size_t index) override;
	std::string run(const std::vector<std::string>& args) override;
};

class CCommand_AppManager_LaunchId : CCommand
{
public:
	CCommand_AppManager_LaunchId() : CCommand("amli") { }

	std::string run(const std::vector<std::string>& args) override;
};

class CCommand_Cloud_Sync : CCommand
{
public:

	CCommand_Cloud_Sync() : CCommand("cs") { }

	std::vector<std::string> autocomplete(const std::string& input, const size_t index) override;
	std::string run(const std::vector<std::string>& args) override;
};

namespace Commands
{
	extern CCommand_Apps_List apps_List;
	extern CCommand_Apps_Name apps_Name;

	extern CCommand_AppManager_Installed_List appManager_Installed_List;
	extern CCommand_AppManager_LaunchId appManager_LaunchId;
	extern CCommand_AppManager_LaunchName appManager_LaunchName;

	extern CCommand_Cloud_Sync cloud_Sync;

	extern std::vector<CCommand*> commands;

	constexpr const char* SEPERATOR = "\\s";

	CCommand* getCmd(const std::string& input, std::vector<std::string>& argsOut);
}
