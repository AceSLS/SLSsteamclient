#pragma once

#include "types.hpp"

#include <cstdint>
#include <unordered_map>


enum class ELauncherType : uint32_t
{
	Default,
	PW_Dota2,
	Nexon_Dota2,
	SteamCMD,
	PW_CSGO,
	ClientUI,
	SteamHDL,
	SteamChina,
	SingleApp,
	GameServer,
	UnkownType
};

enum class ELogonResult : uint32_t
{
	Success = 1,
	UserInOfflineMode = 3,
	InvalidCredentials = 5,
	AlreadyLoggedIn = 11
};

extern const std::unordered_map<ELogonResult, const char*> ELogonResultStrings;
const char* ELogonResult_ToString(const ELogonResult logonResult);

enum class ELogonState : uint32_t
{
	LoggedOff,
	Connecting,
	Connected,
	LoggingOn,
	LoggedOn,
	LoggingOff
};

SDK_Struct AppOwnershipTicketReceived_t
{
	const EResult result;
	const AppId_t appId;
};

SDK_Struct GameProcessListChanged_t
{
	const GameId_t gameId;
};

SDK_Class IClientUserMap
{
public:

	virtual HSteamUser getUserHandle() = 0;
	virtual ELogonResult logOn(const CSteamId steamId) = 0;
	virtual void __unk2() = 0;
	virtual void logOff() = 0;
	virtual bool loggedOn() = 0;
	virtual void __unk5() = 0;
	virtual void __unk6() = 0;
	virtual void __unk7() = 0;
	virtual void __unk8() = 0;
	virtual void __unk9() = 0;
	virtual CSteamId getSteamId() = 0;
	virtual void __unk11() = 0;
	virtual void __unk12() = 0;
	virtual void __unk13() = 0;
	virtual void __unk14() = 0;
	virtual void __unk15() = 0;
	virtual void __unk16() = 0;
	virtual void __unk17() = 0;
	virtual void __unk18() = 0;
	virtual void __unk19() = 0;
	virtual void __unk20() = 0;
	virtual void __unk21() = 0;
	virtual void __unk22() = 0;
	virtual void __unk23() = 0;
	virtual void __unk24() = 0;
	virtual void __unk25() = 0;
	virtual void __unk26() = 0;
	virtual void setSelfAsChatDestination(const bool a1) = 0;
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
	virtual void setLauncherType(const ELauncherType type) = 0;
	virtual void __unk40() = 0;
	virtual void __unk41() = 0;
	virtual void __unk42() = 0;
	virtual void __unk43() = 0;
	virtual bool setLanguage(const char* language) = 0;
	virtual void __unk45() = 0;
	virtual ELogonState getLogonState() = 0;
	virtual void __unk47() = 0;
	virtual void __unk48() = 0;
	virtual bool hasCachedCredentails(const char* username) = 0;
	virtual bool setAccountNameForCachedCredentialLogin(const char* username, const bool a2) = 0;
	virtual void __unk51() = 0;
	virtual void __unk52() = 0;
	virtual void __unk53() = 0;
	virtual void setLoginInformation(const char* username, const char* password, const bool remember) = 0;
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
	virtual bool updateAppOwnershipTicket(const AppId_t appId, const bool staleOnly) = 0;
	virtual void __unk70() = 0;
	virtual void __unk71() = 0;
	virtual void __unk72() = 0;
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
	virtual void __unk88() = 0;
	virtual void __unk89() = 0;
	virtual void __unk90() = 0;
	virtual void __unk91() = 0;
	virtual void __unk92() = 0;
	virtual void __unk93() = 0;
	virtual void __unk94() = 0;
	virtual void __unk95() = 0;
	virtual void __unk96() = 0;
	virtual void __unk97() = 0;
	virtual void __unk98() = 0;
	virtual void __unk99() = 0;
	virtual void __unk100() = 0;
	virtual void __unk101() = 0;
	virtual void __unk102() = 0;
	virtual void __unk103() = 0;
	virtual void __unk104() = 0;
	virtual void __unk105() = 0;
	virtual void __unk106() = 0;
	virtual void __unk107() = 0;
	virtual void __unk108() = 0;
	virtual void __unk109() = 0;
	virtual void __unk110() = 0;
	virtual void __unk111() = 0;
	virtual void __unk112() = 0;
	virtual void __unk113() = 0;
	virtual void __unk114() = 0;
	virtual void __unk115() = 0;
	virtual void __unk116() = 0;
	virtual void __unk117() = 0;
	virtual void __unk118() = 0;
	virtual void __unk119() = 0;
	virtual void __unk120() = 0;
	virtual void __unk121() = 0;
	virtual void __unk122() = 0;
	virtual void __unk123() = 0;
	virtual void __unk124() = 0;
	virtual void __unk125() = 0;
	virtual void __unk126() = 0;
	virtual void __unk127() = 0;
	virtual void __unk128() = 0;
	virtual void __unk129() = 0;
	virtual void __unk130() = 0;
	virtual void __unk131() = 0;
	virtual uint32_t getNumRunningGames() = 0;
	virtual CGameId getRunningGameId(const uint32_t index) = 0;
	virtual void __unk134() = 0;
	virtual void __unk135() = 0;
	virtual void __unk136() = 0;
	virtual void __unk137() = 0;
	virtual void __unk138() = 0;
	virtual void __unk139() = 0;
	virtual void __unk140() = 0;
	virtual void __unk141() = 0;
	virtual void __unk142() = 0;
	virtual void __unk143() = 0;
	virtual void __unk144() = 0;
	virtual void __unk145() = 0;
	virtual void __unk146() = 0;
	virtual void __unk147() = 0;
	virtual void __unk148() = 0;
	virtual void __unk149() = 0;
	virtual void __unk150() = 0;
	virtual void __unk151() = 0;
	virtual void __unk152() = 0;
	virtual void __unk153() = 0;
	virtual void __unk154() = 0;
	virtual void __unk155() = 0;
	virtual void __unk156() = 0;
	virtual void __unk157() = 0;
	virtual void __unk158() = 0;
	virtual void __unk159() = 0;
	virtual void __unk160() = 0;
	virtual void __unk161() = 0;
	virtual void __unk162() = 0;
	virtual void __unk163() = 0;
	virtual void __unk164() = 0;
	virtual void __unk165() = 0;
	virtual void __unk166() = 0;
	virtual void __unk167() = 0;
	virtual void __unk168() = 0;
	virtual void __unk169() = 0;
	virtual void __unk170() = 0;
	virtual void __unk171() = 0;
	virtual void __unk172() = 0;
	virtual void __unk173() = 0;
	virtual void __unk174() = 0;
	virtual void __unk175() = 0;
	virtual void __unk176() = 0;
	virtual void __unk177() = 0;
	virtual void __unk178() = 0;
	virtual void __unk179() = 0;
	virtual void __unk180() = 0;
	virtual void __unk181() = 0;
	virtual bool isSubscribed(const AppId_t appId) = 0;
	virtual steamsize_t getSubscribedApps(AppId_t* appIds, const steamsize_t appIdsSize, const bool a3) = 0;
	virtual void __unk184() = 0;
	virtual void __unk185() = 0;
	virtual void __unk186() = 0;
	virtual void __unk187() = 0;
	virtual void __unk188() = 0;
	virtual void __unk189() = 0;
	virtual void __unk190() = 0;
	virtual void __unk191() = 0;
	virtual void __unk192() = 0;
	virtual void __unk193() = 0;
	virtual void __unk194() = 0;
	virtual void __unk195() = 0;
	virtual void __unk196() = 0;
	virtual void __unk197() = 0;
	virtual void __unk198() = 0;
	virtual void __unk199() = 0;
	virtual void __unk200() = 0;
	virtual void __unk201() = 0;
	virtual void __unk202() = 0;
	virtual void __unk203() = 0;
	virtual void __unk204() = 0;
	virtual void __unk205() = 0;
	virtual void __unk206() = 0;
	virtual void __unk207() = 0;
	virtual void __unk208() = 0;
	virtual void __unk209() = 0;
	virtual void __unk210() = 0;
	virtual void __unk211() = 0;
	virtual void __unk212() = 0;
	virtual void __unk213() = 0;
	virtual void __unk214() = 0;
	virtual void __unk215() = 0;
	virtual void __unk216() = 0;
	virtual void __unk217() = 0;
	virtual void __unk218() = 0;
	virtual void __unk219() = 0;
	virtual void __unk220() = 0;
	virtual void __unk221() = 0;
	virtual void __unk222() = 0;
	virtual void __unk223() = 0;
	virtual void __unk224() = 0;
	virtual void __unk225() = 0;
	virtual void __unk226() = 0;
	virtual void __unk227() = 0;
	virtual void __unk228() = 0;
	virtual void __unk229() = 0;
	virtual void __unk230() = 0;
	virtual void __unk231() = 0;
	virtual void __unk232() = 0;
	virtual void __unk233() = 0;
	virtual void __unk234() = 0;
	virtual void __unk235() = 0;
	virtual void __unk236() = 0;
	virtual void __unk237() = 0;
	virtual void __unk238() = 0;
	virtual void __unk239() = 0;
	virtual void __unk240() = 0;
	virtual void __unk241() = 0;
	virtual void __unk242() = 0;
	virtual void __unk243() = 0;
	virtual void __unk244() = 0;
	virtual void __unk245() = 0;
	virtual void __unk246() = 0;
	virtual void __unk247() = 0;
	virtual void __unk248() = 0;
	virtual void __unk249() = 0;
	virtual void __unk250() = 0;
	virtual void __unk251() = 0;
	virtual void __unk252() = 0;
	virtual void __unk253() = 0;
	virtual void __unk254() = 0;
	virtual void __unk255() = 0;
	virtual void __unk256() = 0;
	virtual void __unk257() = 0;
	virtual void __unk258() = 0;
};

