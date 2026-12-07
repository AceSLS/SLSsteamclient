#pragma once

#include <cstdint>


#define SDK_Class class __attribute__((packed))
#define SDK_Struct struct __attribute__((packed))

constexpr const char* CLIENT_ENGINE_INTERFACE_VERSION = "CLIENTENGINE_INTERFACE_VERSION005";
constexpr uint32_t ACCOUNT_TYPE = 1; //Global

typedef uint32_t steamsize_t;

typedef uint32_t HSteamPipe;
typedef uint32_t HSteamUser;
typedef uint64_t HAPICall;

typedef uint32_t AppId_t;
typedef uint64_t GameId_t;

enum class ECallback : uint32_t
{
	SteamServersConnected = 0x65, //Triggers after IClientUserMap::logOn
	LicensesUpdated = 0x7d,

	PersonaStateChange = 0x130,

	AccountInformationUpdated = 0xf906f,
	AppOwnershipTicketReceived = 0xf907c,
	GameProcessListChanged = 0xf90cd,

	RemoteStorageAppSyncedClient = 0x1312d1,	//Downloaded
	RemoteStorageAppSyncedServer = 0x1312d2		//Uploaded
};

enum EResult : uint32_t
{
	NoResult = 0x0,
	OK = 0x1,
	Failure = 0x2,
	NoConnection = 0x3,
	Unknown = 0x4,
	InvalidPassword = 0x5,
	LoggedInElsewhere = 0x6,
	InvalidProtocol = 0x7,
	InvalidParameter = 0x8,
	FileNotFound = 0x9,
	Busy = 0xa,
	InvalidState = 0xb,
	InvalidName = 0xc,
	InvalidEmail = 0xd,
	DuplicateName = 0xe,
	AccessDenied = 0xf,
	Timeout = 0x10,
	Banned = 0x11,
	AccountNotFound = 0x12,
	InvalidSteamID = 0x13,
	ServiceUnavailable = 0x14,
	NotLoggedOn = 0x15,
	Pending = 0x16,
	EncryptionFailure = 0x17,
	InsufficientPrivilege = 0x18,
	Limitexceeded = 0x19,
	Requestrevoked = 0x1a,
	Licenseexpired = 0x1b,
	AlreadyRedeemed = 0x1c,
	DuplicatedRequest = 0x1d,
	AlreadyOwned = 0x1e,
	IPAddressNotFound = 0x1f,
	PersistenceFailed = 0x20,
	LockingFailed = 0x21,
	SessionReplaced = 0x22,
	ConnectionFailed = 0x23,
	HandshakeFailed = 0x24,
	IOOperationFailed = 0x25,
	DisconnectedByRemoteHost = 0x26,
	ShoppingCartNotFound = 0x27,
	Blocked = 0x28,
	Ignored = 0x29,
	Nomatch = 0x2a,
	AccountDisabled = 0x2b,
	ServiceReadOnly = 0x2c,
	AccountNotFeatured = 0x2d,
	AdministratorOK = 0x2e,
	ContentVersion = 0x2f,
	TryanotherCM = 0x30,
	Passwordrequiredtokicksession = 0x31,
	AlreadyLoggedInElsewhere = 0x32,
	RequestsuspendedOrpaused = 0x33,
	Requesthasbeencanceled = 0x34,
	Corruptedorunrecoverabledataerror = 0x35,
	Notenoughfreediskspace = 0x36,
	Remotecallfailed = 0x37,
	Passwordisnotset = 0x38,
	ExternalAccountisnotlinkedtoaSteamaccount = 0x39,
	PSNTicketisinvalid = 0x3a,
	ExternalAccountlinkedtoanotherSteamaccount = 0x3b,
	RemoteFileConflict = 0x3c,
	Illegalpassword = 0x3d,
	Sameaspreviousvalue = 0x3e,
	AccountLogonDenied = 0x3f,
	CannotUseOldPassword = 0x40,
	InvalidLoginAuthCode = 0x41,
	AccountLogonDeniednomailsent = 0x42,
	HardwarenotcapableofIPT = 0x43,
	IPTiniterror = 0x44,
	Operationfailedduetoparentalcontrolrestrictionsforcurrentuser = 0x45,
	Facebookqueryreturnedanerror = 0x46,
	ExpiredLoginAuthCode = 0x47,
	IPLoginRestrictionFailed = 0x48,
	AccountLockedDown = 0x49,
	AccountLogonDeniedVerifiedEmailRequired = 0x4a,
	NomatchingURL = 0x4b,
	Badresponse = 0x4c,
	Passwordreentryrequired = 0x4d,
	Valueisoutofrange = 0x4e,
	Unexpectederror = 0x4f,
	FeatureDisabled = 0x50,
	InvalidCEGSubmission = 0x51,
	Restricteddevice = 0x52,
	RegionLocked = 0x53,
	RateLimitExceeded = 0x54,
	Accountlogondeniedneedtwofactorcode = 0x55,
	Itemorentryhasbeendeleted = 0x56,
	Toomanylogonattempts = 0x57,
	Twofactorcodemismatch = 0x58,
	Twofactoractivationcodemismatch = 0x59,
	Accountassociatedwithmultipleplayers = 0x5a,
	NotModified = 0x5b,
	Nomobiledeviceavailable = 0x5c,
	Timeisoutofsync = 0x5d,
	SMScodefailed = 0x5e,
	Toomanyaccountsaccessthisresource = 0x5f,
	Toomanychangestothisaccount = 0x60,
	Toomanychangestothisphonenumber = 0x61,
	Youmustrefundthistransactiontowallet = 0x62,
	Sendingofanemailfailed = 0x63,
	Purchasenotyetsettled = 0x64,
	Needscaptcha = 0x65,
	Gameserverlogintokendenied = 0x66,
	Gameserverlogintokenownerdenied = 0x67,
	Invaliditemtype = 0x68,
	IPAddressBanned = 0x69,
	Gameserverlogintokenexpired = 0x6a,
	Insufficientfunds = 0x6b,
	Toomanypending = 0x6c,
	Nositelicensesfound = 0x6d,
	Networksendexceeded = 0x6e,
	Accountsnotfriends = 0x6f,
	Limiteduseraccount = 0x70,
	Cantremoveitem = 0x71,
	Accounthasbeendeleted = 0x72,
	Accounthasanexistingusercancelledlicense = 0x73,
	Deniedduetocommunitycooldown = 0x74,
	Nolauncherspecified = 0x75,
	MustagreetoSSA = 0x76,
	Clientnolongersupported = 0x77,
	ThecurrentSteamrealmdoesnotmatchtherequestedresource = 0x78,
	Signaturecheckfailed = 0x79,
	Failedtoparseinput = 0x7a,
	Noverifiedphonenumber = 0x7b,
	Insufficientbatterycharge = 0x7c,
	Chargerrequired = 0x7d,
	Cachedcredentialisinvalid = 0x7e,
	PhonenumberisVoiceOverIP = 0x7f,
	ThedatabeingaccessedisnotsupportedbythisAPI = 0x80,
	Maximumfamilysizeexceeded = 0x81,
	OfflineAppCacheinvalid = 0x82,
	Retrylater = 0x83,
};

class CCallback
{
public:
	HSteamUser user;
	ECallback type;
	void* callback;
	uint32_t callbackSize;
};

class CGameId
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

class CSteamId
{
public:

	union
	{
		uint64_t id64;
		uint32_t accountId;
	};
};

//Flag operators
//TODO: Search for way to only allow for enums
template<typename T> constexpr T operator ~ (const T& lhs)
{
	return static_cast<T>(~static_cast<uint64_t>(lhs));
}

template<typename T> constexpr T operator | (const T& lhs, const T& rhs)
{
	return static_cast<T>(static_cast<uint64_t>(lhs) | static_cast<uint64_t>(rhs));
}

template<typename T> constexpr T operator & (const T& lhs, const T& rhs)
{
	return static_cast<T>(static_cast<uint64_t>(lhs) & static_cast<uint64_t>(rhs));
}

template<typename T> constexpr T operator ^ (const T& lhs, const T& rhs)
{
	return static_cast<T>(static_cast<uint64_t>(lhs) ^ static_cast<uint64_t>(rhs));
}
