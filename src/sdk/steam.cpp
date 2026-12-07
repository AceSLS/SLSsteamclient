#include "steam.hpp"

#include "../input.hpp"
#include "../task.hpp"

#include <unistd.h>


namespace Steam
{
	CreateInterface_t CreateInterface;
	FreeLastCallback_t FreeLastCallback;
	GetCallback_t GetCallback;

	SteamService_StartThread_t SteamService_StartThread;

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
	const auto steamService = dlopen("steamservice.so", RTLD_NOW);

	if (!steamclient || !steamService)
	{
		Input::print("Failed to open steamclient.so!\n");
		return 1;
	}

	CreateInterface = reinterpret_cast<CreateInterface_t>(dlsym(steamclient, "CreateInterface"));

	FreeLastCallback = reinterpret_cast<FreeLastCallback_t>(dlsym(steamclient, "Steam_FreeLastCallback"));
	GetCallback = reinterpret_cast<GetCallback_t>(dlsym(steamclient, "Steam_BGetCallback"));

	SteamService_StartThread = reinterpret_cast<SteamService_StartThread_t>(dlsym(steamService, "SteamService_StartThread"));

	if (!CreateInterface || !FreeLastCallback || !GetCallback || !SteamService_StartThread)
	{
		Input::print("Failed to find all of steam's exports!\n");
		return false;
	}

	int createInterfaceRes = -1;
	client = reinterpret_cast<CSteamClient*>(CreateInterface(STEAMENGINE_INTERFACE, &createInterfaceRes));

	if (!client)
	{
		Input::print("Failed to CreateInterface(%s, %i)!", STEAMENGINE_INTERFACE, createInterfaceRes);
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
			Input::print("Failed to create steam pipe!\n");
			return false;
		}

		hUser = client->connectToGlobalUser(hPipe);
	}

	if (!hUser)
	{
		Input::print("Failed to create hUser!\n");
		return false;
	}

	Input::print("hPipe %u, hUser %u\n", hPipe, hUser);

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
		Input::print("Failed to set language!\n");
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

	char serviceThreadName[32];
	snprintf(serviceThreadName, sizeof(serviceThreadName), "SteamClientService_%d", gettid());

	if (!SteamService_StartThread(serviceThreadName))
	{
		printf("Failed to start steam service!\n");
		return false;
	}

	if (!user->hasCachedCredentails(username))
	{
		Input::print("No credentials cached for %s!\n", username);
		return false;
	}

	if (!user->setAccountNameForCachedCredentialLogin(username, false))
	{
		Input::print("Failed to set account name for cached credential login!\n");
		return false;
	}

	const auto loginRes = user->logOn(steamId);
	if (loginRes != ELogonResult::Success)
	{
		Input::print("Login failed (%u)!\n", loginRes);
		return false;
	}

	return true;
}

void Steam::processCallbacks()
{
	for (;;)
	{
		CCallback cb { };

		if (!Steam::GetCallback(hPipe, &cb))
		{
			break;
		}

		//Input::printf("Received callback %x\n", cb.type);
		//Input::printf("%s\n", hexdump(cb.callback, cb.callbackSize).c_str());
		
		switch (cb.type)
		{
			//case ECallback::SteamServersConnected:
			//	Input::printf("Connected to steam!\n");
			//	break;

			//case ECallback::LicensesUpdated:
			//	Input::printf("Licenses updated!\n");
			//	break;

			case ECallback::AccountInformationUpdated:
			{
				Input::print("Account info received! Logged in as %s -> %s\n", friends->getPersonaName(), EPersonaState_ToString(friends->getPersonaState()));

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
