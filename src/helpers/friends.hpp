#pragma once

#include "../sdk/sdk.hpp"

#include <shared_mutex>
#include <string>
#include <unordered_map>
#include <vector>


struct Friend_t
{
	std::string name;
	CSteamId steamId;
	EPersonaState personaState;

	struct Message_t
	{
		CSteamId chat;
		CSteamId sender;
		timestamp_t timestamp;
		std::string content;
	};

	Friend_t() { };
	Friend_t(const CSteamId id);

	std::vector<Message_t> fetchMessages();
};

namespace Friends
{
	extern std::unordered_map<uint64_t, std::vector<Friend_t::Message_t>> messageHistory;
	extern std::shared_mutex messageHistoryMutex;

	std::vector<Friend_t> getFriends(const bool includeOffline = false);
	std::string getInviteLink(const GamePlayed_t& played);
	bool invite(const CSteamId steamId, const GamePlayed_t& played);

	void onCallback(const CCallback& cb);
};
