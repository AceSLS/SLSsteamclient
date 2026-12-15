#pragma once

#include "../sdk/sdk.hpp"

#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>
#include <unordered_set>


struct Friend_t
{
	std::string name;
	CSteamId steamId;
	EPersonaState personaState;

	struct Message_t
	{
		std::string content;
		CSteamId sender;
		timestamp_t timestamp;
	};

	Friend_t() { };
	Friend_t(const CSteamId id);

	std::vector<Message_t> fetchMessages();
};

namespace Friends
{
	extern std::unordered_map<uint64_t, std::vector<Friend_t::Message_t>> messageHistory;
	extern std::mutex messageHistoryMutex;

	std::vector<Friend_t> getFriends(const bool includeOffline = false);
	std::string getInviteLink(const GamePlayed_t& played);
	bool invite(const CSteamId steamId, const GamePlayed_t& played);

	void onCallback(const CCallback& cb);
};
