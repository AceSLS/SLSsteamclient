#pragma once

#include "CUtl.hpp"
#include "types.hpp"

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

	virtual bool isSet(const EConfigStore store, const char* name) = 0;
	virtual bool getBool(const EConfigStore store, const char* name, const bool defaultValue) = 0;
	virtual int32_t getInt(const EConfigStore store, const char* name, const int32_t defaultValue) = 0;
	virtual uint64_t getUInt64(const EConfigStore store, const char* name, const uint64_t defaultValue) = 0;
	virtual float getFloat(const EConfigStore store, const char* name, const float defaultValue) = 0;
	virtual const char* getString(const EConfigStore store, const char* name, const char* defaultValue) = 0;
	virtual steamsize_t getBinary(const EConfigStore store, const char* name, uint8_t* dest, const steamsize_t destSize) = 0;
	virtual steamsize_t getBinary(const EConfigStore store, const char* name, CUtlBuffer* buf) = 0;
	virtual steamsize_t getBinaryWaterMarked(const EConfigStore store, const char* name, uint8_t* dest, const steamsize_t destSize) = 0;
	virtual bool setBool(const EConfigStore store, const char* name, const bool value) = 0;
	virtual bool setInt(const EConfigStore store, const char* name, const int32_t value) = 0;
	virtual bool setUInt64(const EConfigStore store, const char* name, const uint64_t value) = 0;
	virtual bool setFloat(const EConfigStore store, const char* name, const float value) = 0;
	virtual bool setString(const EConfigStore store, const char* name, const char* value) = 0;
	virtual bool setBinary(const EConfigStore store, const char* name, const uint8_t* bytes, const steamsize_t bytesSize) = 0;
	virtual bool setBinaryWatermarked(const EConfigStore store, const char* name, const uint8_t* bytes, const steamsize_t bytesSize) = 0;
	virtual bool removeKey(const EConfigStore store, const char* name) = 0;
	virtual void __unk17() = 0;
	virtual bool flushToDisk(const bool isShutdown) = 0;
	virtual uint32_t getSubKeyCount(const EConfigStore store, const char* name) = 0;
	virtual const char* getSubKeyName(const EConfigStore store, const char* name, const uint32_t index) = 0;
};
