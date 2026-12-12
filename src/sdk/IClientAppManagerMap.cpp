#include "IClientAppManagerMap.hpp"

const std::unordered_map<EAppReleaseState, const char*> EAppReleaseStateStrings
{
	std::make_pair(EAppReleaseState::Unknown, "Unknown"),
	std::make_pair(EAppReleaseState::Unavailable, "Unavailable"),
	std::make_pair(EAppReleaseState::Prerelease, "Pre Release"),
	std::make_pair(EAppReleaseState::Preloadonly, "Preload only"),
	std::make_pair(EAppReleaseState::Released, "Released"),
	std::make_pair(EAppReleaseState::Disabled, "Disabled"),
};

const std::unordered_map<EAppState, const char*> EAppStateStrings
{
	std::make_pair(EAppState::Uninstalled, "Uninstalled"),
	std::make_pair(EAppState::UpdateRequired, "Update Required"),
	std::make_pair(EAppState::FullyInstalled, "Fully Installed"),
	std::make_pair(EAppState::UpdateQueued, "Update Queued"),
	std::make_pair(EAppState::UpdateOptional, "Update Optional"),
	std::make_pair(EAppState::FilesMissing, "Files Missing"),
	std::make_pair(EAppState::SharedOnly, "Shared Only"),
	std::make_pair(EAppState::FilesCorrupt, "Files Corrupt"),
	std::make_pair(EAppState::UpdateRunning, "Update Running"),
	std::make_pair(EAppState::UpdatePaused, "Update Paused"),
	std::make_pair(EAppState::UpdateStarted, "Update Started"),
	std::make_pair(EAppState::Uninstalling, "Uninstalling"),
	std::make_pair(EAppState::BackupRunning, "Backup Running"),
	std::make_pair(EAppState::AppRunning, "App Running"),
	std::make_pair(EAppState::ComponentInUse, "Component In Use"),
	std::make_pair(EAppState::MovingFolder, "Moving Folder"),
	std::make_pair(EAppState::Terminating, "Terminating"),
	std::make_pair(EAppState::PrefetchingInfo, "Prefetching Info"),
	std::make_pair(EAppState::PeerServer, "Peer Server"),
	std::make_pair(EAppState::UpdatedDisabledByApp, "Updated Disabled by app"),
};

