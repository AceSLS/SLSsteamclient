#include "IClientAppsMap.hpp"


const std::unordered_map<EAppInfoSection, const char*> EAppInfoSectionStrings
{
	std::make_pair(EAppInfoSection::Unknown, "Unknown"),
	std::make_pair(EAppInfoSection::All, "All"),
	std::make_pair(EAppInfoSection::Common, "Common"),
	std::make_pair(EAppInfoSection::Extended, "Extended"),
	std::make_pair(EAppInfoSection::Config, "Config"),
	std::make_pair(EAppInfoSection::Stats, "Stats"),
	std::make_pair(EAppInfoSection::Install, "Install"),
	std::make_pair(EAppInfoSection::Depots, "Depots"),
	std::make_pair(EAppInfoSection::Vac, "VAC"),
	std::make_pair(EAppInfoSection::Drm, "DRM"),
	std::make_pair(EAppInfoSection::Ufs, "UFS"),
	std::make_pair(EAppInfoSection::Ogg, "OGG"),
	std::make_pair(EAppInfoSection::Items, "Items"),
	std::make_pair(EAppInfoSection::Policies, "Policies"),
	std::make_pair(EAppInfoSection::Sysreqs, "System requirements"),
	std::make_pair(EAppInfoSection::Community, "Community"),
	std::make_pair(EAppInfoSection::Store, "Store"),
	std::make_pair(EAppInfoSection::Localization, "Localization"),
	std::make_pair(EAppInfoSection::Broadcastgamedata, "Broadcast gamedata"),
	std::make_pair(EAppInfoSection::Computed, "Computed"),
	std::make_pair(EAppInfoSection::Albummetadata, "Album metadata"),
};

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
