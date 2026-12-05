#include "IClientFriendsMap.hpp"


const char* EPersonaState_ToString(const EPersonaState state)
{
	switch (state)
	{
		case EPersonaState::Offline:
			return "Offline";
		case EPersonaState::Online:
			return "Online";
		case EPersonaState::Busy:
			return "Busy";
		case EPersonaState::Away:
			return "Away";
		case EPersonaState::Snooze:
			return "Snooze";
		case EPersonaState::LookingToPlay:
			return "LookingToPlay";
		case EPersonaState::LookingToTrade:
			return "LookingToTrade";
		case EPersonaState::Invisible:
			return "Invisible";
	}

	return "Unknown";
}
