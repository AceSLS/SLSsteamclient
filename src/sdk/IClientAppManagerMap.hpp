#pragma once

#include "types.hpp"

#include <cstdint>
#include <unordered_map>


enum class EAppState : uint32_t
{
	Uninstalled = 1 << 0,
	UpdateRequired = 1 << 1,
	FullyInstalled = 1 << 2,
	UpdateQueued = 1 << 3,
	UpdateOptional = 1 << 4,
	FilesMissing = 1 << 5,
	SharedOnly = 1 << 6,
	FilesCorrupt = 1 << 7,
	UpdateRunning = 1 << 8,
	UpdatePaused = 1 << 9,
	UpdateStarted = 1 << 10,
	Uninstalling = 1 << 11,
	BackupRunning = 1 << 12,
	AppRunning = 1 << 13,
	ComponentInUse = 1 << 14,
	MovingFolder = 1 << 15,
	Terminating = 1 << 16,
	PrefetchingInfo = 1 << 17,
	PeerServer = 1 << 18,
	UpdatedDisabledByApp = 1 << 19,
};

extern const std::unordered_map<EAppState, const char*> EAppStateStrings;

enum class EAppUpdateError : uint32_t
{
	NoError = 0,
	UnspecifiedError = 1,
	Paused = 2,
	Canceled = 3,
	Suspended = 4,
	NoSubscription = 5,
	NoConnection = 6,
	ConnectionTimeout = 7,
	MissingDecryptionKey = 8,
	MissingConfiguration = 9,
	DiskReadFailure = 10,
	DiskWriteFailure = 11,
	NotEnoughDiskSpace = 12,
	CorruptGameFiles = 13,
	WaitingForDisk = 14,
	InvalidInstallPath = 15,
	ApplicationRunning = 16,
	DependencyFailure = 17,
	NotInstalled = 18,
	UpdateRequired = 19,
	StillBusy = 20,
	NoConnectionToContentServers = 21,
	InvalidApplicationConfiguration = 22,
	InvalidContentConfiguration = 23,
	ManifestUnavailable = 24,
	NotReleased = 25,
	RegionRestricted = 26,
	CorruptDepotCache = 27,
	MissingExecutable = 28,
	InvalidPlatform = 29,
	InvalidFileSystem = 30,
	CorruptUpdateFiles = 31,
	DownloadDisabled = 32,
	SharedLibraryLocked = 33,
	PurchasePending = 34,
	OtherSessionPlaying = 35,
	CorruptDownload = 36,
	CorruptDisk = 37,
	MissingFilePermissions = 38,
	FileLocked = 39,
	ContentUnavailable = 40,
	Requires64bitOperatingSystem = 41,
	MissingUpdateFiles = 42,
	NotEnoughDiskQuota = 43,
	SiteLicenseLocked = 44,
	ParentalControlBlocked = 45,
	CreateProcessFailed = 46,
	SteamClientOutOfDate = 47,
	AllowedPlaytimeExceeded = 48,
	CorruptFileSignature = 49,
	MissingGameFiles = 50,
	CompatToolFailed = 51,
	InstallPathRemoved = 52,
	InvalidBackupPath = 53,
	InvalidPasscode = 54,
	SelfUpdating = 55,
	AllowedPlaytimeExceeded2 = 56,
	BlockedArguments = 57,
};

extern const std::unordered_map<EAppUpdateError, const char*> EAppUpdateErrorStrings;
const char* EAppUpdateError_ToString(const EAppUpdateError error);

enum class EAppUpdateProgressType
{
	VerifyingInstalled = 0,
	Preallocating = 1,
	Downloading = 2,
	Staging = 3,
	VerifyingStaged = 4,
	Copying = 5,
	Committing = 6,
};

extern const std::unordered_map<EAppUpdateProgressType, const char*> EAppUpdateProgressTypeStrings;
const char* EAppUpdateProgressType_ToString(const EAppUpdateProgressType type);

enum class EAppUpdateState
{
	RunningUpdate = 1 << 0,
	Reconfiguring = 1 << 1,
	VerifyingInstalled = 1 << 2,
	Preallocating = 1 << 4,
	Downloading = 1 << 5,
	Staging = 1 << 6,
	VerifyingStaged = 1 << 7,
	Committing = 1 << 8,
	RunningScript = 1 << 9,
	Stopping = 1 << 10,
};

extern const std::unordered_map<EAppUpdateState, const char*> EAppUpdateStateStrings;

SDK_Struct AppEventStateChange_t
{
	AppId_t appId;
	EAppState oldState;
	EAppState newState;
	EAppUpdateError error;
};

SDK_Struct DownloadStats_t
{
	uint32_t connections;
    uint32_t bytesPerSecond;
    uint64_t totalBytesDownloaded;
    uint32_t dword10;
    uint64_t qword14;
    char char1C[512]; //Gets filled in with a string from one of m_pRemoteClientManager's virtual function calls
};

