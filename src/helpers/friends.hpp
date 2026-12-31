#pragma once

#include "../sdk/sdk.hpp"

#include <shared_mutex>
#include <string>
#include <unordered_map>
#include <vector>


struct Friend
{
	std::string name;
	CSteamId steamId;
	EPersonaState personaState;

	struct Message
	{
		CSteamId chat;
		CSteamId sender;
		timestamp_t timestamp;
		std::string content;
	};

	Friend() { };
	Friend(const CSteamId id);

	std::vector<Message> fetchMessages();
};

namespace Friends
{
	extern std::unordered_map<uint64_t, std::vector<Friend::Message>> messageHistory;
	extern std::shared_mutex messageHistoryMutex;

	std::vector<Friend> getFriends(const bool includeOffline = false);
	std::string getInviteLink(const GamePlayed& played);
	bool invite(const CSteamId steamId, const GamePlayed& played);

	void onCallback(const CCallback& cb);
};