const std::unordered_map<EAppUpdateError, const char*> EAppUpdateErrorStrings
{
	std::make_pair(EAppUpdateError::NoError, "No Error"),
	std::make_pair(EAppUpdateError::UnspecifiedError, "Unspecified Error"),
	std::make_pair(EAppUpdateError::Paused, "Paused"),
	std::make_pair(EAppUpdateError::Canceled, "Canceled"),
	std::make_pair(EAppUpdateError::Suspended, "Suspended"),
	std::make_pair(EAppUpdateError::NoSubscription, "No subscription"),
	std::make_pair(EAppUpdateError::NoConnection, "No connection"),
	std::make_pair(EAppUpdateError::ConnectionTimeout, "Connection timeout"),
	std::make_pair(EAppUpdateError::MissingDecryptionKey, "Missing decryption key"),
	std::make_pair(EAppUpdateError::MissingConfiguration, "Missing configuration"),
	std::make_pair(EAppUpdateError::DiskReadFailure, "Disk read failure"),
	std::make_pair(EAppUpdateError::DiskWriteFailure, "Disk write failure"),
	std::make_pair(EAppUpdateError::NotEnoughDiskSpace, "Not enough disk space"),
	std::make_pair(EAppUpdateError::CorruptGameFiles, "Corrupt game files"),
	std::make_pair(EAppUpdateError::WaitingForDisk, "Waiting for disk"),
	std::make_pair(EAppUpdateError::InvalidInstallPath, "Invalid install path"),
	std::make_pair(EAppUpdateError::ApplicationRunning, "Application running"),
	std::make_pair(EAppUpdateError::DependencyFailure, "Dependency failure"),
	std::make_pair(EAppUpdateError::NotInstalled, "Not installed"),
	std::make_pair(EAppUpdateError::UpdateRequired, "Update required"),
	std::make_pair(EAppUpdateError::StillBusy, "Still busy"),
	std::make_pair(EAppUpdateError::NoConnectionToContentServers, "No connection to content servers"),
	std::make_pair(EAppUpdateError::InvalidApplicationConfiguration, "Invalid application configuration"),
	std::make_pair(EAppUpdateError::InvalidContentConfiguration, "Invalid content configuration"),
	std::make_pair(EAppUpdateError::ManifestUnavailable, "Manifest unavailable"),
	std::make_pair(EAppUpdateError::NotReleased, "Not released"),
	std::make_pair(EAppUpdateError::RegionRestricted, "Region restricted"),
	std::make_pair(EAppUpdateError::CorruptDepotCache, "Corrupt depot cache"),
	std::make_pair(EAppUpdateError::MissingExecutable, "Missing executable"),
	std::make_pair(EAppUpdateError::InvalidPlatform, "Invalid platform"),
	std::make_pair(EAppUpdateError::InvalidFileSystem, "Invalid file system"),
	std::make_pair(EAppUpdateError::CorruptUpdateFiles, "Corrupt update files"),
	std::make_pair(EAppUpdateError::DownloadDisabled, "Download disabled"),
	std::make_pair(EAppUpdateError::SharedLibraryLocked, "Shared library locked"),
	std::make_pair(EAppUpdateError::PurchasePending, "Purchase pending"),
	std::make_pair(EAppUpdateError::OtherSessionPlaying, "Other session playing"),
	std::make_pair(EAppUpdateError::CorruptDownload, "Corrupt download"),
	std::make_pair(EAppUpdateError::CorruptDisk, "Corrupt disk"),
	std::make_pair(EAppUpdateError::MissingFilePermissions, "Missing file permissions"),
	std::make_pair(EAppUpdateError::FileLocked, "File locked"),
	std::make_pair(EAppUpdateError::ContentUnavailable, "Content unavailable"),
	std::make_pair(EAppUpdateError::Requires64bitOperatingSystem, "Requires 64bit operating system"),
	std::make_pair(EAppUpdateError::MissingUpdateFiles, "Missing update files"),
	std::make_pair(EAppUpdateError::NotEnoughDiskQuota, "Not enough disk quota"),
	std::make_pair(EAppUpdateError::SiteLicenseLocked, "Site License locked"),
	std::make_pair(EAppUpdateError::ParentalControlBlocked, "Parental control blocked"),
	std::make_pair(EAppUpdateError::CreateProcessFailed, "Create process failed"),
	std::make_pair(EAppUpdateError::SteamClientOutOfDate, "Steam client out of date"),
	std::make_pair(EAppUpdateError::AllowedPlaytimeExceeded, "Allowed playtime exceeded"),
	std::make_pair(EAppUpdateError::CorruptFileSignature, "Corrupt file signature"),
	std::make_pair(EAppUpdateError::MissingGameFiles, "Missing game files"),
	std::make_pair(EAppUpdateError::CompatToolFailed, "Compat tool failed"),
	std::make_pair(EAppUpdateError::InstallPathRemoved, "Install path removed"),
	std::make_pair(EAppUpdateError::InvalidBackupPath, "Invalid backup path"),
	std::make_pair(EAppUpdateError::InvalidPasscode, "Invalid Passcode"),
	std::make_pair(EAppUpdateError::SelfUpdating, "Self updating"),
	std::make_pair(EAppUpdateError::AllowedPlaytimeExceeded, "Allowed playtime exceeded"),
	std::make_pair(EAppUpdateError::BlockedArguments, "Blocked arguments"),
};

const char* EAppUpdateError_ToString(const EAppUpdateError error)
{
	if (EAppUpdateErrorStrings.contains(error))
	{
		return EAppUpdateErrorStrings.at(error);
	}

	return "Unknown";
}

const std::unordered_map<EAppUpdateProgressType, const char*> EAppUpdateProgressTypeStrings
{
	std::make_pair(EAppUpdateProgressType::VerifyingInstalled, "Verifying Installed"),
	std::make_pair(EAppUpdateProgressType::Preallocating, "Preallocating"),
	std::make_pair(EAppUpdateProgressType::Downloading, "Downloading"),
	std::make_pair(EAppUpdateProgressType::Staging, "Staging"),
	std::make_pair(EAppUpdateProgressType::VerifyingStaged, "Verifying Staged"),
	std::make_pair(EAppUpdateProgressType::Copying, "Copying"),
	std::make_pair(EAppUpdateProgressType::Committing, "Committing"),
};

const char* EAppUpdateProgressType_ToString(const EAppUpdateProgressType type)
{
	if (EAppUpdateProgressTypeStrings.contains(type))
	{
		return EAppUpdateProgressTypeStrings.at(type);
	}

	return "Unknown";
}

const std::unordered_map<EAppUpdateState, const char*> EAppUpdateStateStrings
{
	std::make_pair(EAppUpdateState::RunningUpdate, "Running Update"),
	std::make_pair(EAppUpdateState::Reconfiguring, "Reconfiguring"),
	std::make_pair(EAppUpdateState::VerifyingInstalled, "Verifying Installed"),
	std::make_pair(EAppUpdateState::Preallocating, "Preallocating"),
	std::make_pair(EAppUpdateState::Downloading, "Downloading"),
	std::make_pair(EAppUpdateState::Staging, "Staging"),
	std::make_pair(EAppUpdateState::VerifyingStaged, "Verifying Staged"),
	std::make_pair(EAppUpdateState::Committing, "Committing"),
	std::make_pair(EAppUpdateState::RunningScript, "Running Script"),
	std::make_pair(EAppUpdateState::Stopping, "Stopping"),
};
