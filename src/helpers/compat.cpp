#include "compat.hpp"

#include "apps.hpp"
#include "keyvalues.hpp"

#include "../input.hpp"
#include "../utils.hpp"

#include <algorithm>
#include <cstdint>
#include <fstream>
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

			const auto pos = std::find_if(installed.begin(), installed.end(), [&appIdKV](const auto& app) { return app.gameId == static_cast<AppId_t>(appIdKV->i); });
			if (pos == installed.end())
			{
				continue;
			}
		}

		tools.emplace_back(tool.name, displayName->str);
	}

	auto extra = Steam::steamDir;
	extra.append("compatibilitytools.d");

	for (const auto& dir : std::filesystem::directory_iterator { extra })
	{
		auto vdf = dir.path();
		vdf.append("compatibilitytool.vdf");

		std::ifstream ifs(vdf);
		if (!ifs.is_open())
		{
			continue;
		}

		const auto content = std::string(std::istreambuf_iterator(ifs), {});

		KeyValues_t kv { };
		if (!KeyValues_t::loadFromBuffer(content, kv))
		{
			continue;
		}

		auto toolKv = kv.findKey("compat_tools");
		if (!toolKv || toolKv->children.size() < 1)
		{
			continue;
		}

		toolKv = &toolKv->children[0];

		const auto displayName = toolKv->findKey("display_name");
		tools.emplace_back(toolKv->name, displayName->str);
	}

	std::sort(tools.begin(), tools.end(), [](const auto& lhs, const auto& rhs)
	{
		const auto llhs = Utils::tolower(lhs.displayName);
		const auto lrhs = Utils::tolower(rhs.displayName);
		return llhs < lrhs;
	});

	return tools;
}
