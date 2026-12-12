#pragma once

#include "types.hpp"

#include "../vft.hpp"

//This are flags for some reason
enum class ERemoteStorageSyncDirection : uint32_t
{
	Down = 1 << 0,
	Up = 1 << 1,
};

enum class ERemoteStorageSyncFlags : uint32_t
{
	ACLaunch = 1 << 1,
	ACExit = 1 << 2
};

enum class ERemoteStorageSyncState : uint32_t
{
	Disabled,
	Unknown,
	Synchronized,
	InProgress,
	ChangesInCloud,
	ChangesLocally,
	ChangesInCloudAndLocally,
	ConflictingChanges,
	NotInitialized
};

SDK_Struct RemoteStorageSynced_t
{
	const AppId_t appId;			//0x0
	const EResult result;			//0x4
	const uint32_t __field0x8;	//0x8
};	//0xC

SDK_Class IClientRemoteStorageMap
{
public:

	NAMED_VFUNC(bool, getQuota(const AppId_t appId, uint64_t* quota, uint64_t* maxFiles), (this, appId, quota, maxFiles), VFT::IClientRemoteStorageMap_GetQuota)
	NAMED_VFUNC(bool, isAppSyncInProgress(const AppId_t appId), (this, appId), VFT::IClientRemoteStorageMap_IsAppSyncInProgress)
	NAMED_VFUNC(bool, isCloudEnabledForAccount(), (this), VFT::IClientRemoteStorageMap_IsCloudEnabledForAccount)
	NAMED_VFUNC(bool, isCloudEnabledForApp(const AppId_t appId), (this, appId), VFT::IClientRemoteStorageMap_IsCloudEnabledForApp)
	NAMED_VFUNC(void, setCloudEnabledForAccount(const bool enable), (this, enable), VFT::IClientRemoteStorageMap_SetCloudEnabledForAccount)
	NAMED_VFUNC(void, setCloudEnabledForApp(const AppId_t appId, const bool enabled), (this, appId, enabled), VFT::IClientRemoteStorageMap_SetCloudEnabledForApp)
	NAMED_VFUNC(bool, synchronizeApp(const AppId_t appId, const ERemoteStorageSyncDirection direction, const ERemoteStorageSyncFlags flags), (this, appId, direction, flags), VFT::IClientRemoteStorageMap_SynchronizeApp)
};
