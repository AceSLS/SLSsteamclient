#include "IClientFriendsMap.hpp"


const std::unordered_map<EPersonaState, const char*> EPersonaStateStrings
{
	std::make_pair(EPersonaState::Offline, "Offline"),
	std::make_pair(EPersonaState::Online, "Online"),
	std::make_pair(EPersonaState::Busy, "Busy"),
	std::make_pair(EPersonaState::Away, "Away"),
	std::make_pair(EPersonaState::Snooze, "Snooze"),
	std::make_pair(EPersonaState::LookingToPlay, "LookingToPlay"),
	std::make_pair(EPersonaState::LookingToTrade, "LookingToTrade"),
	std::make_pair(EPersonaState::Invisible, "Invisible"),
};

const char* EPersonaState_ToString(const EPersonaState state)
{
	if (EPersonaStateStrings.contains(state))
	{
		return EPersonaStateStrings.at(state);
	}

	return "Unknown";
}
