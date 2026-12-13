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
};
