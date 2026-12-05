#pragma once

#include <cstdint>


constexpr const char* CLIENT_ENGINE_INTERFACE_VERSION = "CLIENTENGINE_INTERFACE_VERSION005";
constexpr uint32_t ACCOUNT_TYPE = 1; //Global

typedef uint32_t steamsize_t;

typedef uint32_t HSteamPipe;
typedef uint32_t HSteamUser;
typedef uint64_t HAPICall;

typedef uint32_t AppId_t;
typedef uint64_t GameId_t;

enum class EResult : uint32_t;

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
