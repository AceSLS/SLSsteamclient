#pragma once

#include <cstdint>
#include <map>


#define SDK_Class class __attribute__((packed))
#define SDK_Struct struct __attribute__((packed))

constexpr const char* CLIENT_ENGINE_INTERFACE_VERSION = "CLIENTENGINE_INTERFACE_VERSION005";
constexpr uint32_t ACCOUNT_TYPE = 1; //Global

constexpr uint32_t MAX_PATH_SIZE = 4096; //Spitballed
constexpr uint32_t MAX_FRIENDS_NUM = 2048; //Spitballed

using steamsize_t = uint32_t;
using timestamp_t =uint32_t;

using HSteamPipe = uint32_t;
using HSteamUser = uint32_t;
using HAPICall = uint64_t;

using AppId_t = uint32_t;
using GameId_t = uint64_t;

enum class EAppOwnershipFlags
{
	Subscribed = 1 << 0,
	Free = 1 << 1,
	RegionRestricted = 1 << 2,
	LowViolence = 1 << 3,
	InvalidPlatform = 1 << 4,
	Borrowed = 1 << 5,
	FreeWeekend = 1 << 6,
	Retail = 1 << 7,
	Locked = 1 << 8,
	Pending = 1 << 9,
	Expired = 1 << 10,
	Permanent = 1 << 11,
	Recurring = 1 << 12,
	Canceled = 1 << 13,
	AutoGrant = 1 << 14,
	PendingGift = 1 << 15,
	SiteLicense = 1 << 18,
	LegacyFreeSub = 1 << 19,
	InvalidOSType = 1 << 20,
	TimedTrial = 1 << 21,
};
extern const std::map<EAppOwnershipFlags, const char*> EAppOwnershipFlagsStrings;

