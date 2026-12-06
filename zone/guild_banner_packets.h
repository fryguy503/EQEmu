#ifndef EQEMU_ZONE_GUILD_BANNER_PACKETS_H
#define EQEMU_ZONE_GUILD_BANNER_PACKETS_H

#include "../common/guild_banner.h"

#include <string_view>
#include <vector>

class Client;

namespace GuildBanners {

// Stock RoF2's gdb_background and gdb_logo textures are indexed from zero.
inline constexpr uint32 BackgroundCount = 17;
inline constexpr uint32 EmblemCount = 59;

struct CatalogEntry {
	uint32 kit_id;
	std::string name;
	uint32 description_id;
	bool available;
};

struct Status {
	uint32 kit_id = GuildBanner::InvalidKitID;
	uint32 description_id = 0;
	int32 remaining_ms = 0;
	std::string name;
	uint32 planted_kit_id = GuildBanner::InvalidKitID;
	GuildBanner::Design design;
	uint64 revision = 0;
};

struct ModificationToken {
	uint32 item_id = GuildBanner::InvalidKitID;
	std::string name;
};

void SendStatus(Client& client, bool refresh_kits = false);
void SendSpawnAppearance(Client& client, uint32 spawn_id, const GuildBanner::Design& design, std::string_view name);

} // namespace GuildBanners

#endif
