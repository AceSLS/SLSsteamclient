#pragma once

#include "CSteamClient.hpp"
#include "IClientAppManagerMap.hpp"
#include "IClientAppsMap.hpp"
#include "IClientFriendsMap.hpp"
#include "IClientRemoteStorage.hpp"
#include "IClientUserMap.hpp"

#include "IClientUtils.hpp"
#include "types.hpp"

#include <dlfcn.h>


namespace Steam
{
	constexpr const char* STEAMENGINE_INTERFACE = "CLIENTENGINE_INTERFACE_VERSION005";

	typedef void* (*CreateInterface_t)(const char*, int*);
	typedef bool* (*FreeLastCallback_t)(const HSteamPipe);
	typedef bool* (*GetCallback_t)(const HSteamPipe, void*);
	typedef void* (*SteamService_StartThread_t)(const char*);

	extern CreateInterface_t CreateInterface;
	extern FreeLastCallback_t FreeLastCallback;
	extern GetCallback_t GetCallback;

	extern SteamService_StartThread_t SteamService_StartThread;

	extern CSteamClient* client;

	extern HSteamPipe hPipe;
	extern HSteamUser hUser;

	extern IClientAppManagerMap* appMan;
	extern IClientAppsMap* apps;
	extern IClientFriendsMap* friends;
	extern IClientRemoteStorage* storage;
	extern IClientUserMap* user;
	extern IClientUtilsMap* utils;

	extern bool serverMode;

	bool init(const bool server);
	bool login(const char* username, const CSteamId steamId);
	void processCallbacks();
	void shutdown();
}
