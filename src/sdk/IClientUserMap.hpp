#pragma once

#include "types.hpp"
#include "../vft.hpp"

#include <cstdint>
#include <map>


enum class ELogonState
{
	LoggedOff = 0,
	Connecting = 1,
	Connected = 2,
	LoggingOn = 3,
	LoggedOn = 4,
	LoggingOff = 5,
};

extern const std::map<ELogonState, const char*> ELogonStateStrings;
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

	VFUNC(bool, getAccountName(char* name, const steamsize_t nameSize), (this, name, nameSize), VFT::IClientUserMap_GetAccountName)
	VFUNC(ELogonState, getLogonState(), (this), VFT::IClientUserMap_GetLogonState)
	VFUNC(uint32_t, getNumRunningGames(), (this), VFT::IClientUserMap_NumGamesRunning)
	VFUNC(CGameId, getRunningGameId(const uint32_t index), (this, index), VFT::IClientUserMap_GetRunningGameID)
	VFUNC(void, getSteamGuardDetails(), (this), VFT::IClientUserMap_GetSteamGuardDetails)
	VFUNC(CSteamId, getSteamId(), (this), VFT::IClientUserMap_GetSteamID)
	VFUNC(steamsize_t, getSubscribedApps(AppId_t* appIds, const steamsize_t appIdsSize, const bool a3), (this, appIds, appIdsSize, a3), VFT::IClientUserMap_GetSubscribedApps)
	VFUNC(bool, hasCachedCredentails(const char* username), (this, username), VFT::IClientUserMap_BHasCachedCredentials)
	VFUNC(bool, isSubscribed(const AppId_t appId), (this, appId), VFT::IClientUserMap_BIsSubscribedApp)
	VFUNC(void, logOff(), (this), VFT::IClientUserMap_LogOff)
	VFUNC(EResult, logOn(const CSteamId steamId), (this, steamId), VFT::IClientUserMap_LogOn)
	VFUNC(bool, loggedOn(), (this), VFT::IClientUserMap_BLoggedOn)
	VFUNC(void, requestWebAuthToken(), (this), VFT::IClientUserMap_RequestWebAuthToken)
	VFUNC(bool, setAccountNameForCachedCredentialLogin(const char* username, const bool a2), (this, username, a2), VFT::IClientUserMap_SetAccountNameForCachedCredentialLogin)
	VFUNC(bool, setLanguage(const char* language), (this, language), VFT::IClientUserMap_SetLanguage)
	VFUNC(void, setLoginInformation(const char* username, const char* password, const bool remember), (this, username, password, remember), VFT::IClientUserMap_SetLoginInformation)
	VFUNC(void, setSelfAsChatDestination(const bool a1), (this, a1), VFT::IClientUserMap_SetSelfAsChatDestination)
	VFUNC(bool, updateAppOwnershipTicket(const AppId_t appId, const bool staleOnly), (this, appId, staleOnly), VFT::IClientUserMap_BUpdateAppOwnershipTicket)
};
