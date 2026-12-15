#include "friends.hpp"

#include "../curl.hpp"
#include "../input.hpp"
#include "../utils.hpp"

#include <algorithm>
#include <map>
#include <sstream>

#include <nlohmann/json.hpp>

Friend_t::Friend_t(const CSteamId steamId) : steamId(steamId)
{
	name = Steam::friends->getFriendPersonaName(steamId);
	personaState = Steam::friends->getFriendPersonaState(steamId);
}

std::vector<Friend_t::Message_t> Friend_t::fetchMessages()
{
	auto url = std::ostringstream();
	url << "https://api.steampowered.com/IFriendMessagesService/GetRecentMessages/v1/"
		<< "?access_token=" << Steam::webAcessToken
		<< "&steamid1=" << Steam::user->getSteamId().id64
		<< "&steamid2=" << steamId.id64;

	std::string jsonStr;
	const auto res = Curl::downloadString(url.str(), jsonStr);

	auto list = std::vector<Message_t>();

	if (res != CURLE_OK)
	{
		Input::print("Failed to get recent messages with %s!\n", name.c_str());
		return list;
	}

	try
	{
		const auto js = nlohmann::json::parse(jsonStr);
		const auto resp = js.at("response");
		if (!resp.contains("messages"))
		{
			Input::print("No messages in server response\n");
			return list;
		}

		const auto msgs = resp.at("messages");

		for (const auto& jsMsg : msgs)
		{
			list.emplace_back
			(
				jsMsg.at("message").get<std::string>(),
				CSteamId(jsMsg.at("accountid").get<uint64_t>()),
				jsMsg.at("timestamp").get<timestamp_t>()
			);
		}

		//TODO: Handle more_available: true
	}
	catch (...)
	{
		Input::print("Failed friend messages parsing response json!\n");
		return { };
	}

	std::sort(list.begin(), list.end(), [](const auto& lhs, const auto& rhs)
	{
		return lhs.timestamp < rhs.timestamp;
	});

	return list;
}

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
		auto frnd = Friend_t(steamIds[i]);

		if (!includeOffline && frnd.personaState == EPersonaState::Offline)
		{
			continue;
		}

		friends.emplace_back(std::move(frnd));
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

std::string Friends::getInviteLink(const GamePlayed_t& played)
{
	auto out = std::ostringstream();
	out << "steam://";

	if (played.addr.ip)
	{
		out << "connect/" << Utils::ipAddrToString(played.addr.ip, played.addr.port);
	}
	else if (played.lobby.id64)
	{
		CSteamId owner { };
		Steam::runAsAppId(played.gameId, [](const auto& played, auto& owner)
		{
			owner = Steam::matchmaking->getLobbyOwner(played.lobby);
		}, played, owner);

		out << "joinlobby/" << played.lobby.id64 << "/" << owner.id64;
	}
	else
	{
		return "Neither ip nor lobby are available! Can't create invite link";
	}

	return out.str();
}

bool Friends::invite(const CSteamId steamId, const GamePlayed_t& played)
{
	if (played.addr.ip)
	{
		auto link = std::ostringstream();
		link << "+connect " << Utils::ipAddrToString(played.addr.ip, played.addr.port);

		return Steam::friends->inviteUserToGame(played.gameId, steamId, link.str().c_str());
	}
	else if (played.lobby.id64)
	{
		//We have to do this little dance, since the steamclient.so will refuse sending invites
		//from inside appId 0 pipes. Only way around it is to use the IClientSharedConnectionMap
		//to send the CProtoBufMsg<CMsgClientMMSInviteToLobby> ourself
		bool success = false;

		Steam::runAsAppId(played.gameId, [&steamId, &played, &success]()
		{
			success = Steam::matchmaking->inviteUserToLobby(played.lobby, steamId);
		});

		return success;
	}

	return false;
}
