#pragma once

#include "types.hpp"

#include "../vft.hpp"

enum class EAPICall : uint32_t
{
	LaunchApp = 0x13610b,
};

enum class EAPICallFailureReason : uint32_t
{

};

enum class ELauncherType : uint32_t
{
	Default,
	PW_Dota2,
	Nexon_Dota2,
	SteamCMD,
	PW_CSGO,
	ClientUI,
	SteamHDL,
	SteamChina,
	SingleApp,
	GameServer,
	UnkownType
};


SDK_Class IClientUtilsMap
{
public:

	VFUNC(EAPICallFailureReason, getAPICallFailureReason(const HAPICall handle), (this, handle), VFT::IClientUtilsMap_GetAPICallFailureReason)
	VFUNC(bool, getAPIcallResult(const HAPICall handle, void* callback, const steamsize_t callbackSize, const EAPICall type, bool* failed), (this, handle, callback, callbackSize, type, failed), VFT::IClientUtilsMap_GetAPICallResult)
	VFUNC(uint32_t, getNumRunningApps(), (this), VFT::IClientUtilsMap_GetNumRunningApps)
	VFUNC(bool, getOfflineMode(), (this), VFT::IClientUtilsMap_GetOfflineMode)
	VFUNC(bool, isAPICallCompleted(const HAPICall handle, bool* failed), (this, handle, failed), VFT::IClientUtilsMap_IsAPICallCompleted)
	VFUNC(AppId_t, setAppIdForCurrentPipe(const AppId_t appId, const bool a2), (this, appId, a2), VFT::IClientUtilsMap_SetAppIDForCurrentPipe)
	VFUNC(void, setLauncherType(const ELauncherType type), (this, type), VFT::IClientUtilsMap_SetLauncherType)
};
