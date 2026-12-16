#pragma once

#include "types.hpp"

#include "../vft.hpp"

#include <cstdint>
#include <map>


enum class EAppReleaseState
{
	Unknown = 0,
	Unavailable = 1,
	Prerelease = 2,
	Preloadonly = 3,
	Released = 4,
	Disabled = 5,
};
extern const std::map<EAppReleaseState, const char*> EAppReleaseStateStrings;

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

extern const std::map<EAppState, const char*> EAppStateStrings;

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

extern const std::map<EAppUpdateError, const char*> EAppUpdateErrorStrings;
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

extern const std::map<EAppUpdateProgressType, const char*> EAppUpdateProgressTypeStrings;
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

extern const std::map<EAppUpdateState, const char*> EAppUpdateStateStrings;

SDK_Struct AppEventStateChange_t
{
	AppId_t appId;
	EAppState oldState;
	EAppState newState;
	EAppUpdateError error;
};

SDK_Struct AppLaunchResult_t
{
	GameId_t gameId;			//0x0
	EAppUpdateError error;		//0x8
	uint8_t __pad0x8[0x200];	//0xC
};	//0x20C

SDK_Struct AppStateInfo_t
{
    uint32_t releaseState;				//0x0
    EAppOwnershipFlags ownershipFlags;	//0x4
    uint8_t __pad0x8[0x4];				//0x8
    uint32_t ownerAccountId;			//0xC
    uint8_t __pad0x10[0x4];				//0x10
    int32_t subscriptionTime;			//0x14
    uint8_t __pad0x18[0x4];				//0x18
    timestamp_t expireTime;				//0x1C
    uint32_t subId;						//0x20
    uint8_t __pad0x20[4];				//0x24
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

SDK_Struct DownloadStats_t
{
	uint32_t connections;
	uint32_t bytesPerSecond;
	uint64_t totalBytesDownloaded;
	uint32_t dword10;
	uint64_t qword14;
	char char1C[512]; //Gets filled in with a string from one of m_pRemoteClientManager's virtual function calls
};

SDK_Class IClientAppManagerMap
{
public:
	VFUNC(steamsize_t, getActiveBeta(const AppId_t appId, char* beta, const steamsize_t betaSize), (this, appId, beta, betaSize), VFT::IClientAppManagerMap_GetActiveBeta)
	VFUNC(int32_t, getAppDownloadQueueIndex(const AppId_t appId), (this, appId), VFT::IClientAppManagerMap_GetAppDownloadQueueIndex)
	VFUNC(steamsize_t, getAppInstallDir(const AppId_t appId, char* dir, const steamsize_t dirSize), (this, appId, dir, dirSize), VFT::IClientAppManagerMap_GetAppInstallDir)
	VFUNC(EAppState, getAppInstallState(const AppId_t appId), (this, appId), VFT::IClientAppManagerMap_GetAppInstallState)
	VFUNC(uint32_t, getAppLibraryFolder(const AppId_t appId), (this, appId), VFT::IClientAppManagerMap_GetAppLibraryFolder)
	VFUNC(bool, getAppStateInfo(const AppId_t appId, AppStateInfo_t* info), (this, appId, info), VFT::IClientAppManagerMap_GetAppStateInfo)
	VFUNC
	(
		bool,
		getBetaInfo
		(
			const AppId_t appId,
			const uint32_t index,
			uint32_t* flags,
			uint32_t* buildId,
			char* name,
			const steamsize_t nameSize,
			char* description,
			const steamsize_t descriptionSize,
			timestamp_t* updated
		),
		(this, appId, index, flags, buildId, name, nameSize, description, descriptionSize, updated),
		VFT::IClientAppManagerMap_GetBetaInfo
	)
	VFUNC(bool, getDownloadStats(DownloadStats_t* stats), (this, stats), VFT::IClientAppManagerMap_GetDownloadStats)
	VFUNC(AppId_t, getDownloadingAppId(), (this), VFT::IClientAppManagerMap_GetDownloadingAppID)
	VFUNC(steamsize_t, getInstalledApps(AppId_t* appIds, const steamsize_t appIdSize), (this, appIds, appIdSize), VFT::IClientAppManagerMap_GetInstalledApps)
	VFUNC(steamsize_t, getLaunchCommandLine(const AppId_t appId, char* cmdLine, const steamsize_t cmdLineSize), (this, appId, cmdLine, cmdLineSize), VFT::IClientAppManagerMap_GetLaunchCommandLine)
	VFUNC(steamsize_t, getLibraryFolderLabel(const uint32_t index, char* path, const steamsize_t labelSize), (this, index, path, labelSize), VFT::IClientAppManagerMap_GetLibraryFolderLabel)
	VFUNC(steamsize_t, getLibraryFolderPath(const uint32_t index, char* path, const steamsize_t pathSize), (this, index, path, pathSize), VFT::IClientAppManagerMap_GetLibraryFolderPath)
	VFUNC(uint32_t, getNumAppsInDownloadQueue(), (this), VFT::IClientAppManagerMap_GetNumAppsInDownloadQueue)
	VFUNC(steamsize_t, getNumBetas(const AppId_t appId, uint32_t* accessible, uint32_t* needsPass), (this, appId, accessible, needsPass), VFT::IClientAppManagerMap_GetNumBetas)
	VFUNC(steamsize_t, getNumInstalledApps(), (this), VFT::IClientAppManagerMap_GetNumInstalledApps)
	VFUNC(uint32_t, getNumLibraryFolders(), (this), VFT::IClientAppManagerMap_GetNumLibraryFolders)
	VFUNC(bool, getUpdateInfo(const AppId_t appId, AppUpdateInfo_t* info), (this, appId, info), VFT::IClientAppManagerMap_GetUpdateInfo)
	VFUNC(EAppUpdateError, installApp(const AppId_t appId, const uint32_t libraryIndex, const bool useAppForInstall), (this, appId, libraryIndex, useAppForInstall), VFT::IClientAppManagerMap_InstallApp)
	VFUNC(bool, isDownloadingEnabled(), (this), VFT::IClientAppManagerMap_BIsDownloadingEnabled)
	VFUNC(HAPICall, launchApp(const CGameId* gameId, const uint32_t launchOption, const uint32_t arg3, const char* args), (this, gameId, launchOption, arg3, args), VFT::IClientAppManagerMap_LaunchApp)
	VFUNC(bool, setActiveBeta(const AppId_t appId, const char* name), (this, appId, name), VFT::IClientAppManagerMap_SetActiveBeta)
	VFUNC(bool, setAppDownloadQueueIndex(const AppId_t appId, const int32_t index), (this, appId, index), VFT::IClientAppManagerMap_SetAppDownloadQueueIndex)
	VFUNC(bool, setDownloadingEnabled(const bool enabled), (this, enabled), VFT::IClientAppManagerMap_SetDownloadingEnabled)
	VFUNC(EAppUpdateError, uninstallApp(const AppId_t appId), (this, appId), VFT::IClientAppManagerMap_UninstallApp)
};
