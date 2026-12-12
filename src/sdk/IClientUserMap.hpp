#pragma once

#include "types.hpp"
#include "../vft.hpp"

#include <cstdint>
#include <unordered_map>


enum class ELogonState
{
	LoggedOff = 0,
	Connecting = 1,
	Connected = 2,
	LoggingOn = 3,
	LoggedOn = 4,
	LoggingOff = 5,
};

extern const std::unordered_map<ELogonState, const char*> ELogonStateStrings;
const char* ELogonState_ToString(const ELogonState state);

SDK_Struct AppOwnershipTicketReceived_t
{
	const EResult result;
	const AppId_t appId;
};

SDK_Struct GameProcessListChanged_t
{
	const GameId_t gameId;
};

SDK_Class IClientUserMap
{
public:
	virtual HSteamUser getUserHandle() = 0;

	NAMED_VFUNC(bool, getAccountName(char* name, const steamsize_t nameSize), (this, name, nameSize), VFT::IClientUserMap_GetAccountName)
	NAMED_VFUNC(ELogonState, getLogonState(), (this), VFT::IClientUserMap_GetLogonState)
	NAMED_VFUNC(uint32_t, getNumRunningGames(), (this), VFT::IClientUserMap_NumGamesRunning)
	NAMED_VFUNC(CGameId, getRunningGameId(const uint32_t index), (this, index), VFT::IClientUserMap_GetRunningGameID)
	NAMED_VFUNC(void, getSteamGuardDetails(), (this), VFT::IClientUserMap_GetSteamGuardDetails)
	NAMED_VFUNC(CSteamId, getSteamId(), (this), VFT::IClientUserMap_GetSteamID)
	NAMED_VFUNC(steamsize_t, getSubscribedApps(AppId_t* appIds, const steamsize_t appIdsSize, const bool a3), (this, appIds, appIdsSize, a3), VFT::IClientUserMap_GetSubscribedApps)
	NAMED_VFUNC(bool, hasCachedCredentails(const char* username), (this, username), VFT::IClientUserMap_BHasCachedCredentials)
	NAMED_VFUNC(bool, isSubscribed(const AppId_t appId), (this, appId), VFT::IClientUserMap_BIsSubscribedApp)
	NAMED_VFUNC(void, logOff(), (this), VFT::IClientUserMap_LogOff)
	NAMED_VFUNC(EResult, logOn(const CSteamId steamId), (this, steamId), VFT::IClientUserMap_LogOn)
	NAMED_VFUNC(bool, loggedOn(), (this), VFT::IClientUserMap_BLoggedOn)
	NAMED_VFUNC(bool, setAccountNameForCachedCredentialLogin(const char* username, const bool a2), (this, username, a2), VFT::IClientUserMap_SetAccountNameForCachedCredentialLogin)
	NAMED_VFUNC(bool, setLanguage(const char* language), (this, language), VFT::IClientUserMap_SetLanguage)
	NAMED_VFUNC(void, setLoginInformation(const char* username, const char* password, const bool remember), (this, username, password, remember), VFT::IClientUserMap_SetLoginInformation)
	NAMED_VFUNC(void, setSelfAsChatDestination(const bool a1), (this, a1), VFT::IClientUserMap_SetSelfAsChatDestination)
	NAMED_VFUNC(bool, updateAppOwnershipTicket(const AppId_t appId, const bool staleOnly), (this, appId, staleOnly), VFT::IClientUserMap_BUpdateAppOwnershipTicket)
};
