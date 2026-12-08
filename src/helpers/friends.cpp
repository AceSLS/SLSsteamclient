#include "friends.hpp"

#include "../input.hpp"
#include "../utils.hpp"

#include <algorithm>
#include <map>


std::vector<Friend_t> Friends::getFriends(const bool includeOffline)
{
	CSteamId steamIds[MAX_FRIENDS_NUM];
	const auto num = Steam::friends->getFriendsArray(steamIds, nullptr, MAX_FRIENDS_NUM, EFriendFlags::Friend);

	auto friends = std::vector<Friend_t>();

	if (num == -1)
	{
		return friends;
	}

	for (auto i = 0; i < num; i++)
	{
		const auto& steamId = steamIds[i];
		const auto state = Steam::friends->getFriendPersonaState(steamId);

		if (!includeOffline && state == EPersonaState::Offline)
		{
			continue;
		}

		const auto name = Steam::friends->getFriendPersonaName(steamId);
		friends.emplace_back(name, steamId, state);
	}

	const static auto PRIORITY = std::map<EPersonaState, unsigned int>
	{
			std::make_pair(EPersonaState::Offline, 0),
			std::make_pair(EPersonaState::Online, 8),
			std::make_pair(EPersonaState::Busy, 5),
			std::make_pair(EPersonaState::Away, 6),
			std::make_pair(EPersonaState::Snooze, 4),
			std::make_pair(EPersonaState::LookingToPlay, 10),
			std::make_pair(EPersonaState::LookingToTrade, 9),
			std::make_pair(EPersonaState::Invisible, 8)
	};

	std::sort(friends.begin(), friends.end(), [](const Friend_t& lhs, const Friend_t& rhs)
	{
		const auto lhsPrio = PRIORITY.at(lhs.personaState);
		const auto rhsPrio = PRIORITY.at(rhs.personaState);

		if (lhsPrio != rhsPrio)
		{
			return lhsPrio > rhsPrio;
		}

		const auto lname = Utils::tolower(lhs.name);
		const auto rname = Utils::tolower(rhs.name);

		return lname < rname;
	});

	return friends;
}
