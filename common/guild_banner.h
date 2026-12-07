#ifndef EQEMU_GUILD_BANNER_H
#define EQEMU_GUILD_BANNER_H

#include "eq_constants.h"
#include "types.h"
#include <limits>
#include <string>

namespace GuildBanner {

inline constexpr uint32 BasicKitID = 40778;
inline constexpr uint32 InvalidKitID = std::numeric_limits<uint32>::max();
inline constexpr uint32 RuntimeNPCTypeID = 990002;
inline constexpr float RuntimeNPCSize = 20.0f;

inline constexpr bool AllowsPlacement(uint32 zone_id)
{
	return zone_id != 0 && zone_id != Zones::POKNOWLEDGE;
}

struct Design {
	uint32 background = 0;
	uint32 emblem = 0;
	uint32 background_color = 0x00ffffff;
	uint32 emblem_color = 0x00ffffff;

	bool operator==(const Design&) const = default;
};

struct Type {
	uint32 id = 0;
	std::string name;
	uint32 description_id = 0;
	uint32 category = 0;
	uint32 material_item_id = 0;
	uint32 material_count = 0;
	uint32 dye_item_id = 0;
	uint32 dye_count = 0;
	uint32 aura_spell_id = 0;
	uint32 duration_seconds = 0;
};

struct State {
	uint32 guild_id = 0;
	uint32 kit_id = InvalidKitID;
	uint32 zone_id = 0;
	uint16 instance_id = 0;
	float x = 0.0f;
	float y = 0.0f;
	float z = 0.0f;
	float heading = 0.0f;
	uint32 expires_at = 0;
	uint32 rapid_decay_at = 0;
	uint32 enhancement_kit_id = InvalidKitID;
	uint32 enhancement_expires_at = 0;
	uint64 revision = 0;
	uint64 plant_generation = 0;
	uint32 design_changes = 0;
	Design design;

	bool IsPlanted(uint32 now) const
	{
		return AllowsPlacement(zone_id) && expires_at > now && (rapid_decay_at == 0 || rapid_decay_at > now);
	}

	bool HasEnhancement(uint32 now) const
	{
		return enhancement_kit_id != InvalidKitID && enhancement_expires_at > now;
	}
};

} // namespace GuildBanner

#endif
