#include "IClientUserMap.hpp"


const std::unordered_map<ELogonResult, const char*> ELogonResultStrings
{
	std::make_pair(ELogonResult::Success, "Success"),
	std::make_pair(ELogonResult::UserInOfflineMode, "UserInOfflineMode"),
	std::make_pair(ELogonResult::InvalidCredentials, "InvalidCredentials"),
	std::make_pair(ELogonResult::AlreadyLoggedIn, "AlreadyLoggedIn")
};

const char* ELogonResult_ToString(const ELogonResult logonResult)
{
	if (ELogonResultStrings.contains(logonResult))
	{
		return ELogonResultStrings.at(logonResult);
	}

	return "Unknown";
}
