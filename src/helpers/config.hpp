#pragma once

#include "../sdk/sdk.hpp"

#include <string>
#include <vector>


struct ConfigStoreSetting_t
{
	std::string key;
	std::string value;
};

namespace Config
{
	std::vector<ConfigStoreSetting_t> getSettings(const EConfigStore store, const std::string key);
}
