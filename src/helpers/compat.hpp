#pragma once

#include "../sdk/sdk.hpp"

#include <string>
#include <vector>


struct CompatTool_t
{
	std::string name;
	std::string displayName;
};

namespace Compat
{
	constexpr AppId_t STEAMPLAY_MANIFESTS_APPID = 891390;

	std::vector<CompatTool_t> getTools(const bool installedOnly = true);
}
