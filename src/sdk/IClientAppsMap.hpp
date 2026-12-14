#pragma once

#include "types.hpp"

#include "../vft.hpp"

#include <cstdint>
#include <unordered_map>


enum class EAppInfoSection : uint32_t
{
	Unknown = 0,
	All = 1,
	Common = 2,
	Extended = 3,
	Config = 4,
	Stats = 5,
	Install = 6,
	Depots = 7,
	Vac = 8,
	Drm = 9,
	Ufs = 10,
	Ogg = 11,
	Items = 12,
	Policies = 13,
	Sysreqs = 14,
	Community = 15,
	Store = 16,
	Localization = 17,
	Broadcastgamedata = 18,
	Computed = 19,
	Albummetadata = 20,
};
extern const std::unordered_map<EAppInfoSection, const char*> EAppInfoSectionStrings;

enum class EAppType
{
	Invalid = 0,
	Game = 1 << 0,
	Application = 1 << 1,
	Tool = 1 << 2,
	Demo = 1 << 3,
	Media = 1 << 4,
	Dlc = 1 << 5,
	Guide = 1 << 6,
	Driver = 1 << 7,
	Config = 1 << 8,
	Hardware = 1 << 9,
	Franchise = 1 << 10,
	Video = 1 << 11,
	Plugin = 1 << 12,
	Music = 1 << 13,
	Series = 1 << 14,
	Comic = 1 << 15,
	Beta = 1 << 16,
};

extern const std::unordered_map<EAppType, const char*> EAppTypeStrings;

SDK_Class IClientAppsMap
{
public:
	VFUNC(steamsize_t, getAppData(const AppId_t appId, const char* key, char* out, const steamsize_t outSize), (this, appId, key, out, outSize), VFT::IClientAppsMap_GetAppData)
	VFUNC(steamsize_t, getAppDataSection(const AppId_t appId, const EAppInfoSection section, uint8_t* out, const steamsize_t outSize, const bool useSymsInsteadOfNames), (this, appId, section, out, outSize, useSymsInsteadOfNames), VFT::IClientAppsMap_GetAppDataSection)
	VFUNC(EAppType, getAppType(const AppId_t appId), (this, appId), VFT::IClientAppsMap_GetAppType)
	VFUNC(steamsize_t, getAvailableLaunchOptions(const AppId_t appId, uint32_t* options, steamsize_t size), (this, appId, options, size), VFT::IClientAppsMap_GetAvailableLaunchOptions)
	VFUNC(AppId_t, getInternalAppIdFromGameId(const CGameId* gameId), (this, gameId), VFT::IClientAppsMap_GetInternalAppIDFromGameID)
};