enum class ECallback : uint32_t
{
	AccountInformationUpdated = 0xf906f,
	ActiveBeaconsUpdated = 0x14ba,
	AddGamePhaseTag = 0x149981,
	AddTimelineEvent = 0x149972,
	AppAutoUpdateBehaviorChanged = 0x136100,
	AppConfigChanged = 0x136103,
	AppEventStateChange = 0x1360f6,
	AppInfoChanged = 0x1360f1,
	AppLastPlayedTimeChanged = 0xf90a6,
	AppLicensesChanged = 0xf90be,
	AppLifetimeNotice = 0xf907e,
	AppMinutesPlayedDataNotice = 0xf908e,
	AppOwnershipTicketReceived = 0xf907c,
	AppProofOfPurchaseKeyResponse = 0x3fd,
	AppProofOfPurchaseKeyResponse_Legacy = 0x1360fd,
	AvailableBeaconLocationsUpdated = 0x14b9,
	AvatarImageLoaded = 0x14e,
	BeginBroadcastSessionResult = 0x1339e1,
	BeginLogonRetry = 0xf9064,
	BigPictureStreamingDone = 0xa2b,
	BigPictureStreamingResult = 0xa29,
	BigPictureStreamRestarting = 0xa2c,
	BroadcastCantStart = 0x1339f7,
	BroadcastChannelLive = 0x1339ff,
	BroadcastChatMessage = 0x1339f0,
	BroadcastInvitedToView = 0x1339ec,
	BroadcastMicrophoneStatus = 0x1339f6,
	BroadcastRecorderError = 0x1339f4,
	BroadcastRequestThumbnail = 0x1339f9,
	BroadcastSettingsLoaded = 0x1339ed,
	BroadcastShowFirstTimeDlg = 0x1339ee,
	BroadcastStatus = 0x1339ef,
	BroadcastThumbnailUploadStop = 0x1339fa,
	BroadcastUploadConfig = 0x1339f2,
	BroadcastUploadsDisabled = 0x1339f5,
	BroadcastUploadStart = 0x11fc,
	BroadcastUploadStatus = 0x1339f1,
	BroadcastUploadStop = 0x11fd,
	BroadcastViewerState = 0x1339e8,
	BroadcastWebRTCAddCandidate = 0x1339fe,
	BroadcastWebRTCAnswerReady = 0x1339fd,
	BroadcastWebRTCStart = 0x1339fb,
	BroadcastWebRTCStop = 0x1339fc,
	ChatMemberInfoChanged = 0xf6964,
	ChatMemberStateChange = 0xf6959,
	ChatRoomActionResult = 0xf6961,
	ChatRoomBanning = 0xf695e,
	ChatRoomClosing = 0xf695c,
	ChatRoomCreate = 0xf695f,
	ChatRoomDlgClose = 0xf695b,
	ChatRoomDlgSerialized = 0xf6962,
	ChatRoomDlgUIChange = 0xf696c,
	ChatRoomEnter = 0xf6958,
	ChatRoomInfoChanged = 0xf6965,
	ChatRoomInvite = 0xf6957,
	ChatRoomKicking = 0xf695d,
	ChatRoomMsg = 0xf695a,
	ChatRoomSpeakChanged = 0xf6967,
	CheckAppBetaPasswordResponse = 0x136104,
	ClanEventReceived = 0xf6952,
	ClanInfoChanged = 0xf6963,
	ClientAppNewsItemUpdate = 0xf906b,
	ClientDoesEventRecordingExist = 0x149982,
	ClientDoesGamePhaseRecordingExist = 0x149983,
	ClientGameServerDeny = 0x71,
	ClientMusicHasEnabled = 0x10a1ee,
	ClientNetworking_RequestSDRPingLocation = 0x124f82,
	ClientSteamNewsClientUpdate = 0xf906d,
	ClientSteamNewsItemUpdate = 0xf906c,
	CommunityItemDownload = 0xf698b,
	CommunityPreferencesUpdated = 0xf90c3,
	CompatManagerToolRegistered = 0x122872,
	CompletedClientLogUploadRequest = 0xfdeaa,
	ComputeNewPlayerCompatibilityResult = 0xd3,
	CurrentQueueEntryHasChanged = 0x10a1d8,
	CurrentQueueEntrySecondsElapsedChanged = 0x10a1da,
	DlcInstalled = 0x3ed,
	DownloadFromDFSResponse = 0xf9084,
	DownloadItemResult = 0xd4e,
	DownloadScheduleChanged = 0x1360f9,
	DRMDataRequest = 0xf9078,
	DRMDataResponse = 0xf9079,
	DurationControl = 0xa7,
	EmoticonListChanged = 0xf6981,
	EndBroadcastSessionResult = 0x1339e2,
	EndGamePhase = 0x14997f,
	EquippedProfileItems = 0x15f,
	EquippedProfileItemsChanged = 0x15e,
	ExecuteSteamURL = 0xf90cf,
	FamilyGroupChanged = 0xf9088,
	FamilyGroupRunningApp = 0xf9087,
	FavoritesListChanged = 0x1f6,
	FavoritesListChangedOld = 0x1f5,
	FriendChatMsg = 0xf6955,
	FriendIgnored = 0xf696e,
	FriendMessageHistoryChatLog = 0xf909f,
	FriendPublishedStatusUpdate = 0xf909d,
	FriendRichPresenceUpdate = 0x150,
	FriendsGroupCreated = 0xf697a,
	FriendsGroupDeleted = 0xf697b,
	FriendsGroupMemberAdded = 0xf697d,
	FriendsGroupMemberRemoved = 0xf697e,
	FriendsGroupRenamed = 0xf697c,
	FriendsMenuChange = 0xf6974,
	FriendsWhoPlayGameUpdate = 0xf6971,
	GameConnectedChatJoin = 0x153,
	GameConnectedChatLeave = 0x154,
	GameConnectedClanChatMsg = 0x152,
	GameConnectedFriendChatMsg = 0x157,
	GameNotification = 0x116523,
	GameNotificationRemoved = 0x116522,
	GameOverlayActivated = 0x14b,
	GameOverlayActivateRequested = 0xf6951,
	GameProcessListChange = 0xf90cd,
	GameServerChangeRequested = 0x14c,
	GameStatsSessionClosed = 0x7d2,
	GameStatsSessionIssued = 0x7d1,
	GameUsingVoice = 0xf6979,
	GetAuthSessionTicketResponse = 0xa3,
	GetOPFSettingsResult = 0x1210,
	GetSteamGuardDetailsResponse = 0xf90a2,
	GetTicketForWebApiResponse = 0xa8,
	GetTwoFactorDetailsResponse = 0xf90b1,
	GetVideoURLResult = 0x1203,
	GroupChatMessageNotification = 0x1710,
	GSClientAchievementStatus = 0xce,
	GSClientApprove = 0xc9,
	GSClientDeny = 0xca,
	GSClientGroupStatus = 0xd0,
	GSClientKick = 0xcb,
	GSClientSteam2Accept = 0xcd,
	GSClientSteam2Deny = 0xcc,
	GSGameplayStats = 0xcf,
	GSPolicyResponse = 0x73,
	GSStatsReceived = 0x708,
	GuestPassAcked = 0xf9071,
	GuestPassRedeemed = 0xf9072,
	HTTPRequestDataReceived = 0x837,
	HTTPRequestHeadersReceived = 0x836,
	InviteToBroadcastResult = 0x1339e7,
	IPCountry = 0x2bd,
	ItemInstalled = 0xd4d,
	LaunchGameMsgReceived = 0xfdeb0,
	LegacyCDKeyRegistered = 0xf906e,
	LicensesUpdated = 0x7d,
	LobbyChatMsg = 0x1fb,
	LobbyChatUpdate = 0x1fa,
	LobbyCreated = 0x201,
	LobbyDataUpdate = 0x1f9,
	LobbyEnter = 0x1f8,
	LobbyInvite = 0x1f7,
	LobbyKicked = 0x200,
	LobbyMatchList = 0x1fe,
	LoginInformationChanged = 0xf9097,
	LogOnCredentialsChanged = 0xf9074,
	MicroTxnAuthDismissCallback = 0xf908c,
	MicroTxnAuthRequestCallback = 0xf908b,
	MultiplayerSessionShareURLChanged = 0xf698c,
	NewSteamAnnouncementStateChange = 0xf90bb,
	NotifyAsyncNotificationsRequested = 0xf90ac,
	NotifyChatRoomVoiceStateChanged = 0xf696b,
	NotifyHangup = 0xf6969,
	NotifyIncomingCall = 0xf6968,
	NotifyRequestResume = 0xf696a,
	OfflineLogonTicketReceived = 0xf90a9,
	OnSiteLicenseProviderAuth = 0xf90d2,
	OpenChatDialog = 0xf6960,
	OpenChatRoomGroupDialog = 0xf6982,
	OpenFriendsDialog = 0xf6988,
	OpenInviteToTradeDialog = 0xf6985,
	OverlayBrowserProtocolNavigation = 0x15d,
	OverlayBrowserProtocolRegistration = 0xf698a,
	OverlaySettingsChanged = 0xf90c8,
	OverlayState = 0xf90c7,
	ParentalLockChangeAttemptComplete = 0x1053b3,
	ParentalLockChangeBegin = 0x1053b1,
	ParentalLockChanged = 0x1053b2,
	ParentalPlaytimeExhausted = 0x1053b7,
	ParentalPlaytimeWarning = 0x1053b6,
	ParentalSetComplete = 0x1053b5,
	ParentalWebTokenChanged = 0x1053b4,
	PersonaStateChange = 0x130,
	PlaybackStatusHasChanged = 0xfa1,
	PlayerNicknameChanged = 0xf6980,
	PlayingRepeatStatusHasChanged = 0x10a1f9,
	PlayingSessionChanged = 0xf90ad,
	PlayingShuffledHasChanged = 0x10a1d6,
	PostLogonAppInfoPending = 0xf90d5,
	PostLogonState = 0xf90b7,
	PrepareForSuspendProgress = 0xf90b2,
	ProcessShaderCacheResult = 0x11da51,
	PurchaseLineItemReceived = 0x138805,
	PurchaseResponse = 0x138804,
	QueueEntriesHaveChanged = 0x10a1d7,
	QueueEntryWillBeDeletedUnexpected = 0x10a1e1,
	QueueHasEnded = 0x10a1d9,
	ReceivedClientLogUploadRequest = 0xfdea9,
	RemoteClientLaunchFailed = 0x10c907,
	RemoteClientStreamLifetime = 0x10c8e8,
	RemoteClientVRStreamingInvitation = 0x10c912,
	RemoteDeviceAuthorizationCancelled = 0x10c8f4,
	RemoteDeviceAuthorizationRequested = 0x10c8f3,
	RemoteDevicePairingPINChanged = 0x10c910,
	RemoteDeviceSpectatePermissionCanceled = 0x10c92f,
	RemoteDeviceSpectatePermissionRequested = 0x10c92e,
	RemotePlayInviteResult = 0x10c8fc,
	RemoteStorage_AppCloudStateChanged = 0x1312e0,
	RemoteStorageAppInfoLoaded = 0x1312d4,
	RemoteStorage_AppPlatformOverrideBackupComplete = 0x1312e1,
	RemoteStorage_AppPlatformOverrideRestoreComplete = 0x1312e2,
	RemoteStorageAppSyncedClient = 0x1312d1,
	RemoteStorageAppSyncedServer = 0x1312d2,
	RemoteStorageAppSyncProgress = 0x1312d3,
	RemoteStorageAppSyncStatusCheck = 0x1312d5,
	RemoteStorageConflictResolution = 0x1312d6,
	RemoteStoragePublishedFileDeleted = 0x52b,
	RemoteStoragePublishedFileSubscribed = 0x529,
	RemoteStoragePublishedFileUnsubscribed = 0x52a,
	RemoteStoragePublishFileResult = 0x51d,
	RemoteStorage_SteamCloudEnableStateChange = 0x1312e3,
	RemoteStorageUpdatePublishedFileResult = 0x524,
	RequestAccountLinkInfo = 0xf90b8,
	RequestFriendsLobbiesResponse = 0x12ebce,
	ResumeSuspendedGamesProgress = 0xf90b3,
	RichInviteReceived = 0xf6973,
	ScreenshotDeleted = 0x100595,
	ScreenshotStarted = 0x100597,
	ScreenshotTriggered = 0x100596,
	ScreenshotUploaded = 0x100593,
	ScreenshotUploadProgress = 0x100591,
	ScreenshotWritten = 0x100592,
	ServiceRepairRequest = 0xf90c2,
	SetGamePhaseAttribute = 0x149984,
	SetGamePhaseID = 0x149980,
	SetPersonaStateInternal = 0xfde9b,
	SetTimelineGameMode = 0x149973,
	SetTimelineTooltip = 0x149971,
	SharedConnectionMessageReady = 0x11b341,
	ShortcutChanged = 0x111701,
	ShortcutRemoved = 0x111702,
	ShortcutsLoaded = 0x111703,
	ShowChatRoomGroupInvite = 0xf6984,
	ShutdownLauncher = 0xfde91,
	SiteLicenseAssocationApproval = 0xf90d4,
	SiteLicenseAvailableSeats = 0xf90ba,
	SiteLicenseSeatCheckout = 0xf90b6,
	SocketStatusCallback = 0x4b1,
	SSAAgreeStateChanged = 0xf90b9,
	StartBigPictureForStreaming = 0xf90bc,
	StartGamePhase = 0x14997c,
	StartStreamingUI = 0xf90a4,
	SteamConfigStoreChanged = 0xfde8b,
	SteamInventoryFullUpdate = 0x125d,
	SteamInventoryResultReady = 0x125c,
	SteamParentalSettingsChanged = 0x1389,
	SteamRemotePlaySessionAvatarLoaded = 0x1648,
	SteamServerConnectFailure = 0x66,
	SteamServersConnected = 0x65,
	SteamServersConnectedPreAuthentication = 0xf90c6,
	SteamServersConnectionAttemptThottled = 0xf90ca,
	SteamServersDisconnected = 0x67,
	SteamShutdown = 0x2c0,
	SteamUnifiedMessagesSendMethodResult = 0x9c5,
	StopBigPictureForStreaming = 0xf90bd,
	StopPlayingBorrowedApp = 0xf9089,
	StopStreamingRequest = 0xa2a,
	StopStreamingUI = 0xf90a5,
	StreamClientConfigUpdated = 0x13af14,
	StreamClientControllerMessageQueuedForLocal = 0x13af17,
	StreamClientControllerMessageQueuedForRemote = 0x13af16,
	StreamClientDisplayHDRInfoChanged = 0x13af18,
	StreamClientRaiseWindow = 0x13af11,
	StreamClientResult = 0x13af13,
	StreamClientSetControllerInputPaused = 0x13af15,
	StreamClientShutdown = 0x13af12,
	StreamingClientSettingsChanged = 0x10c92d,
	SystemIM = 0xf9061,
	TakeInstantClip = 0x149985,
	TimedTrialStatus = 0x406,
	TimelineEndRangeEvent = 0x149978,
	TimelineRemoveEvent = 0x149979,
	TimelineStartRangeEvent = 0x149976,
	TimelineUpdateRangeEvent = 0x149977,
	ToggleVideoRecording = 0x149975,
	TradeInviteCanceled = 0xf6978,
	TradeStartSession = 0xf6977,
	UnlockH264Result = 0x1339f3,
	UnreadChatMessagesChanged = 0x15c,
	UpdateCommentNotification = 0xf909c,
	UpdateGuestPasses = 0xf9073,
	UpdateItemAnnouncement = 0xf909a,
	UpdateOfflineMessageNotification = 0xf909e,
	UpdateTimelineRichPresence = 0x149974,
	UpdateUserNotification = 0xf90a7,
	UserAchievementIconFetched = 0x455,
	UserAchievementProgressChanged = 0x147261,
	UserAchievementStored = 0x44f,
	UserFriendRequestRollup = 0xf6989,
	UserRequestingFriendship = 0xf6954,
	UserStatsReceived = 0x44d,
	UserStatsSchemaChanged = 0x147262,
	UserSubscribedItemsListChanged = 0xd5a,
	ValidateAuthTicketResponse = 0x8f,
	VanityURLChangedNotification = 0xf90a1,
	ViewerApprovalResult = 0x1339ea,
	ViewerNeedsApproval = 0x1339e9,
	VoiceCallInitiated = 0xf696d,
	VoiceEnabledStateChanged = 0xf6970,
	VoiceInputDeviceChanged = 0xf696f,
	VoiceMutingHotKeyStateChanged = 0xf6987,
	VolumeHasChanged = 0xfa2,
	WalletBalanceUpdated = 0xf9090,
	WatchBroadcastResult = 0x1339e6,
	WebAuthRequestCallback = 0xf908a,
};

