#pragma once

#include "types.hpp"

#include <cstdint>


class IClientAppsMap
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
	virtual void __unk10() = 0;
	virtual void __unk11() = 0;
	virtual void __unk12() = 0;
	virtual void __unk13() = 0;
	virtual void __unk14() = 0;
};
