#include "IClientAppsMap.hpp"


const std::unordered_map<EAppType, const char*> EAppTypeStrings
{
	std::make_pair(EAppType::Game, "game"),
	std::make_pair(EAppType::Application, "application"),
	std::make_pair(EAppType::Tool, "tool"),
	std::make_pair(EAppType::Demo, "demo"),
	std::make_pair(EAppType::Media, "media"),
	std::make_pair(EAppType::Dlc, "dlc"),
	std::make_pair(EAppType::Guide, "guide"),
	std::make_pair(EAppType::Driver, "driver"),
	std::make_pair(EAppType::Config, "config"),
	std::make_pair(EAppType::Hardware, "hardware"),
	std::make_pair(EAppType::Franchise, "franchise"),
	std::make_pair(EAppType::Video, "video"),
	std::make_pair(EAppType::Plugin, "plugin"),
	std::make_pair(EAppType::Music, "music"),
	std::make_pair(EAppType::Series, "series"),
	std::make_pair(EAppType::Comic, "comic"),
	std::make_pair(EAppType::Beta, "beta"),
};
