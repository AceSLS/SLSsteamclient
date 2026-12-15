#pragma once

#include "types.hpp"

#include "../vft.hpp"

#include <cstdint>
#include <map>


enum class EChatMessage : uint8_t
{
	Message = 1
};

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

extern const std::map<EPersonaState, const char*> EPersonaStateStrings;
const char* EPersonaState_ToString(const EPersonaState state);

SDK_Struct FriendChatMsg_t
{
	CSteamId chat;			//0x0
	CSteamId sender;		//0x8
	EChatMessage type;		//0x10
	uint8_t field0x11;		//0x11
	uint32_t index;			//0x12
	bool limitedAccount;	//0x13
	uint8_t __pad0x14[0x6];	//0x14
};	//0x20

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
	VFUNC(bool, getFriendGamePlayed(const CSteamId steamId, GamePlayed_t* gamePlayed), (this, steamId, gamePlayed), VFT::IClientFriendsMap_GetFriendGamePlayed)
	VFUNC(const char*, getFriendPersonaName(const CSteamId steamId), (this, steamId), VFT::IClientFriendsMap_GetFriendPersonaName)
	VFUNC(EPersonaState, getFriendPersonaState(const CSteamId steamId), (this, steamId), VFT::IClientFriendsMap_GetFriendPersonaState)
	VFUNC(int32_t, getFriendsArray(CSteamId* steamIds, uint8_t* a3, const steamsize_t steamIdsSize, const EFriendFlags flags), (this, steamIds, a3, steamIdsSize, flags), VFT::IClientFriendsMap_GetFriendArray)
	VFUNC(const char*, getPersonaName(), (this), VFT::IClientFriendsMap_GetPersonaName)
	VFUNC(EPersonaState, getPersonaState(), (this), VFT::IClientFriendsMap_GetPersonaState)
	VFUNC(bool, inviteUserToGame(const AppId_t appId, const CSteamId user, const char* link), (this, appId, user, link), VFT::IClientFriendsMap_InviteUserToGame)
	VFUNC(bool, sendMsgToFriend(const CSteamId steamId, const EChatMessage type, const char* msg), (this, steamId, type, msg), VFT::IClientFriendsMap_SendMsgToFriend)
	VFUNC(void, setPersonaState(const EPersonaState state), (this, state), VFT::IClientFriendsMap_SetPersonaState)
};
