#include "steam.hpp"

#include "../helpers/apps.hpp"
#include "../helpers/friends.hpp"

#include "../io.hpp"
#include "../task.hpp"
#include "../utils.hpp"

#include <csignal>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <unistd.h>


namespace Steam
{
	CreateInterface_t CreateInterface;
	FreeLastCallback_t FreeLastCallback;
	GetCallback_t GetCallback;
	KeyValuesSystemSteam_t KeyValuesSystemSteam;

	CSteamClient* client;
	CKeyValuesSystem* kv;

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

	std::atomic_int exit;
	bool serverMode;

	std::filesystem::path steamDir;
	std::string webAcessToken;
}

std::filesystem::path Steam::getPidFilePath()
{
	const auto home = getenv("HOME");
	if (!home)
	{
		IO::print("No HOME set!\n");
		return "";
	}

	std::ostringstream ss;
	ss << home << "/" << ".steam/steam.pid";

	return ss.str();
}

pid_t Steam::getGlobalInstancePId()
{
	pid_t pid = -1;

	const auto path = getPidFilePath();
	if (path.empty())
	{
		return pid;
	}

	std::ifstream ifstream(path);
	if (!ifstream.is_open())
	{
		return pid;
	}

	ifstream >> pid;

	return pid;
}

bool Steam::setGlobalInstancePId()
{
	const auto path = getPidFilePath();
	if (path.empty())
	{
		return false;
	}

	std::ofstream ofstream(path);
	if (!ofstream.is_open())
	{
		IO::print("Failed to open steam.pid!\n");
		return false;
	}

	const auto pid = getpid();
	ofstream << pid;

	return true;
}

bool Steam::init(const bool server)
{
	const auto dir = getenv("STEAM_DIR");

	if (!dir)
	{
		IO::print("STEAM_DIR not set! Aborting Steam::init\n");
		return false;
	}

	serverMode = server;
	steamDir = dir;
	
	const auto steamclient = dlopen("steamclient.so", RTLD_NOW);
	const auto vstdlib = dlopen("libvstdlib_s.so", RTLD_NOW);

	if (!steamclient || !vstdlib)
	{
		IO::print("Failed to open required steam libraries.so!\n");
		return false;
	}

	CreateInterface = reinterpret_cast<CreateInterface_t>(dlsym(steamclient, "CreateInterface"));

	FreeLastCallback = reinterpret_cast<FreeLastCallback_t>(dlsym(steamclient, "Steam_FreeLastCallback"));
	GetCallback = reinterpret_cast<GetCallback_t>(dlsym(steamclient, "Steam_BGetCallback"));

	KeyValuesSystemSteam = reinterpret_cast<KeyValuesSystemSteam_t>(dlsym(vstdlib, "KeyValuesSystemSteam"));

	if (!CreateInterface || !FreeLastCallback || !GetCallback || !KeyValuesSystemSteam)
	{
		IO::print("Failed to find all of steam's exports!\n");
		return false;
	}

	int createInterfaceRes = -1;
	client = reinterpret_cast<CSteamClient*>(CreateInterface(STEAMENGINE_INTERFACE, &createInterfaceRes));

	if (!client)
	{
		IO::print("Failed to CreateInterface(%s, %i)!", STEAMENGINE_INTERFACE, createInterfaceRes);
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
			IO::print("Failed to create steam pipe!\n");
			return false;
		}

		hUser = client->connectToGlobalUser(hPipe);
	}

	if (!hUser)
	{
		IO::print("Failed to create hUser!\n");
		return false;
	}

	IO::print("hPipe %u, hUser %u\n", hPipe, hUser);

	appMan = client->getAppManager(hUser, hPipe);
	apps = client->getApps(hUser, hPipe);
	compat = client->getCompat(hUser, hPipe);
	config = client->getConfigStore(hUser, hPipe);
	friends = client->getFriends(hUser, hPipe);
	matchmaking = client->getMatchmaking(hUser, hPipe);
	storage = client->getRemoteStorage(hUser, hPipe);
	user = client->getUser(hUser, hPipe);
	utils = client->getUtils(hUser, hPipe);

	kv = KeyValuesSystemSteam();

	//Set to GameServer+, otherwise persona state changes and some other things won't work
	utils->setLauncherType(ELauncherType::UnkownType);
	utils->setAppIdForCurrentPipe(0, true);

	//TODO: Add launch arg to change
	if (!user->setLanguage("english"))
	{
		IO::print("Failed to set language!\n");
		return false;
	}

	if (serverMode && !setGlobalInstancePId())
	{
		return false;
	}

	return true;
}

