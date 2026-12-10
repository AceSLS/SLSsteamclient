#pragma once

#include "types.hpp"


class IClientMatchmakingMap
{
public:

	virtual void __unk0() = 0;
	virtual void __unk1() = 0;
	virtual void __unk2() = 0;
	virtual void __unk3() = 0;
	virtual void __unk4() = 0;
	virtual void __unk5() = 0;
	virtual void __unk6() = 0;
	virtual void __unk7() = 0;
	virtual void __unk8() = 0;
	virtual void __unk9() = 0;
	virtual void __unk10() = 0;
	virtual void __unk11() = 0;
	virtual void __unk12() = 0;
	virtual void __unk13() = 0;
	virtual void __unk14() = 0;
	virtual void __unk15() = 0;
	virtual bool inviteUserToLobby(const CSteamId lobbyId, const CSteamId steamId) = 0;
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
	virtual CSteamId getLobbyOwner(const CSteamId lobbyId) = 0;
	virtual void __unk38() = 0;
	virtual void __unk39() = 0;
	virtual void __unk40() = 0;
	virtual void __unk41() = 0;
	virtual void __unk42() = 0;
	virtual void __unk43() = 0;
	virtual void __unk44() = 0;
	virtual void __unk45() = 0;
	virtual void __unk46() = 0;
};
