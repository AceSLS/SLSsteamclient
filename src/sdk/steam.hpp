#pragma once

#include "CKeyValuesSystem.hpp"
#include "CSteamClient.hpp"

#include "types.hpp"

#include <atomic>
#include <dlfcn.h>
#include <filesystem>
#include <sched.h>


namespace Steam
{
	constexpr const char* STEAMENGINE_INTERFACE = "CLIENTENGINE_INTERFACE_VERSION005";

	using CreateInterface_t = void* (*)(const char*, int*);
	using FreeLastCallback_t = void (*)(const HSteamPipe);
	using GetCallback_t = bool (*)(const HSteamPipe, void*);

	using KeyValuesSystemSteam_t = CKeyValuesSystem* (*)();

	extern CreateInterface_t CreateInterface;
	extern FreeLastCallback_t FreeLastCallback;
	extern GetCallback_t GetCallback;

	extern KeyValuesSystemSteam_t KeyValuesSystemSteam;

	extern CSteamClient* client;
	extern CKeyValuesSystem* kv;

	extern HSteamPipe hPipe;
	extern HSteamUser hUser;

	extern IClientAppManagerMap* appMan;
	extern IClientAppsMap* apps;
	extern IClientCompatMap* compat;
	extern IClientConfigStoreMap* config;
	extern IClientFriendsMap* friends;
	extern IClientMatchmakingMap* matchmaking;
	extern IClientRemoteStorageMap* storage;
	extern IClientUserMap* user;
	extern IClientUtilsMap* utils;

	//1 exit instance, 2 global shutdown
	extern std::atomic_int exit;
	extern bool serverMode;

	extern std::filesystem::path steamDir;
	extern std::string webAcessToken;

	std::filesystem::path getPidFilePath();
	pid_t getGlobalInstancePId();
	bool setGlobalInstancePId();

	bool init(const bool server);
	bool login(const char* username, const char* password);
	void processCallbacks();
	void shutdown(const bool full = false);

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