extern const std::map<ECallback, const char*> ECallbackStrings;
const char* ECallback_ToString(const ECallback cb);

enum class EResult : uint32_t
{
	NoResult = 0,
	OK = 1,
	Failure = 2,
	NoConnection = 3,
	InvalidPassword = 5,
	LoggedInElsewhere = 6,
	InvalidProtocol = 7,
	InvalidParameter = 8,
	FileNotFound = 9,
	Busy = 10,
	InvalidState = 11,
	InvalidName = 12,
	InvalidEmail = 13,
	DuplicateName = 14,
	AccessDenied = 15,
	Timeout = 16,
	Banned = 17,
	AccountNotFound = 18,
	InvalidSteamID = 19,
	ServiceUnavailable = 20,
	NotLoggedOn = 21,
	Pending = 22,
	EncryptionFailure = 23,
	InsufficientPrivilege = 24,
	LimitExceeded = 25,
	RequestRevoked = 26,
	LicenseExpired = 27,
	AlreadyRedeemed = 28,
	DuplicatedRequest = 29,
	AlreadyOwned = 30,
	IPAddressNotFound = 31,
	PersistenceFailed = 32,
	LockingFailed = 33,
	SessionReplaced = 34,
	ConnectionFailed = 35,
	HandshakeFailed = 36,
	IOOperationFailed = 37,
	DisconnectedByRemoteHost = 38,
	ShoppingCartNotFound = 39,
	Blocked = 40,
	Ignored = 41,
	NoMatch = 42,
	AccountDisabled = 43,
	ServiceReadOnly = 44,
	AccountNotFeatured = 45,
	AdministratorOK = 46,
	ContentVersion = 47,
	TryAnotherCM = 48,
	PasswordRequiredToKickSession = 49,
	AlreadyLoggedInElsewhere = 50,
	RequestSuspendedPaused = 51,
	RequestHasBeenCanceled = 52,
	CorruptedOrUnrecoverableDataError = 53,
	NotEnoughFreeDiskSpace = 54,
	RemoteCallFailed = 55,
	PasswordIsNotSet = 56,
	ExternalAccountIsNotLinkedToASteamAccount = 57,
	PSNTicketIsInvalid = 58,
	ExternalAccountLinkedToAnotherSteamAccount = 59,
	RemoteFileConflict = 60,
	IllegalPassword = 61,
	SameAsPreviousValue = 62,
	AccountLogonDenied = 63,
	CannotUseOldPassword = 64,
	InvalidLoginAuthCode = 65,
	AccountLogonDeniedNoMailSent = 66,
	HardwareNotCapableOfIPT = 67,
	IPTInitError = 68,
	OperationFailedDueToParentalControlRestrictionsForCurrentUser = 69,
	FacebookQueryReturnedAnError = 70,
	ExpiredLoginAuthCode = 71,
	IPLoginRestrictionFailed = 72,
	AccountLockedDown = 73,
	AccountLogonDeniedVerifiedEmailRequired = 74,
	NoMatchingURL = 75,
	BadResponse = 76,
	PasswordReentryRequired = 77,
	ValueIsOutOfRange = 78,
	UnexpectedError = 79,
	FeatureDisabled = 80,
	InvalidCEGSubmission = 81,
	RestrictedDevice = 82,
	RegionLocked = 83,
	RateLimitExceeded = 84,
	AccountLogonDeniedNeedTwoFactorCode = 85,
	ItemOrEntryHasBeenDeleted = 86,
	TooManyLogonAttempts = 87,
	TwoFactorCodeMismatch = 88,
	TwoFactorActivationCodeMismatch = 89,
	AccountAssociatedWithMultiplePlayers = 90,
	NotModified = 91,
	NoMobileDeviceAvailable = 92,
	TimeIsOutOfSync = 93,
	SMSCodeFailed = 94,
	TooManyAccountsAccessThisResource = 95,
	TooManyChangesToThisAccount = 96,
	TooManyChangesToThisPhoneNumber = 97,
	YouMustRefundThisTransactionToWallet = 98,
	SendingOfAnEmailFailed = 99,
	PurchaseNotYetSettled = 100,
	NeedsCaptcha = 101,
	GameserverLoginTokenDenied = 102,
	GameserverLoginTokenOwnerDenied = 103,
	InvalidItemType = 104,
	IPAddressBanned = 105,
	GameserverLoginTokenExpired = 106,
	InsufficientFunds = 107,
	TooManyPending = 108,
	NoSiteLicensesFound = 109,
	NetworkSendExceeded = 110,
	AccountsNotFriends = 111,
	LimitedUserAccount = 112,
	CantRemoveItem = 113,
	AccountHasBeenDeleted = 114,
	AccountHasAnExistingUserCancelledLicense = 115,
	DeniedDueToCommunityCooldown = 116,
	NoLauncherSpecified = 117,
	MustAgreeToSSA = 118,
	ClientNoLongerSupported = 119,
	TheCurrentSteamRealmDoesNotMatchTheRequestedResource = 120,
	SignatureCheckFailed = 121,
	FailedToParseInput = 122,
	NoVerifiedPhoneNumber = 123,
	InsufficientBatteryCharge = 124,
	ChargerRequired = 125,
	CachedCredentialIsInvalid = 126,
	PhoneNumberIsVoiceOverIP = 127,
	TheDataBeingAccessedIsNotSupportedByThisAPI = 128,
	MaximumFamilySizeExceeded = 129,
	OfflineAppCacheInvalid = 130,
	RetryLater = 131,
};

