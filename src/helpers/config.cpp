#include "config.hpp"

#include <sstream>


std::vector<std::string> Config::getSettings(const EConfigStore store, const std::string key)
{
	auto settings = std::vector<std::string>();

	const auto num = Steam::configStore->getSubKeyCount(store, key.c_str());

	for (auto i = 0u; i < num; i++)
	{
		const auto name = Steam::configStore->getSubKeyName(store, key.c_str(), i);
		auto combinedSS = std::ostringstream();
		combinedSS << key << "\\\\" << name;

		const auto combined = combinedSS.str();
		settings.emplace_back(combined);

		const auto childs = getSettings(store, combined.c_str());
		for (const auto& child : childs)
		{
			settings.emplace_back(child);
		}
	}

	return settings;
}