SDK_Struct AppUpdateInfo_t
{
	SDK_Struct Progress_t
	{
		uint64_t bytesDownloaded;
		uint64_t bytesTotal;
		uint64_t field0x10;
	}; //0x18

	uint8_t __pad0x0[4];			//0x0
	EAppUpdateState stateFlags;		//0x4
	uint8_t __pad0x8[24];			//0x8
	uint32_t currentBuildId;		//0x20
	uint32_t targetBuildID;			//0x24
	uint8_t __pad0x28[8];			//0x28
	uint32_t networkUse;			//0x30
	uint32_t cpuUse;				//0x34
	uint32_t diskUse;				//0x38
	EAppUpdateError updateError;	//0x3C
	uint8_t __pad0x40[16];			//0x40
	Progress_t verify;				//0x50
	Progress_t prealloc;			//0x68
	Progress_t download;			//0x80
	Progress_t stage;				//0x98
	Progress_t verifyingstage;		//0xB0
	Progress_t copy;				//0xC8
	Progress_t commit;				//0xE0
};	//0xF8

SDK_Class IClientAppManagerMap
{
public:

	//useAppForInstall will decide wheter steam modifies the CSteamClientApps stateflags  (true)
	//or the CUserAppManager itself (false)
	virtual EAppUpdateError installApp(const AppId_t appId, const uint32_t libraryIndex, const bool useAppForInstall) = 0;
	virtual EAppUpdateError uninstallApp(const AppId_t appId) = 0;
	virtual void* launchApp(const CGameId* gameId, const uint32_t launchOption, const uint32_t arg3, const char* args) = 0;
	virtual void __unk3() = 0;
	virtual EAppState getAppInstallState(const AppId_t appId) = 0;
	virtual steamsize_t getAppInstallDir(const AppId_t appId, char* dir, const steamsize_t dirSize) = 0;
	virtual void __unk6() = 0;
	virtual void __unk7() = 0;
	virtual void __unk8() = 0;
	virtual void __unk9() = 0;
	virtual void __unk10() = 0;
	virtual void __unk11() = 0;
	virtual void __unk12() = 0;
	virtual void __unk13() = 0;
	virtual void __unk14() = 0;
	virtual steamsize_t getNumInstalledApps() = 0;
	virtual steamsize_t getInstalledApps(AppId_t* appIds, const steamsize_t appIdSize) = 0;
	virtual void __unk17() = 0;
	virtual void __unk18() = 0;
	virtual void __unk19() = 0;
	virtual bool getAppUpdateInfo(const AppId_t appId, AppUpdateInfo_t* info) = 0;
	virtual void __unk21() = 0;
	virtual void __unk22() = 0;
	virtual void __unk23() = 0;
	virtual void __unk24() = 0;
	virtual void __unk25() = 0;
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
	virtual bool setDownloadingEnabled(const bool enabled) = 0;
	virtual bool isDownloadingEnabled() = 0;
	virtual bool getDownloadStats(DownloadStats_t* stats) = 0; //Expects zeroed memory!
	virtual AppId_t getDownloadingAppId() = 0;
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
	virtual bool setAppDownloadQueueIndex(const AppId_t appId, const int32_t index) = 0; //All code paths return false
	virtual int32_t getAppDownloadQueueIndex(const AppId_t appId) = 0; //-1 when not queued
	virtual void __unk59() = 0;
	virtual uint32_t getNumAppsInDownloadQueue() = 0;
	virtual void __unk61() = 0;
	virtual void __unk62() = 0;
	virtual void __unk63() = 0;
	virtual void __unk64() = 0;
	virtual void __unk65() = 0;
	virtual void __unk66() = 0;
	virtual void __unk67() = 0;
	virtual void __unk68() = 0;
	virtual void __unk69() = 0;
	virtual void __unk70() = 0;
	virtual void __unk71() = 0;
	virtual void __unk72() = 0;
	virtual void __unk73() = 0;
	virtual void __unk74() = 0;
	virtual uint32_t getNumLibraryFolders() = 0;
	virtual steamsize_t getLibraryFolderPath(const uint32_t index, char* path, const steamsize_t pathSize) = 0;
	virtual void __unk77() = 0;
	virtual void __unk78() = 0;
	virtual steamsize_t getLibraryFolderLabel(const uint32_t index, char* path, const steamsize_t labelSize) = 0;
	virtual void __unk80() = 0;
	virtual void __unk81() = 0;
	virtual uint32_t getAppLibraryFolder(const AppId_t appId) = 0;
	virtual void __unk83() = 0;
	virtual void __unk84() = 0;
	virtual void __unk85() = 0;
	virtual void __unk86() = 0;
	virtual void __unk87() = 0;
	virtual void __unk88() = 0;
	virtual void __unk89() = 0;
	virtual void __unk90() = 0;
	virtual void __unk91() = 0;
	virtual void __unk92() = 0;
	virtual void __unk93() = 0;
	virtual void __unk94() = 0;
	virtual void __unk95() = 0;
	virtual void __unk96() = 0;
	virtual steamsize_t getLaunchCommandLine(const AppId_t appId, char* cmdLine, const steamsize_t cmdLineSize) = 0;
	virtual void __unk98() = 0;
	virtual void __unk99() = 0;
	virtual void __unk100() = 0;
	virtual void __unk101() = 0;
	virtual void __unk102() = 0;
	virtual void __unk103() = 0;
	virtual void __unk104() = 0;
	virtual void __unk105() = 0;
	virtual void __unk106() = 0;
	virtual void __unk107() = 0;
	virtual void __unk108() = 0;
	virtual void __unk109() = 0;
	virtual void __unk110() = 0;
	virtual void __unk111() = 0;
	virtual void __unk112() = 0;
	virtual void __unk113() = 0;
};
