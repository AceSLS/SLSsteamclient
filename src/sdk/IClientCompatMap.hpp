#pragma once

#include "types.hpp"

#include "../vft.hpp"


SDK_Class IClientCompatMap
{
public:

	NAMED_VFUNC(const char*, getCompatToolName(const AppId_t appId), (this, appId), VFT::IClientCompatMap_GetCompatToolName)
	NAMED_VFUNC(const char*, getDisplayName(const char* name), (this, name), VFT::IClientCompatMap_GetCompatToolDisplayName)
	NAMED_VFUNC(bool, isCompatLayerEnabled(), (this), VFT::IClientCompatMap_BIsCompatLayerEnabled)
	NAMED_VFUNC(bool, isToolEnabled(const AppId_t appId), (this, appId), VFT::IClientCompatMap_BIsCompatibilityToolEnabled)
	NAMED_VFUNC(void, specifyCompatTool(const AppId_t appId, const char* name, const char* config, const int32_t priority), (this, appId, name, config, priority), VFT::IClientCompatMap_SpecifyCompatTool)

};
