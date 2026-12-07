#pragma once

#include "types.hpp"

#include <cstdint>
#include <unordered_map>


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

	virtual steamsize_t getAppData(const AppId_t appId, const char* key, char* out, const steamsize_t outSize) = 0;
	virtual void __unk1() = 0;
	virtual AppId_t getInternalAppIdFromGameId(const CGameId* gameId) = 0;
	virtual void __unk3() = 0;
	virtual steamsize_t getAvailableLaunchOptions(const AppId_t appId, uint32_t* options, steamsize_t size) = 0;
	virtual void __unk5() = 0;
	virtual void __unk6() = 0;
	virtual void __unk7() = 0;
	virtual void __unk8() = 0;
	virtual void __unk9() = 0;
	virtual EAppType getAppType(const AppId_t appId) = 0;
	virtual void __unk11() = 0;
	virtual void __unk12() = 0;
	virtual void __unk13() = 0;
	virtual void __unk14() = 0;
};
