#pragma once

#include "CUtl.hpp"
#include "types.hpp"

#include "../vft.hpp"

#include <cstdint>


enum class EConfigStore : uint32_t
{
	Invalid,
	Install,
	UserRoaming,
	UserLocal,
	MachineUser,
	Max,
};

extern const std::unordered_map<EConfigStore, const char*> EConfigStoreStrings;
const char* EConfigStore_ToString(const EConfigStore store);

SDK_Class IClientConfigStoreMap
{
public:

	VFUNC(bool, flushToDisk(const bool isShutdown), (this, isShutdown), VFT::IClientConfigStoreMap_FlushToDisk)
	VFUNC(steamsize_t, getBinary(const EConfigStore store, const char* name, uint8_t* dest, const steamsize_t destSize), (this, store, name, dest, destSize), VFT::IClientConfigStoreMap_GetBinary)
	VFUNC(steamsize_t, getBinary(const EConfigStore store, const char* name, CUtlBuffer* buf), (this, store, name, buf), VFT::IClientConfigStoreMap_GetBinary2)
	VFUNC(steamsize_t, getBinaryWaterMarked(const EConfigStore store, const char* name, uint8_t* dest, const steamsize_t destSize), (this, store, name, dest, destSize), VFT::IClientConfigStoreMap_GetBinaryWatermarked)
	VFUNC(bool, getBool(const EConfigStore store, const char* name, const bool defaultValue), (this, store, name, defaultValue), VFT::IClientConfigStoreMap_GetBool)
	VFUNC(float, getFloat(const EConfigStore store, const char* name, const float defaultValue), (this, store, name, defaultValue), VFT::IClientConfigStoreMap_GetFloat)
	VFUNC(int32_t, getInt(const EConfigStore store, const char* name, const int32_t defaultValue), (this, store, name, defaultValue), VFT::IClientConfigStoreMap_GetInt)
	VFUNC(const char*, getString(const EConfigStore store, const char* name, const char* defaultValue), (this, store, name, defaultValue), VFT::IClientConfigStoreMap_GetString)
	VFUNC(uint32_t, getSubKeyCount(const EConfigStore store, const char* name), (this, store, name), VFT::IClientConfigStoreMap_GetSubKeyCount)
	VFUNC(const char*, getSubKeyName(const EConfigStore store, const char* name, const uint32_t index), (this, store, name, index), VFT::IClientConfigStoreMap_GetSubKeyName)
	VFUNC(uint64_t, getUInt64(const EConfigStore store, const char* name, const uint64_t defaultValue), (this, store, name, defaultValue), VFT::IClientConfigStoreMap_GetUint64)
	VFUNC(bool, isSet(const EConfigStore store, const char* name), (this, store, name), VFT::IClientConfigStoreMap_IsSet)
	VFUNC(bool, removeKey(const EConfigStore store, const char* name), (this, store, name), VFT::IClientConfigStoreMap_RemoveKey)
	VFUNC(bool, setBinary(const EConfigStore store, const char* name, const uint8_t* bytes, const steamsize_t bytesSize), (this, store, name, bytes, bytesSize), VFT::IClientConfigStoreMap_SetBinary)
	VFUNC(bool, setBinaryWatermarked(const EConfigStore store, const char* name, const uint8_t* bytes, const steamsize_t bytesSize), (this, store, name, bytes, bytesSize), VFT::IClientConfigStoreMap_SetBinaryWatermarked)
	VFUNC(bool, setBool(const EConfigStore store, const char* name, const bool value), (this, store, name, value), VFT::IClientConfigStoreMap_SetBool)
	VFUNC(bool, setFloat(const EConfigStore store, const char* name, const float value), (this, store, name, value), VFT::IClientConfigStoreMap_SetFloat)
	VFUNC(bool, setInt(const EConfigStore store, const char* name, const int32_t value), (this, store, name, value), VFT::IClientConfigStoreMap_SetInt)
	VFUNC(bool, setString(const EConfigStore store, const char* name, const char* value), (this, store, name, value), VFT::IClientConfigStoreMap_SetString)
	VFUNC(bool, setUInt64(const EConfigStore store, const char* name, const uint64_t value), (this, store, name, value), VFT::IClientConfigStoreMap_SetUint64)
};
