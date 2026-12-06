#ifndef EQEMU_FELLOWSHIP_H
#define EQEMU_FELLOWSHIP_H

#include "types.h"

#include <string>
#include <vector>

namespace EQ
{
namespace Fellowship
{
	constexpr uint32 MaxMembers = 12;

	enum class MemberRank : uint8 {
		Member = 0,
		Leader = 1
	};

	struct Fellowship {
		uint32 id = 0;
		uint32 leader_character_id = 0;
		std::string name;
		std::string motd;
		uint32 created_at = 0;
		uint32 updated_at = 0;
	};

	struct Member {
		uint32 fellowship_id = 0;
		uint32 character_id = 0;
		std::string name;
		uint8 level = 0;
		uint8 class_id = 0;
		uint32 zone_id = 0;
		uint16 instance_id = 0;
		uint8 rank = static_cast<uint8>(MemberRank::Member);
		uint32 joined_at = 0;
		uint32 last_seen = 0;
		uint32 last_join_time = 0;
		bool exp_sharing_enabled = false;
		uint64 vitality_normal = 0;
		uint64 vitality_aa = 0;
		uint64 vitality_normal_cap = 0;
		uint64 vitality_aa_cap = 0;
	};

	struct CampType {
		uint32 id = 0;
		std::string name;
		uint32 category = 0;
		uint32 create_item_id = 0;
		uint32 description_dbstr_id = 0;
		std::string description;
		bool empowered = false;
		int32 aura_spell_id = 0;
		uint32 aura_npc_type_id = 0;
		uint8 min_level = 0;
		uint8 max_level = 0;
		uint8 min_average_level = 0;
		uint8 max_average_level = 0;
		uint32 duration_seconds = 0;
		uint32 display_order = 0;
		bool enabled = true;
	};

	struct CampRequirement {
		uint32 camp_type_id = 0;
		uint32 item_id = 0;
		uint32 item_count = 0;
		bool consume = true;
	};

	struct ActiveCamp {
		uint32 fellowship_id = 0;
		uint32 camp_type_id = 0;
		uint32 zone_id = 0;
		uint16 instance_id = 0;
		float x = 0.0f;
		float y = 0.0f;
		float z = 0.0f;
		float heading = 0.0f;
		uint32 created_at = 0;
		uint32 expires_at = 0;
		uint32 rapid_decay_started_at = 0;
		uint32 rapid_decay_expires_at = 0;
		uint32 placed_by_character_id = 0;
		uint32 aura_spawn_id = 0;
		std::string location_label;
	};

}
}

#endif
