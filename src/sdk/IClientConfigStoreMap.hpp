#pragma once

#include "types.hpp"

#include <cstdint>


enum class EConfigStore : uint32_t
{
	None,
	Install,
	UserRoaming,
	UserLocal,
	MachineUser
};

SDK_Class IClientConfigStoreMap
{
public:

	virtual void __unk0() = 0;
	virtual void __unk1() = 0;
	virtual void __unk2() = 0;
	virtual void __unk3() = 0;
	virtual void __unk4() = 0;
	virtual const char* getString(const EConfigStore store, const char* name, const char* defaultValue) = 0;
	virtual void __unk6() = 0;
	virtual void __unk7() = 0;
	virtual void __unk8() = 0;
	virtual void __unk9() = 0;
	virtual void __unk10() = 0;
	virtual void __unk11() = 0;
	virtual void __unk12() = 0;
	virtual bool setString(const EConfigStore store, const char* name, const char* value) = 0;
	virtual void __unk14() = 0;
	virtual void __unk15() = 0;
	virtual void __unk16() = 0;
	virtual void __unk17() = 0;
	virtual bool flushToDisk(const bool isShutdown) = 0;
	virtual void __unk19() = 0;
	virtual void __unk20() = 0;

};
