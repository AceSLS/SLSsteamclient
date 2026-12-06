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

	bool run(const std::vector<std::string>& args) override;
};

class CCommand_AppManager_LaunchId : CCommand
{
public:
	CCommand_AppManager_LaunchId() : CCommand("amli") { }

	bool run(const std::vector<std::string>& args) override;
};

class CCommand_Cloud_Sync : CCommand
{
public:

	CCommand_Cloud_Sync() : CCommand("cs") { }

	bool run(const std::vector<std::string>& args) override;
};

namespace Commands
{
	extern CCommand_AppManager_Installed_List appManager_Installed_List;
	extern CCommand_AppManager_LaunchId appManager_LaunchId;

	extern CCommand_Cloud_Sync cloud_Sync;

	extern std::vector<CCommand*> commands;

	constexpr const char* SEPERATOR = "\\s";

	CCommand* getCmd(const std::string& input, std::vector<std::string>& argsOut);
}
