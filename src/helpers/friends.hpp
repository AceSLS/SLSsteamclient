#pragma once

#include "../sdk/sdk.hpp"

#include <string>
#include <vector>


struct Friend_t
{
	std::string name;
	CSteamId steamId;
	EPersonaState personaState;
};

namespace Friends
{
	std::vector<Friend_t> getFriends(const bool includeOffline = false);
};
