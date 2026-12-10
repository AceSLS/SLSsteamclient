#pragma once

#include "CSteamClient.hpp"
#include "IClientAppManagerMap.hpp"
#include "IClientAppsMap.hpp"
#include "IClientConfigStoreMap.hpp"
#include "IClientFriendsMap.hpp"
#include "IClientMatchmakingMap.hpp"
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

	extern CreateInterface_t CreateInterface;
	extern FreeLastCallback_t FreeLastCallback;
	extern GetCallback_t GetCallback;

	extern CSteamClient* client;

	extern HSteamPipe hPipe;
	extern HSteamUser hUser;

	extern IClientAppManagerMap* appMan;
	extern IClientAppsMap* apps;
	extern IClientCompatMap* compat;
	extern IClientConfigStoreMap* config;
	extern IClientFriendsMap* friends;
	extern IClientMatchmakingMap* matchmaking;
	extern IClientRemoteStorage* storage;
	extern IClientUserMap* user;
	extern IClientUtilsMap* utils;

	extern bool serverMode;

	bool init(const bool server);
	bool login(const char* username, const char* password);
	void processCallbacks();
	void shutdown();

	template<typename T, typename ...Args>
	bool runAsAppId(const AppId_t appId, const T& fn, Args&&... args)
	{
		if (!utils->setAppIdForCurrentPipe(appId, true))
		{
			return false;
		}

		fn(std::forward<Args>(args)...);

		utils->setAppIdForCurrentPipe(0, true);

		return true;
	}
}
