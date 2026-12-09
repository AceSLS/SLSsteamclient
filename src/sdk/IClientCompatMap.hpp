#pragma once

#include "types.hpp"


class IClientCompatMap
{
public:

	virtual bool isCompatLayerEnabled() = 0;
	virtual void specifyCompatTool(const AppId_t appId, const char* name, const char* config, const int32_t priority) = 0;
	virtual void __unk2() = 0;
	virtual bool isToolEnabled(const AppId_t appId) = 0;
	virtual const char* getCompatToolName(const AppId_t appId) = 0;
	virtual void __unk5() = 0;
	virtual const char* getDisplayName(const char* name) = 0;
	virtual void __unk7() = 0;
	virtual void __unk8() = 0;
	virtual void __unk9() = 0;
	virtual void __unk10() = 0;
	virtual void __unk11() = 0;
	virtual void __unk12() = 0;
	virtual void __unk13() = 0;
	virtual void __unk14() = 0;

};
