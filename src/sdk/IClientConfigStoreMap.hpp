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

	NAMED_VFUNC(bool, flushToDisk(const bool isShutdown), (this, isShutdown), VFT::IClientConfigStoreMap_FlushToDisk)
	NAMED_VFUNC(steamsize_t, getBinary(const EConfigStore store, const char* name, uint8_t* dest, const steamsize_t destSize), (this, store, name, dest, destSize), VFT::IClientConfigStoreMap_GetBinary)
	NAMED_VFUNC(steamsize_t, getBinary(const EConfigStore store, const char* name, CUtlBuffer* buf), (this, store, name, buf), VFT::IClientConfigStoreMap_GetBinary2)
	NAMED_VFUNC(steamsize_t, getBinaryWaterMarked(const EConfigStore store, const char* name, uint8_t* dest, const steamsize_t destSize), (this, store, name, dest, destSize), VFT::IClientConfigStoreMap_GetBinaryWatermarked)
	NAMED_VFUNC(bool, getBool(const EConfigStore store, const char* name, const bool defaultValue), (this, store, name, defaultValue), VFT::IClientConfigStoreMap_GetBool)
	NAMED_VFUNC(float, getFloat(const EConfigStore store, const char* name, const float defaultValue), (this, store, name, defaultValue), VFT::IClientConfigStoreMap_GetFloat)
	NAMED_VFUNC(int32_t, getInt(const EConfigStore store, const char* name, const int32_t defaultValue), (this, store, name, defaultValue), VFT::IClientConfigStoreMap_GetInt)
	NAMED_VFUNC(const char*, getString(const EConfigStore store, const char* name, const char* defaultValue), (this, store, name, defaultValue), VFT::IClientConfigStoreMap_GetString)
	NAMED_VFUNC(uint32_t, getSubKeyCount(const EConfigStore store, const char* name), (this, store, name), VFT::IClientConfigStoreMap_GetSubKeyCount)
	NAMED_VFUNC(const char*, getSubKeyName(const EConfigStore store, const char* name, const uint32_t index), (this, store, name, index), VFT::IClientConfigStoreMap_GetSubKeyName)
	NAMED_VFUNC(uint64_t, getUInt64(const EConfigStore store, const char* name, const uint64_t defaultValue), (this, store, name, defaultValue), VFT::IClientConfigStoreMap_GetUint64)
	NAMED_VFUNC(bool, isSet(const EConfigStore store, const char* name), (this, store, name), VFT::IClientConfigStoreMap_IsSet)
	NAMED_VFUNC(bool, removeKey(const EConfigStore store, const char* name), (this, store, name), VFT::IClientConfigStoreMap_RemoveKey)
	NAMED_VFUNC(bool, setBinary(const EConfigStore store, const char* name, const uint8_t* bytes, const steamsize_t bytesSize), (this, store, name, bytes, bytesSize), VFT::IClientConfigStoreMap_SetBinary)
	NAMED_VFUNC(bool, setBinaryWatermarked(const EConfigStore store, const char* name, const uint8_t* bytes, const steamsize_t bytesSize), (this, store, name, bytes, bytesSize), VFT::IClientConfigStoreMap_SetBinaryWatermarked)
	NAMED_VFUNC(bool, setBool(const EConfigStore store, const char* name, const bool value), (this, store, name, value), VFT::IClientConfigStoreMap_SetBool)
	NAMED_VFUNC(bool, setFloat(const EConfigStore store, const char* name, const float value), (this, store, name, value), VFT::IClientConfigStoreMap_SetFloat)
	NAMED_VFUNC(bool, setInt(const EConfigStore store, const char* name, const int32_t value), (this, store, name, value), VFT::IClientConfigStoreMap_SetInt)
	NAMED_VFUNC(bool, setString(const EConfigStore store, const char* name, const char* value), (this, store, name, value), VFT::IClientConfigStoreMap_SetString)
	NAMED_VFUNC(bool, setUInt64(const EConfigStore store, const char* name, const uint64_t value), (this, store, name, value), VFT::IClientConfigStoreMap_SetUint64)
};
