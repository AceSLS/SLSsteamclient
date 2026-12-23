#pragma once

#include "IClientAppManagerMap.hpp"
#include "IClientAppsMap.hpp"
#include "IClientCompatMap.hpp"
#include "IClientConfigStoreMap.hpp"
#include "IClientFriendsMap.hpp"
#include "IClientMatchmakingMap.hpp"
#include "IClientRemoteStorageMap.hpp"
#include "IClientUserMap.hpp"
#include "IClientUtilsMap.hpp"
#include "types.hpp"

//8: 14IClientUserMap
//13: 17IClientFriendsMap
//14: 15IClientUtilsMap
//15: 17IClientBillingMap
//16: 21IClientMatchmakingMap
//17: 14IClientAppsMap
//18: 24CSteamMatchMakingServers
//21: 19IClientUserStatsMap
//23: 20IClientNetworkingMap
//24: 23IClientRemoteStorageMap
//25: 21IClientScreenshotsMap
//27: 25IClientGameCoordinatorMap
//34: 24IClientProductBuilderMap
//35: 22IClientDepotBuilderMap
//36: 30IClientNetworkDeviceManagerMap
//37: 27IClientSystemPerfManagerMap
//38: 23IClientSystemManagerMap
//39: 27IClientSystemDockManagerMap
//40: 28IClientSystemAudioManagerMap
//41: 30IClientSystemDisplayManagerMap
//43: 20IClientAppManagerMap
//44: 21IClientConfigStoreMap
//46: 19IClientGameStatsMap
//47: 14IClientHTTPMap
//50: 15IClientAudioMap
//51: 15IClientMusicMap
//52: 25IClientUnifiedMessagesMap
//53: 16CSteamController
//54: 26IClientParentalSettingsMap
//55: 24IClientStreamLauncherMap
//56: 29IClientRemoteClientManagerMap
//57: 22IClientStreamClientMap
//58: 19IClientShortcutsMap
//59: 13IClientUGCMap
//60: 19IClientInventoryMap
//61: 12IClientVRMap
//62: 27IClientGameNotificationsMap
//63: 17CSteamHTMLSurface
//64: 18IClientTimelineMap
//65: 15IClientVideoMap
//66: 30IClientControllerSerializedMap
//67: 26IClientAppDisableUpdateMap
//69: 26IClientSharedConnectionMap
//70: 16IClientShaderMap
//71: 37IClientNetworkingSocketsSerializedMap
//72: 16IClientCompatMap
//74: 17IClientPartiesMap
//76: N25SteamNetworkingSocketsLib34CSteamNetworkingSocketsSteamClientE
//77: N25SteamNetworkingSocketsLib32CSteamNetworkingUtilsSteamClientE
//78: 35IClientNetworkingUtilsSerializedMap
//79: 20IClientRemotePlayMap
//81: N5vrapi12CVRAPISharedE

SDK_Class CSteamClient
{
public:

	virtual HSteamPipe createSteamPipe() = 0;
	virtual void releaseSteamPipe(const HSteamPipe pipe) = 0;
	virtual HSteamUser createGlobalUser(HSteamPipe* pipe) = 0;
	virtual HSteamUser connectToGlobalUser(const HSteamPipe pipe) = 0;
	virtual HSteamUser createLocalUser(HSteamPipe* pipe, const uint32_t accountType) = 0;
	virtual void __unk5() = 0;
	virtual void releaseUser(const HSteamPipe pipe, const HSteamUser user) = 0;
	virtual void __unk7() = 0;
	virtual IClientUserMap* getUser(const HSteamUser user, const HSteamPipe pipe) = 0;
	virtual void __unk9() = 0;
	virtual void __unk10() = 0;
	virtual void __unk11() = 0;
	virtual void __unk12() = 0;
	virtual IClientFriendsMap* getFriends(const HSteamUser user, const HSteamPipe pipe) = 0;
	virtual IClientUtilsMap* getUtils(const HSteamUser user, const HSteamPipe pipe) = 0;
	virtual void __unk15() = 0;
	virtual IClientMatchmakingMap* getMatchmaking(const HSteamUser user, const HSteamPipe pipe) = 0;
	virtual IClientAppsMap* getApps(const HSteamUser user, const HSteamPipe pipe) = 0;
	virtual void __unk18() = 0;
	virtual void __unk19() = 0;
	virtual void __unk20() = 0;
	virtual void __unk21() = 0;
	virtual void __unk22() = 0;
	virtual void __unk23() = 0;
	virtual IClientRemoteStorageMap* getRemoteStorage(const HSteamUser user, const HSteamPipe pipe) = 0;
	virtual void __unk25() = 0;
	virtual void __unk26() = 0;
	virtual void __unk27() = 0;
	virtual void __unk28() = 0;
	virtual void __unk29() = 0;
	virtual void __unk30() = 0;
	virtual void __unk31() = 0;
	virtual void __unk32() = 0;
	virtual void __unk33() = 0;
	virtual void __unk34() = 0;
	virtual void __unk35() = 0;
	virtual void __unk36() = 0;
	virtual void __unk37() = 0;
	virtual void __unk38() = 0;
	virtual void __unk39() = 0;
	virtual void __unk40() = 0;
	virtual void __unk41() = 0;
	virtual void __unk42() = 0;
	virtual IClientAppManagerMap* getAppManager(const HSteamUser user, const HSteamPipe pipe) = 0;
	virtual IClientConfigStoreMap* getConfigStore(const HSteamUser user, const HSteamPipe pipe) = 0;
	virtual void __unk45() = 0;
	virtual void __unk46() = 0;
	virtual void __unk47() = 0;
	virtual void __unk48() = 0;
	virtual void __unk49() = 0;
	virtual void __unk50() = 0;
	virtual void __unk51() = 0;
	virtual void __unk52() = 0;
	virtual void __unk53() = 0;
	virtual void __unk54() = 0;
	virtual void __unk55() = 0;
	virtual void __unk56() = 0;
	virtual void __unk57() = 0;
	virtual void __unk58() = 0;
	virtual void __unk59() = 0;
	virtual void __unk60() = 0;
	virtual void __unk61() = 0;
	virtual void __unk62() = 0;
	virtual void __unk63() = 0;
	virtual void __unk64() = 0;
	virtual void __unk65() = 0;
	virtual void __unk66() = 0;
	virtual void __unk67() = 0;
	virtual void __unk68() = 0;
	virtual void __unk69() = 0;
	virtual void __unk70() = 0;
	virtual void __unk71() = 0;
	virtual IClientCompatMap* getCompat(const HSteamUser user, const HSteamPipe pipe) = 0;
	virtual void __unk73() = 0;
	virtual void __unk74() = 0;
	virtual void __unk75() = 0;
	virtual void __unk76() = 0;
	virtual void __unk77() = 0;
	virtual void __unk78() = 0;
	virtual void __unk79() = 0;
	virtual void __unk80() = 0;
	virtual void __unk81() = 0;
	virtual void __unk82() = 0;
	virtual void __unk83() = 0;
	virtual void __unk84() = 0;
	virtual void __unk85() = 0;
	virtual void __unk86() = 0;
	virtual void __unk87() = 0;
};
