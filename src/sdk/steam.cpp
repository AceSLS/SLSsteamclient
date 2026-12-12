#include "steam.hpp"

#include "../helpers/apps.hpp"

#include "../input.hpp"
#include "../task.hpp"


extern "C" __attribute__((visibility("default"))) int GetClientLauncherType()
{
	return static_cast<int>(ELauncherType::UnkownType); //Everything below GameServer messes with
}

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
	IClientCompatMap* compat;
	IClientConfigStoreMap* config;
	IClientFriendsMap* friends;
	IClientMatchmakingMap* matchmaking;
	IClientRemoteStorageMap* storage;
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
		Input::print("Failed to open steamclient.so!\n");
		return 1;
	}

	CreateInterface = reinterpret_cast<CreateInterface_t>(dlsym(steamclient, "CreateInterface"));

	FreeLastCallback = reinterpret_cast<FreeLastCallback_t>(dlsym(steamclient, "Steam_FreeLastCallback"));
	GetCallback = reinterpret_cast<GetCallback_t>(dlsym(steamclient, "Steam_BGetCallback"));

	if (!CreateInterface || !FreeLastCallback || !GetCallback)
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
	compat = client->getCompat(hUser, hPipe);
	config = client->getConfigStore(hUser, hPipe);
	friends = client->getFriends(hUser, hPipe);
	matchmaking = client->getMatchmaking(hUser, hPipe);
	storage = client->getRemoteStorage(hUser, hPipe);
	user = client->getUser(hUser, hPipe);
	utils = client->getUtils(hUser, hPipe);

	utils->setLauncherType(ELauncherType::UnkownType);
	utils->setAppIdForCurrentPipe(0, true);

	//TODO: Add launch arg to change
	if (!user->setLanguage("english"))
	{
		Input::print("Failed to set language!\n");
		return false;
	}

	return true;
}

bool Steam::login(const char* username, const char* password)
{
	if (!serverMode)
	{
		return true;
	}

	if (user->hasCachedCredentails(username))
	{
		if (!user->setAccountNameForCachedCredentialLogin(username, false))
		{
			Input::print("Failed to set account name for cached credential login!\n");
			return false;
		}
	}
	else if (password)
	{
		user->setLoginInformation(username, password, true);
	}
	else
	{
		Input::print("No credentials cached for %s and no password provided!\n", username);
		return false;
	}

	const auto loginRes = user->logOn(user->getSteamId());
	if (loginRes != EResult::OK)
	{
		Input::print("Login failed %s!\n", EResult_ToString(loginRes));
		return false;
	}

	//TODO: Handle callback
	user->getSteamGuardDetails();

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
			
			case ECallback::AppEventStateChange:
			{
				const auto aeCb = reinterpret_cast<const AppEventStateChange_t*>(cb.callback);

				if (!static_cast<bool>(aeCb->oldState & EAppState::FullyInstalled) && static_cast<bool>(aeCb->newState & EAppState::FullyInstalled))
				{
					Input::print("App %s installed!\n", Apps::getName(aeCb->appId).c_str());
				}
				else if (static_cast<bool>(aeCb->oldState & EAppState::FullyInstalled) && !static_cast<bool>(aeCb->newState & EAppState::FullyInstalled))
				{
					Input::print("App %s uninstalled!\n", Apps::getName(aeCb->appId).c_str());
				}
				else if (!static_cast<bool>(aeCb->oldState & EAppState::UpdateRequired) && static_cast<bool>(aeCb->newState & EAppState::UpdateRequired))
				{
					Input::print("App %s requires forced update!\n", Apps::getName(aeCb->appId).c_str());
				}
				else if (static_cast<bool>(aeCb->oldState & EAppState::UpdateRequired) && !static_cast<bool>(aeCb->newState & EAppState::UpdateRequired))
				{
					Input::print("App %s finished it's required update!\n", Apps::getName(aeCb->appId).c_str());
				}
				break;
			}
			case ECallback::StopPlayingBorrowedApp:
			{
				const auto spCb = reinterpret_cast<const StopPlayingBorrowedApp_t*>(cb.callback);
				const auto name = Apps::getName(spCb->appId);
				Input::print("Stop playing %s! %i seconds left\n", name.c_str(), spCb->secondsLeft);
				//TODO: Add notification triggered in server mode
				break;
			}

			default:
				break;
		}

		Tasks::onCallback(cb);

		Steam::FreeLastCallback(hPipe);
	}

	Tasks::onAPICallResult();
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
