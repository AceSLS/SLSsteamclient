#include "IClientUserMap.hpp"


const std::unordered_map<ELogonState, const char*> ELogonStateStrings
{
	std::make_pair(ELogonState::LoggedOff, "Logged Off"),
	std::make_pair(ELogonState::Connecting, "Connecting"),
	std::make_pair(ELogonState::Connected, "Connected"),
	std::make_pair(ELogonState::LoggingOn, "Logging On"),
	std::make_pair(ELogonState::LoggedOn, "Logged On"),
	std::make_pair(ELogonState::LoggingOff, "Logging Off"),
};

const char* ELogonState_ToString(const ELogonState state)
{
	if (ELogonStateStrings.contains(state))
	{
		return ELogonStateStrings.at(state);
	}

	return "Unknown";
}