bool Steam::login(const char* username, const char* password)
{
	if (!serverMode)
	{
		user->requestWebAuthToken();
		return true;
	}

	if (user->hasCachedCredentails(username))
	{
		if (!user->setAccountNameForCachedCredentialLogin(username, false))
		{
			IO::print("Failed to set account name for cached credential login!\n");
			return false;
		}
	}
	else if (password)
	{
		user->setLoginInformation(username, password, true);
	}
	else
	{
		IO::print("No credentials cached for %s and no password provided!\n", username);
		return false;
	}

	const auto loginRes = user->logOn(user->getSteamId());
	if (loginRes != EResult::OK)
	{
		IO::print("Login failed %s!\n", EResult_ToString(loginRes));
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

		//IO::printf("Received callback %x\n", cb.type);
		//IO::printf("%s\n", hexdump(cb.callback, cb.callbackSize).c_str());
		
		switch (cb.type)
		{
			//case ECallback::SteamServersConnected:
			//	IO::printf("Connected to steam!\n");
			//	break;

			//case ECallback::LicensesUpdated:
			//	IO::printf("Licenses updated!\n");
			//	break;
			
			case ECallback::AppEventStateChange:
			{
				const auto aeCb = reinterpret_cast<const AppEventStateChange*>(cb.callback);

				if (!static_cast<bool>(aeCb->oldState & EAppState::FullyInstalled) && static_cast<bool>(aeCb->newState & EAppState::FullyInstalled))
				{
					IO::print("App %s installed!\n", Apps::getName(aeCb->appId).c_str());
				}
				else if (static_cast<bool>(aeCb->oldState & EAppState::FullyInstalled) && !static_cast<bool>(aeCb->newState & EAppState::FullyInstalled))
				{
					IO::print("App %s uninstalled!\n", Apps::getName(aeCb->appId).c_str());
				}
				else if (!static_cast<bool>(aeCb->oldState & EAppState::UpdateRequired) && static_cast<bool>(aeCb->newState & EAppState::UpdateRequired))
				{
					IO::print("App %s requires forced update!\n", Apps::getName(aeCb->appId).c_str());
				}
				else if (static_cast<bool>(aeCb->oldState & EAppState::UpdateRequired) && !static_cast<bool>(aeCb->newState & EAppState::UpdateRequired))
				{
					IO::print("App %s finished it's required update!\n", Apps::getName(aeCb->appId).c_str());
				}
				break;
			}
			
			case ECallback::StopPlayingBorrowedApp:
			{
				const auto spCb = reinterpret_cast<const StopPlayingBorrowedApp*>(cb.callback);

				const auto name = Apps::getName(spCb->appId);
				const auto msg = Utils::format("Stop playing %s! %i seconds left", name.c_str(), spCb->secondsLeft);

				if (serverMode)
				{
					Utils::notify("Family share", msg.c_str());
				}

				IO::print("%s\n", msg.c_str());
				break;
			}

			case ECallback::WebAuthRequestCallback:
			{
				const auto warCb = reinterpret_cast<const WebAuthRequestCallback*>(cb.callback);
				if (!warCb->success)
				{
					IO::print("Failed to get web access token!\n");
					break;
				}

				const auto prefix = std::to_string(user->getSteamId().id64) + "||";
				webAcessToken = std::string(warCb->token + prefix.size());
				//IO::print("Got web access token %s\n", webAcessToken.c_str());
				break;
			}

			default:
				break;
		}

		Friends::onCallback(cb);
		//Run tasks last, after everything else got updated
		Tasks::onCallback(cb);

		Steam::FreeLastCallback(hPipe);
	}

	Tasks::onAPICallResult();
}

void Steam::shutdown(const bool full)
{
	if (!full)
	{
		client->releaseUser(hPipe, hUser);
		client->releaseSteamPipe(hPipe);
		return;
	}

	user->logOff();
	client->releaseUser(hPipe, hUser);
	client->releaseSteamPipe(hPipe);

	const auto pid = getGlobalInstancePId();
	if (pid == -1)
	{
		IO::print("Failed to stop global instance!\n");
		return;
	}

	if (kill(pid, SIGTERM) != 0)
	{
		IO::print("Failed to kill the global steam instance! Error %s\n", std::strerror(errno));
	}
}
