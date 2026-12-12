#pragma once

#include "types.hpp"

#include "../vft.hpp"

#include <cstdint>
#include <unordered_map>


enum class EFriendFlags : uint32_t
{
	Friend = 1 << 2,
	Pending = 1 << 7,
	Blocked = 1 << 9
};

enum class EPersonaState : uint32_t
{
	Offline,
	Online,
	Busy,
	Away,
	Snooze,
	LookingToPlay,
	LookingToTrade,
	Invisible
};

extern const std::unordered_map<EPersonaState, const char*> EPersonaStateStrings;
const char* EPersonaState_ToString(const EPersonaState state);

SDK_Struct ServerNetAddress_t
{
	uint32_t ip;
	uint16_t port;
	uint16_t queryPort;
};

SDK_Struct GamePlayed_t
{
	GameId_t gameId;
	ServerNetAddress_t addr;
	CSteamId lobby;
};

SDK_Struct PersonaStateChange_t
{
	CSteamId steamId;
	uint32_t flags;
};

SDK_Class IClientFriendsMap
{
public:
	NAMED_VFUNC(bool, getFriendGamePlayed(const CSteamId steamId, GamePlayed_t* gamePlayed), (this, steamId, gamePlayed), VFT::IClientFriendsMap_GetFriendGamePlayed)
	NAMED_VFUNC(const char*, getFriendPersonaName(const CSteamId steamId), (this, steamId), VFT::IClientFriendsMap_GetFriendPersonaName)
	NAMED_VFUNC(EPersonaState, getFriendPersonaState(const CSteamId steamId), (this, steamId), VFT::IClientFriendsMap_GetFriendPersonaState)
	NAMED_VFUNC(int32_t, getFriendsArray(CSteamId* steamIds, uint8_t* a3, const steamsize_t steamIdsSize, const EFriendFlags flags), (this, steamIds, a3, steamIdsSize, flags), VFT::IClientFriendsMap_GetFriendArray)
	NAMED_VFUNC(const char*, getPersonaName(), (this), VFT::IClientFriendsMap_GetPersonaName)
	NAMED_VFUNC(EPersonaState, getPersonaState(), (this), VFT::IClientFriendsMap_GetPersonaState)
	NAMED_VFUNC(bool, inviteUserToGame(const AppId_t appId, const CSteamId user, const char* link), (this, appId, user, link), VFT::IClientFriendsMap_InviteUserToGame)
	NAMED_VFUNC(void, setPersonaState(const EPersonaState state), (this, state), VFT::IClientFriendsMap_SetPersonaState)
};
