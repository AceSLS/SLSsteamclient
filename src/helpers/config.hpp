#pragma once

#include "../sdk/sdk.hpp"

#include <string>
#include <vector>


struct ConfigStoreSetting
{
	std::string key;
	std::string value;
};

namespace Config
{
	std::vector<ConfigStoreSetting> getSettings(const EConfigStore store, const std::string key);
}
