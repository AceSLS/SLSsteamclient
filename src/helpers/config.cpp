#include "config.hpp"

#include <sstream>


std::vector<ConfigStoreSetting_t> Config::getSettings(const EConfigStore store, const std::string key)
{
	const auto num = Steam::config->getSubKeyCount(store, key.c_str());
	auto settings = std::vector<ConfigStoreSetting_t>();

	if (!num)
	{
		settings.emplace_back(key, Steam::config->getString(store, key.c_str(), ""));
		return settings;
	}

	for (auto i = 0u; i < num; i++)
	{
		const auto name = Steam::config->getSubKeyName(store, key.c_str(), i);

		auto keySS = std::ostringstream();
		keySS << key << "\\" << name;
		const auto key = keySS.str();

		const auto childs = getSettings(store, key.c_str());
		for (const auto& child : childs)
		{
			settings.emplace_back(child);
		}
	}

	return settings;
}
