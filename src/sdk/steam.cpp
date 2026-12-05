#include "steam.hpp"

#include "../task.hpp"

#include <cstdio>


namespace Steam
{
	CreateInterface_t CreateInterface;
	FreeLastCallback_t FreeLastCallback;
	GetCallback_t GetCallback;

	CSteamClient* client;

	HSteamPipe hPipe;
	HSteamUser hUser;

	IClientAppManagerMap* appMan;
	IClientAppsMap* apps;
	IClientFriendsMap* friends;
	IClientRemoteStorage* storage;
	IClientUserMap* user;
	IClientUtilsMap* utils;

	bool serverMode;
}

bool Steam::init(const bool server)
{
	serverMode = server;

	const auto steamclient = dlopen("steamclient.so", RTLD_NOW);

	if (!steamclient)
	{
		printf("Failed to open steamclient.so!\n");
		return 1;
	}

	CreateInterface = reinterpret_cast<CreateInterface_t>(dlsym(steamclient, "CreateInterface"));

	FreeLastCallback = reinterpret_cast<FreeLastCallback_t>(dlsym(steamclient, "Steam_FreeLastCallback"));
	GetCallback = reinterpret_cast<GetCallback_t>(dlsym(steamclient, "Steam_BGetCallback"));

	if (!CreateInterface || !FreeLastCallback || !GetCallback)
	{
		printf("Failed to find all of steam's exports!\n");
		return false;
	}

	int createInterfaceRes = -1;
	client = reinterpret_cast<CSteamClient*>(CreateInterface(STEAMENGINE_INTERFACE, &createInterfaceRes));

	if (!client)
	{
		printf("Failed to CreateInterface(%s, %i)!", STEAMENGINE_INTERFACE, createInterfaceRes);
		return false;
	}

	if (serverMode)
	{
		hUser = client->createGlobalUser(&hPipe);
	}
	else
	{
		hPipe = client->createSteamPipe();

		if (!hPipe)
		{
			printf("Failed to create steam pipe!\n");
			return false;
		}

		hUser = client->connectToGlobalUser(hPipe);
	}

	if (!hUser)
	{
		printf("Failed to create hUser!\n");
		return false;
	}

	printf("hPipe %u, hUser %u\n", hPipe, hUser);

	appMan = client->getAppManager(hUser, hPipe);
	apps = client->getApps(hUser, hPipe);
	friends = client->getFriends(hUser, hPipe);
	storage = client->getRemoteStorage(hUser, hPipe);
	user = client->getUser(hUser, hPipe);
	utils = client->getUtils(hUser, hPipe);

	user->setLauncherType(ELauncherType::ClientUI);
	utils->setAppIdForCurrentPipe(0, true);

	//TODO: Add launch arg to change
	if (!user->setLanguage("english"))
	{
		printf("Failed to set language!\n");
		return false;
	}

	return true;
}

bool Steam::login(const char *username, const CSteamId steamId)
{
	if (!serverMode)
	{
		return true;
	}

	if (!user->hasCachedCredentails(username))
	{
		printf("No credentials cached for %s!\n", username);
		return false;
	}

	if (!user->setAccountNameForCachedCredentialLogin(username, false))
	{
		printf("Failed to set account name for cached credential login!\n");
		return false;
	}

	const auto loginRes = user->logOn(steamId);
	if (loginRes != ELogonResult::Success)
	{
		printf("Login failed (%u)!\n", loginRes);
		return false;
	}

	return true;
}

void Steam::mainLoop()
{
	CCallback cb { };
	if (!Steam::GetCallback(hPipe, &cb))
	{
		return;
	}

	//printf("Received callback %x\n", cb.type);
	//printf("%s\n", hexdump(cb.callback, cb.callbackSize).c_str());
	
	switch (cb.type)
	{
		//case ECallback::SteamServersConnected:
		//	printf("Connected to steam!\n");
		//	break;

		//case ECallback::LicensesUpdated:
		//	printf("Licenses updated!\n");
		//	break;

		case ECallback::AccountInformationUpdated:
		{
			printf("Account info received! Logged in as %s -> %s\n", friends->getPersonaName(), EPersonaState_ToString(friends->getPersonaState()));

			//user->setSelfAsChatDestination(false);
			//TODO: Investigate why ClientChangeStatus never gets sent
			//friends->setPersonaState(EPersonaState::Online);

			break;
		}

		default:
			break;
	}

	Tasks::onCallback(cb);

	Steam::FreeLastCallback(hPipe);
}

void Steam::shutdown()
{
	if (serverMode)
	{
		user->logOff();
		return;
	}

	client->releaseUser(hPipe, hUser);
	client->releaseSteamPipe(hPipe);
}
