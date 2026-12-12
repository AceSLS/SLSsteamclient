#pragma once

#include "types.hpp"

#include "../vft.hpp"


SDK_Class IClientCompatMap
{
public:

	VFUNC(const char*, getCompatToolName(const AppId_t appId), (this, appId), VFT::IClientCompatMap_GetCompatToolName)
	VFUNC(const char*, getDisplayName(const char* name), (this, name), VFT::IClientCompatMap_GetCompatToolDisplayName)
	VFUNC(bool, isCompatLayerEnabled(), (this), VFT::IClientCompatMap_BIsCompatLayerEnabled)
	VFUNC(bool, isToolEnabled(const AppId_t appId), (this, appId), VFT::IClientCompatMap_BIsCompatibilityToolEnabled)
	VFUNC(void, specifyCompatTool(const AppId_t appId, const char* name, const char* config, const int32_t priority), (this, appId, name, config, priority), VFT::IClientCompatMap_SpecifyCompatTool)

};
