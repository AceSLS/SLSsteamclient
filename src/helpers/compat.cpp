#include "compat.hpp"

#include "apps.hpp"
#include "keyvalues.hpp"

#include "../input.hpp"

#include <algorithm>
#include <cstdint>
#include <string>


std::vector<CompatTool_t> Compat::getTools(const bool installedOnly)
{
	std::vector<uint8_t> appInfo;
	const auto appInfoSize = Steam::apps->getAppDataSection(STEAMPLAY_MANIFESTS_APPID, EAppInfoSection::Extended, appInfo.data(), appInfo.size(), false);
	appInfo.resize(appInfoSize);
	Steam::apps->getAppDataSection(STEAMPLAY_MANIFESTS_APPID, EAppInfoSection::Extended, appInfo.data(), appInfo.size(), false);

	std::vector<CompatTool_t> tools;

	KeyValues_t kv;
	if (!KeyValues_t::readAsBinary(appInfo.data(), kv))
	{
		Input::print("Failed to parse %s appInfo!\n", Apps::getName(STEAMPLAY_MANIFESTS_APPID).c_str());
		return tools;
	}

	const auto toolsKv = kv.findKey("compat_tools");
	if (!toolsKv)
	{
		Input::print("Failed to get compat_tools from %s!\n", Apps::getName(STEAMPLAY_MANIFESTS_APPID).c_str());
		return tools;
	}

	const auto installed = Apps::getApps(true);

	for (const auto& tool : toolsKv->children)
	{
		const auto displayName = tool.findKey("display_name");
		if (!displayName)
		{
			Input::print("Failed to get display name for %s!\n", tool.name.c_str());
			continue;
		}

		const auto appIdKV = tool.findKey("appid");
		if (installedOnly)
		{
			if (!appIdKV)
			{
				Input::print("Failed to get appId from %s!\n", tool.name.c_str());
				continue;
			}

			const auto pos = std::find_if(installed.begin(), installed.end(), [&appIdKV](const auto& app) { return app.gameId == appIdKV->i; });
			if (pos == installed.end())
			{
				continue;
			}
		}

		tools.emplace_back(tool.name, displayName->str);
	}

	return tools;
}