extern const std::map<EResult, const char*> EResultStrings;
const char* EResult_ToString(const EResult result);

SDK_Class CCallback
{
public:
	HSteamUser user;
	ECallback type;
	void* callback;
	uint32_t callbackSize;
};

SDK_Class CGameId
{
public:

	union
	{
		GameId_t gameId;
		AppId_t appId;
	};

	CGameId();
	CGameId(GameId_t gameId);

private:
	//I have no clue how big this class is. It's bigger than 8 bytes though
	uint8_t __pad0x8[0x10];
};

SDK_Class CSteamId
{
public:

	constexpr CSteamId()
	{
		id64 = 0;
	}

	constexpr CSteamId(uint64_t id)
	{
		id64 = id;

		//32 bit accountId passed, fill in rest with defaults
		if (!steamId.accountType)
		{
			id64 |= 0x0110000100000000;
			//steamId.accountType = 1;
			//steamId.universe = 1;
			//steamId.__pad0x5[0] = 0;
			//steamId.__pad0x5[1] = 0x10;
		}
	}

	constexpr bool isSet() const
	{
		return accountId();
	}

	constexpr uint32_t accountId() const
	{
		return steamId.accountId;
	}

	constexpr uint32_t accountType() const
	{
		return steamId.accountType;
	}

	constexpr uint32_t universe() const
	{
		return steamId.universe;
	}

	SDK_Struct SteamId
	{
		uint32_t accountId;		//0x0
		uint8_t accountType;	//0x4 - Maybe universe?
		uint8_t __pad0x5[0x2];	//0x5
		uint8_t universe;		//0x7 - Maybe accountType?
	}; //0x8
	
	union
	{
		SteamId steamId;
		uint64_t id64;
	};
};


//Flag operators
template<typename T> requires std::is_enum_v<T>
constexpr T operator ~ (const T& lhs)
{
	return static_cast<T>(~static_cast<uint64_t>(lhs));
}

template<typename T> requires std::is_enum_v<T>
constexpr T operator | (const T& lhs, const T& rhs)
{
	return static_cast<T>(static_cast<uint64_t>(lhs) | static_cast<uint64_t>(rhs));
}

template<typename T> requires std::is_enum_v<T>
constexpr T operator & (const T& lhs, const T& rhs)
{
	return static_cast<T>(static_cast<uint64_t>(lhs) & static_cast<uint64_t>(rhs));
}

template<typename T> requires std::is_enum_v<T>
constexpr T operator ^ (const T& lhs, const T& rhs)
{
	return static_cast<T>(static_cast<uint64_t>(lhs) ^ static_cast<uint64_t>(rhs));
}

SDK_Struct StopPlayingBorrowedApp
{
	AppId_t appId;			//0x0
	CSteamId owner;			//0x4
	int32_t secondsLeft;	//0xC
	char ownerName[0x41];	//0x10
};	//0x54

SDK_Struct WebAuthRequestCallback
{
	bool success;
	char token[0x400];
};
