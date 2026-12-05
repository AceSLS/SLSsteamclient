#pragma once

#include <string>
#include <vector>


class CCommand
{
public:
	const std::string command;

	CCommand(const std::string& cmd);

	virtual bool run(const std::vector<std::string>& args) = 0;
};

class CCommand_AppManager_Installed_List : CCommand
{
public:
	CCommand_AppManager_Installed_List() : CCommand("amil") { }

	virtual bool run(const std::vector<std::string>& args);
};

class CCommand_AppManager_LaunchId : CCommand
{
public:
	CCommand_AppManager_LaunchId() : CCommand("amli") { }

	virtual bool run(const std::vector<std::string>& args);
};

namespace Commands
{
	extern CCommand_AppManager_Installed_List appManager_Installed_List;
	extern CCommand_AppManager_LaunchId appManager_LaunchId;

	extern std::vector<CCommand*> commands;

	constexpr const char* SEPERATOR = "\\s";

	CCommand* getCmd(const std::string& input, std::vector<std::string>& argsOut);
}
