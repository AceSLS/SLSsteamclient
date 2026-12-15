#pragma once

#include <cstdint>
#include <map>


#define SDK_Class class __attribute__((packed))
#define SDK_Struct struct __attribute__((packed))

constexpr const char* CLIENT_ENGINE_INTERFACE_VERSION = "CLIENTENGINE_INTERFACE_VERSION005";
constexpr uint32_t ACCOUNT_TYPE = 1; //Global

constexpr uint32_t MAX_PATH_SIZE = 4096; //Spitballed
constexpr uint32_t MAX_FRIENDS_NUM = 2048; //Spitballed

typedef uint32_t steamsize_t;
typedef uint32_t timestamp_t;

typedef uint32_t HSteamPipe;
typedef uint32_t HSteamUser;
typedef uint64_t HAPICall;

typedef uint32_t AppId_t;
typedef uint64_t GameId_t;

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
	AppConfigChanged = 0x136103,
	AppAutoUpdateBehaviorChanged = 0x136100,
	DownloadScheduleChanged = 0x1360f9,
	LicensesUpdated = 0x7d,
	AppEventStateChange = 0x1360f6,
	GetTicketForWebApiResponse = 0xa8,
	GetAuthSessionTicketResponse = 0xa3,
	SSAAgreeStateChanged = 0xf90b9,
	BroadcastUploadStatus = 0x1339f1,
	BroadcastThumbnailUploadStop = 0x1339fa,
	BroadcastUploadConfig = 0x1339f2,
	BroadcastChatMessage = 0x1339f0,
	BroadcastRequestThumbnail = 0x1339f9,
	DRMDataResponse = 0xf9079,
	GameStatsSessionIssued = 0x7d1,
	GameStatsSessionClosed = 0x7d2,
	HTTPRequestHeadersReceived = 0x836,
	HTTPRequestDataReceived = 0x837,
	SteamInventoryResultReady = 0x125c,
	SteamInventoryFullUpdate = 0x125d,
	AppOwnershipTicketReceived = 0xf907c,
	LaunchGameMsgReceived = 0xfdeb0,
	VanityURLChangedNotification = 0xf90a1,
	FriendPublishedStatusUpdate = 0xf909d,
	FriendsGroupMemberRemoved = 0xf697e,
	FriendsGroupMemberAdded = 0xf697d,
	FriendsGroupDeleted = 0xf697b,
	UpdateOfflineMessageNotification = 0xf909e,
	UpdateCommentNotification = 0xf909c,
	UpdateItemAnnouncement = 0xf909a,
	ValidateAuthTicketResponse = 0x8f,
	FriendChatMsg = 0xf6955,
	GuestPassRedeemed = 0xf9072,
	FriendMessageHistoryChatLog = 0xf909f,
	ClanInfoChanged = 0xf6963,
	LobbyInvite = 0x1f7,
	ChatRoomInvite = 0xf6957,
	FriendsGroupCreated = 0xf697a,
	PlayerNicknameChanged = 0xf6980,
	FriendsGroupRenamed = 0xf697c,
	FriendRichPresenceUpdate = 0x150,
	CheckAppBetaPasswordResponse = 0x136104,
	FriendIgnored = 0xf696e,
	GuestPassAcked = 0xf9071,
	ChatRoomCreate = 0xf695f,
	ChatRoomActionResult = 0xf6961,
	ChatRoomMsg = 0xf695a,
	ReceivedClientLogUploadRequest = 0xfdea9,
	ChatRoomClosing = 0xf695c,
	ChatRoomInfoChanged = 0xf6965,
	ClientAppNewsItemUpdate = 0xf906b,
	ClientSteamNewsClientUpdate = 0xf906d,
	ClientSteamNewsItemUpdate = 0xf906c,
	SystemIM = 0xf9061,
	UpdateGuestPasses = 0xf9073,
	UpdateUserNotification = 0xf90a7,
	ClanEventReceived = 0xf6952,
	CompletedClientLogUploadRequest = 0xfdeaa,
	ResumeSuspendedGamesProgress = 0xf90b3,
	PrepareForSuspendProgress = 0xf90b2,
	PurchaseLineItemReceived = 0x138805,
	PurchaseResponse = 0x138804,
	GetTwoFactorDetailsResponse = 0xf90b1,
	GetSteamGuardDetailsResponse = 0xf90a2,
	AccountInformationUpdated = 0xf906f,
	IPCountry = 0x2bd,
	ChatRoomEnter = 0xf6958,
	StopPlayingBorrowedApp = 0xf9089,
	MicroTxnAuthRequestCallback = 0xf908b,
	PostLogonState = 0xf90b7,
	RemoteStorageAppSyncProgress = 0x1312d3,
	RemoteStorageAppSyncedServer = 0x1312d2,
	RemoteStorageAppSyncedClient = 0x1312d1,
	RemoteStorageAppSyncStatusCheck = 0x1312d5,
	RemoteStorageConflictResolution = 0x1312d6,
	RemoteStorageAppInfoLoaded = 0x1312d4,
	RemoteStorage_AppPlatformOverrideBackupComplete = 0x1312e1,
	RemoteStorage_AppPlatformOverrideRestoreComplete = 0x1312e2,
	DownloadFromDFSResponse = 0xf9084,
	DRMDataRequest = 0xf9078,
	DlcInstalled = 0x3ed,
	SocketStatusCallback = 0x4b1,
	ClientNetworking_RequestSDRPingLocation = 0x124f82,
	ActiveBeaconsUpdated = 0x14ba,
	AvailableBeaconLocationsUpdated = 0x14b9,
	SharedConnectionMessageReady = 0x11b341,
	StreamingClientSettingsChanged = 0x10c92d,
	TimedTrialStatus = 0x406,
	EndGamePhase = 0x14997f,
	TimelineEndRangeEvent = 0x149978,
	TimelineRemoveEvent = 0x149979,
	SetGamePhaseID = 0x149980,
	SetGamePhaseAttribute = 0x149984,
	SetTimelineGameMode = 0x149973,
	SetTimelineTooltip = 0x149971,
	AddTimelineEvent = 0x149972,
	ToggleVideoRecording = 0x149975,
	TakeInstantClip = 0x149985,
	StartGamePhase = 0x14997c,
	ClientDoesEventRecordingExist = 0x149982,
	ClientDoesGamePhaseRecordingExist = 0x149983,
	UpdateTimelineRichPresence = 0x149974,
	TimelineStartRangeEvent = 0x149976,
	TimelineUpdateRangeEvent = 0x149977,
	AddGamePhaseTag = 0x149981,
	DownloadItemResult = 0xd4e,
	ItemInstalled = 0xd4d,
	SteamUnifiedMessagesSendMethodResult = 0x9c5,
	BroadcastMicrophoneStatus = 0x1339f6,
	BroadcastRecorderError = 0x1339f4,
	BroadcastInvitedToView = 0x1339ec,
	BroadcastChannelLive = 0x1339ff,
	ViewerNeedsApproval = 0x1339e9,
	BroadcastWebRTCAnswerReady = 0x1339fd,
	UnlockH264Result = 0x1339f3,
	BroadcastStatus = 0x1339ef,
	BroadcastSettingsLoaded = 0x1339ed,
	BroadcastUploadStop = 0x11fd,
	BroadcastUploadsDisabled = 0x1339f5,
	BroadcastWebRTCAddCandidate = 0x1339fe,
	ViewerApprovalResult = 0x1339ea,
	EndBroadcastSessionResult = 0x1339e2,
	GetVideoURLResult = 0x1203,
	GetOPFSettingsResult = 0x1210,
	WatchBroadcastResult = 0x1339e6,
	InviteToBroadcastResult = 0x1339e7,
	BroadcastWebRTCStop = 0x1339fc,
	BeginBroadcastSessionResult = 0x1339e1,
	BroadcastUploadStart = 0x11fc,
	BroadcastWebRTCStart = 0x1339fb,
	BroadcastCantStart = 0x1339f7,
	BroadcastShowFirstTimeDlg = 0x1339ee,
	BroadcastViewerState = 0x1339e8,
	SteamServersConnectionAttemptThottled = 0xf90ca,
	SteamServerConnectFailure = 0x66,
	BeginLogonRetry = 0xf9064,
	SteamServersDisconnected = 0x67,
	SteamServersConnected = 0x65,
	SteamServersConnectedPreAuthentication = 0xf90c6,
	LegacyCDKeyRegistered = 0xf906e,
	GSPolicyResponse = 115,
	ClientGameServerDeny = 113,
	CompatManagerToolRegistered = 0x122872,
	AppInfoChanged = 0x1360f1,
	SteamConfigStoreChanged = 0xfde8b,
	GSClientApprove = 0xc9,
	ComputeNewPlayerCompatibilityResult = 0xd3,
	GSClientDeny = 0xca,
	GSClientKick = 0xcb,
	GSClientGroupStatus = 0xd0,
	GSGameplayStats = 0xcf,
	GSClientSteam2Accept = 0xcd,
	GSClientSteam2Deny = 0xcc,
	GSClientAchievementStatus = 0xce,
	GameConnectedChatJoin = 0x153,
	GameConnectedChatLeave = 0x154,
	GameConnectedClanChatMsg = 0x152,
	GameConnectedFriendChatMsg = 0x157,
	ClientMusicHasEnabled = 0x10a1ee,
	PlaybackStatusHasChanged = 0xfa1,
	CurrentQueueEntrySecondsElapsedChanged = 0x10a1da,
	PlayingRepeatStatusHasChanged = 0x10a1f9,
	PlayingShuffledHasChanged = 0x10a1d6,
	CurrentQueueEntryHasChanged = 0x10a1d8,
	QueueEntriesHaveChanged = 0x10a1d7,
	VolumeHasChanged = 0xfa2,
	QueueEntryWillBeDeletedUnexpected = 0x10a1e1,
	QueueHasEnded = 0x10a1d9,
	RemotePlayInviteResult = 0x10c8fc,
	RemoteDeviceAuthorizationCancelled = 0x10c8f4,
	RemoteDevicePairingPINChanged = 0x10c910,
	RemoteDeviceSpectatePermissionRequested = 0x10c92e,
	RemoteDeviceSpectatePermissionCanceled = 0x10c92f,
	RemoteDeviceAuthorizationRequested = 0x10c8f3,
	SteamRemotePlaySessionAvatarLoaded = 0x1648,
	GameOverlayActivateRequested = 0xf6951,
	RemoteClientVRStreamingInvitation = 0x10c912,
	RemoteClientLaunchFailed = 0x10c907,
	RemoteClientStreamLifetime = 0x10c8e8,
	StreamClientResult = 0x13af13,
	StreamClientRaiseWindow = 0x13af11,
	StreamClientSetControllerInputPaused = 0x13af15,
	StreamClientConfigUpdated = 0x13af14,
	StreamClientDisplayHDRInfoChanged = 0x13af18,
	StreamClientControllerMessageQueuedForRemote = 0x13af16,
	StreamClientControllerMessageQueuedForLocal = 0x13af17,
	StreamClientShutdown = 0x13af12,
	ProcessShaderCacheResult = 0x11da51,
	SiteLicenseSeatCheckout = 0xf90b6,
	OnSiteLicenseProviderAuth = 0xf90d2,
	SiteLicenseAssocationApproval = 0xf90d4,
	ShutdownLauncher = 0xfde91,
	UserSubscribedItemsListChanged = 0xd5a,
	RemoteStoragePublishedFileUnsubscribed = 0x52a,
	RemoteStoragePublishedFileSubscribed = 0x529,
	OverlaySettingsChanged = 0xf90c8,
	OverlayState = 0xf90c7,
	NotifyAsyncNotificationsRequested = 0xf90ac,
	BigPictureStreamRestarting = 0xa2c,
	BigPictureStreamingResult = 0xa29,
	StopStreamingRequest = 0xa2a,
	SiteLicenseAvailableSeats = 0xf90ba,
	PlayingSessionChanged = 0xf90ad,
	WebAuthRequestCallback = 0xf908a,
	GameProcessListChange = 0xf90cd,
	AppProofOfPurchaseKeyResponse_Legacy = 1270013,
	AppProofOfPurchaseKeyResponse = 1021,
	BigPictureStreamingDone = 0xa2b,
	StartBigPictureForStreaming = 0xf90bc,
	StartStreamingUI = 0xf90a4,
	StopStreamingUI = 0xf90a5,
	StopBigPictureForStreaming = 0xf90bd,
	ParentalLockChangeBegin = 0x1053b1,
	ParentalLockChanged = 0x1053b2,
	ParentalLockChangeAttemptComplete = 0x1053b3,
	SteamParentalSettingsChanged = 0x1389,
	ParentalWebTokenChanged = 0x1053b4,
	NewSteamAnnouncementStateChange = 0xf90bb,
	ExecuteSteamURL = 0xf90cf,
	ParentalSetComplete = 0x1053b5,
	AppLicensesChanged = 0xf90be,
	FamilyGroupRunningApp = 0xf9087,
	SteamShutdown = 0x2c0,
	ParentalPlaytimeExhausted = 0x1053b7,
	DurationControl = 0xa7,
	ParentalPlaytimeWarning = 0x1053b6,
	WalletBalanceUpdated = 0xf9090,
	AppLastPlayedTimeChanged = 0xf90a6,
	AppMinutesPlayedDataNotice = 0xf908e,
	GroupChatMessageNotification = 0x1710,
	RequestAccountLinkInfo = 0xf90b8,
	ServiceRepairRequest = 0xf90c2,
	MicroTxnAuthDismissCallback = 0xf908c,
	OfflineLogonTicketReceived = 0xf90a9,
	CommunityPreferencesUpdated = 0xf90c3,
	FamilyGroupChanged = 0xf9088,
	AppLifetimeNotice = 0xf907e,
	LogOnCredentialsChanged = 0xf9074,
	LoginInformationChanged = 0xf9097,
	TradeStartSession = 0xf6977,
	TradeInviteCanceled = 0xf6978,
	RichInviteReceived = 0xf6973,
	GameServerChangeRequested = 0x14c,
	GameOverlayActivated = 0x14b,
	NotifyChatRoomVoiceStateChanged = 0xf696b,
	NotifyRequestResume = 0xf696a,
	NotifyHangup = 0xf6969,
	NotifyIncomingCall = 0xf6968,
	OpenInviteToTradeDialog = 0xf6985,
	OpenChatDialog = 0xf6960,
	OpenFriendsDialog = 0xf6988,
	VoiceInputDeviceChanged = 0xf696f,
	VoiceCallInitiated = 0xf696d,
	ShowChatRoomGroupInvite = 0xf6984,
	OpenChatRoomGroupDialog = 0xf6982,
	ChatRoomDlgUIChange = 0xf696c,
	UnreadChatMessagesChanged = 0x15c,
	FriendsMenuChange = 0xf6974,
	PersonaStateChange = 0x130,
	ChatRoomDlgSerialized = 0xf6962,
	ChatMemberInfoChanged = 0xf6964,
	ChatRoomSpeakChanged = 0xf6967,
	GameUsingVoice = 0xf6979,
	VoiceMutingHotKeyStateChanged = 0xf6987,
	VoiceEnabledStateChanged = 0xf6970,
	OverlayBrowserProtocolNavigation = 0x15d,
	OverlayBrowserProtocolRegistration = 0xf698a,
	ChatRoomDlgClose = 0xf695b,
	EmoticonListChanged = 0xf6981,
	LobbyChatMsg = 0x1fb,
	UserRequestingFriendship = 0xf6954,
	UserFriendRequestRollup = 0xf6989,
	AvatarImageLoaded = 0x14e,
	ChatMemberStateChange = 0xf6959,
	ChatRoomBanning = 0xf695e,
	LobbyChatUpdate = 0x1fa,
	ChatRoomKicking = 0xf695d,
	LobbyKicked = 0x200,
	EquippedProfileItemsChanged = 0x15e,
	FriendsWhoPlayGameUpdate = 0xf6971,
	CommunityItemDownload = 0xf698b,
	EquippedProfileItems = 0x15f,
	SetPersonaStateInternal = 0xfde9b,
	MultiplayerSessionShareURLChanged = 0xf698c,
	GameNotificationRemoved = 0x116522,
	GameNotification = 0x116523,
	FavoritesListChangedOld = 0x1f5,
	FavoritesListChanged = 0x1f6,
	LobbyMatchList = 0x1fe,
	LobbyDataUpdate = 0x1f9,
	RequestFriendsLobbiesResponse = 0x12ebce,
	LobbyEnter = 0x1f8,
	LobbyCreated = 0x201,
	RemoteStoragePublishedFileDeleted = 0x52b,
	RemoteStorage_SteamCloudEnableStateChange = 0x1312e3,
	RemoteStorage_AppCloudStateChanged = 0x1312e0,
	RemoteStorageUpdatePublishedFileResult = 0x524,
	RemoteStoragePublishFileResult = 0x51d,
	ScreenshotUploadProgress = 0x100591,
	ScreenshotStarted = 0x100597,
	ScreenshotTriggered = 0x100596,
	ScreenshotWritten = 0x100592,
	ScreenshotDeleted = 0x100595,
	ScreenshotUploaded = 0x100593,
	ShortcutChanged = 0x111701,
	ShortcutsLoaded = 0x111703,
	ShortcutRemoved = 0x111702,
	UserAchievementProgressChanged = 0x147261,
	UserAchievementStored = 0x44f,
	UserAchievementIconFetched = 0x455,
	UserStatsSchemaChanged = 0x147262,
	GSStatsReceived = 1800,
	UserStatsReceived = 1101,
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

	SDK_Struct SteamId_t
	{
		uint32_t accountId;		//0x0
		uint8_t accountType;	//0x4 - Maybe universe?
		uint8_t __pad0x5[0x2];	//0x5
		uint8_t universe;		//0x7 - Maybe accountType?
	}; //0x8
	
	union
	{
		SteamId_t steamId;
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

SDK_Struct StopPlayingBorrowedApp_t
{
	AppId_t appId;			//0x0
	CSteamId owner;			//0x4
	int32_t secondsLeft;	//0xC
	char ownerName[0x41];	//0x10
};	//0x54

SDK_Struct WebAuthRequestCallback_t
{
	bool success;
	char token[0x400];
};
