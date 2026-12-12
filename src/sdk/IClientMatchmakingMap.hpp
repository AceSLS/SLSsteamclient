#pragma once

#include "types.hpp"

#include "../vft.hpp"


SDK_Class IClientMatchmakingMap
{
public:

	NAMED_VFUNC(CSteamId, getLobbyOwner(const CSteamId lobbyId), (this, lobbyId), VFT::IClientMatchmakingMap_GetLobbyOwner)
	NAMED_VFUNC(bool, inviteUserToLobby(const CSteamId lobbyId, const CSteamId steamId), (this, lobbyId, steamId), VFT::IClientMatchmakingMap_InviteUserToLobby)

};
