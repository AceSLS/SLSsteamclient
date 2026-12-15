#pragma once

#include "../sdk/sdk.hpp"

#include <string>
#include <vector>


struct Friend_t
{
	std::string name;
	CSteamId steamId;
	EPersonaState personaState;

	Friend_t() { };
	Friend_t(const CSteamId id);
};

namespace Friends
{
	std::vector<Friend_t> getFriends(const bool includeOffline = false);
	std::string getInviteLink(const GamePlayed_t& played);
	bool invite(const CSteamId steamId, const GamePlayed_t& played);
};
