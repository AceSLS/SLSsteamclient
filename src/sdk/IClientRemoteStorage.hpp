#pragma once

#include "types.hpp"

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

SDK_Class IClientRemoteStorage
{
public:

	virtual void __unk0() = 0;
	virtual void __unk1() = 0;
	virtual void __unk2() = 0;
	virtual void __unk3() = 0;
	virtual void __unk4() = 0;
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
	virtual void __unk15() = 0;
	virtual void __unk16() = 0;
	virtual void __unk17() = 0;
	virtual void __unk18() = 0;
	virtual void __unk19() = 0;
	virtual bool getQuota(const AppId_t appId, uint64_t* quota, uint64_t* maxFiles) = 0;
	virtual void __unk21() = 0;
	virtual void __unk22() = 0;
	virtual bool isCloudEnabledForAccount() = 0;
	virtual bool isCloudEnabledForApp(const AppId_t appId) = 0;
	virtual void setCloudEnabledForApp(const AppId_t appId, const bool enabled) = 0;
	virtual void __unk26() = 0;
	virtual void __unk27() = 0;
	virtual void __unk28() = 0;
	virtual void __unk29() = 0;
	virtual void __unk30() = 0;
	virtual void __unk31() = 0;
	virtual void __unk32() = 0;
	virtual void __unk33() = 0;
	virtual void __unk34() = 0;
	virtual void __unk35() = 0;
	virtual void __unk36() = 0;
	virtual void __unk37() = 0;
	virtual void __unk38() = 0;
	virtual void __unk39() = 0;
	virtual void __unk40() = 0;
	virtual void __unk41() = 0;
	virtual void __unk42() = 0;
	virtual void __unk43() = 0;
	virtual void __unk44() = 0;
	virtual void __unk45() = 0;
	virtual void __unk46() = 0;
	virtual void __unk47() = 0;
	virtual void __unk48() = 0;
	virtual void __unk49() = 0;
	virtual void __unk50() = 0;
	virtual void __unk51() = 0;
	virtual void __unk52() = 0;
	virtual void __unk53() = 0;
	virtual void __unk54() = 0;
	virtual void __unk55() = 0;
	virtual void __unk56() = 0;
	virtual void __unk57() = 0;
	virtual void __unk58() = 0;
	virtual void __unk59() = 0;
	virtual void __unk60() = 0;
	virtual void __unk61() = 0;
	virtual void __unk62() = 0;
	virtual void __unk63() = 0;
	virtual void __unk64() = 0;
	virtual void __unk65() = 0;
	virtual void __unk66() = 0;
	virtual void __unk67() = 0;
	virtual void __unk68() = 0;
	virtual void setCloudEnabledForAccount(const bool enable) = 0;
	virtual void __unk70() = 0;
	virtual void __unk71() = 0;
	virtual void __unk72() = 0;
	virtual void __unk73() = 0;
	virtual void __unk74() = 0;
	virtual void __unk75() = 0;
	virtual void __unk76() = 0;
	virtual void __unk77() = 0;
	//Flags 2 = AC Launch (On launch)
	//Flags 4 = AC Exit (On exit)
	virtual bool synchronizeApp(const AppId_t appId, const ERemoteStorageSyncDirection direction, const ERemoteStorageSyncFlags flags) = 0;
	virtual bool isAppSyncInProgress(const AppId_t appId) = 0;
	virtual void __unk80() = 0;
	virtual void __unk81() = 0;
	virtual void __unk82() = 0;
	virtual void __unk83() = 0;
	virtual void __unk84() = 0;
	virtual void __unk85() = 0;
	virtual void __unk86() = 0;
	virtual void __unk87() = 0;
	virtual void __unk88() = 0;
	virtual void __unk89() = 0;
	virtual void __unk90() = 0;
	virtual void __unk91() = 0;
};
