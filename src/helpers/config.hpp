#pragma once

#include "../sdk/sdk.hpp"

#include <string>
#include <vector>


namespace Config
{
	std::vector<std::string> getSettings(const EConfigStore store, const std::string key);
}
