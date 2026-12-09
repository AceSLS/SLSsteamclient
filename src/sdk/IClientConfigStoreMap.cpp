#include "IClientConfigStoreMap.hpp"


const std::unordered_map<EConfigStore, const char*> EConfigStoreStrings
{
	std::make_pair(EConfigStore::Invalid, "Invalid"),
	std::make_pair(EConfigStore::Install, "Install"),
	std::make_pair(EConfigStore::UserRoaming, "User Roaming"),
	std::make_pair(EConfigStore::UserLocal, "User Local"),
	std::make_pair(EConfigStore::MachineUser, "Machine User"),
	std::make_pair(EConfigStore::Max, "Max")
};

const char* EConfigStore_ToString(const EConfigStore store)
{
	if (EConfigStoreStrings.contains(store))
	{
		return EConfigStoreStrings.at(store);
	}

	return "Unknown";
}
