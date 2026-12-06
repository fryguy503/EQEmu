#ifndef EQEMU_ZONE_GUILD_BANNER_WIRE_H
#define EQEMU_ZONE_GUILD_BANNER_WIRE_H

#include "../common/types.h"

#include <cstddef>
#include <cstring>

namespace GuildBanners::Wire {

// RoF2's Guild Management window uses fixed-width little-endian messages.
// These layouts are also used by Hailstone's RoF2 protocol implementation.
inline constexpr std::size_t MaxOwnedKits = 32;
inline constexpr std::size_t MaxListedKits = 1023;
inline constexpr uint32 RGBMask = 0x00ffffff;
inline constexpr uint32 OpaqueAlpha = 0xff000000;

#pragma pack(push, 1)
struct OpenGuildWindowRequest {
	uint32 guild_id;
	uint32 character_id;
};

struct KitRequest {
	uint32 character_id;
	uint8 owned_only;
	uint32 owned_kit_ids[MaxOwnedKits];
	uint32 owned_count;
	uint32 category_mask;
};

struct KitListHeader {
	uint32 reserved;
	uint32 count;
	uint32 background_count;
	uint32 emblem_count;
};

struct KitListRow {
	uint32 kit_id;
	char name[128];
	uint8 available;
	uint32 description_id;
};

struct StatusRequest {
	uint32 character_id;
	uint32 guild_id;
	uint8 reserved[72];
};

struct StatusReply {
	uint32 reserved0;
	uint32 mode;
	uint32 reserved8;
	uint32 kit_id;
	uint32 description_id;
	int32 remaining_ms;
	char name[128];
	uint8 reserved152[16];
	uint32 planted_kit_id;
	uint32 background;
	uint32 emblem;
	uint32 background_color;
	uint32 emblem_color;
};

struct TokenReply {
	uint32 reserved[2];
	uint32 item_id;
	uint32 reserved12;
	char name[64];
};

struct SaveRequest {
	uint32 character_id;
	uint32 background;
	uint32 emblem;
	uint32 background_color;
	uint32 emblem_color;
	uint32 token_id;
};

struct PlantRequest {
	uint32 kit_id;
	uint8 reserved[64];
	float y;
	float x;
	float z;
	uint8 list_row;
	uint8 reapply;
	uint8 reserved82[5];
};

struct RemoveRequest {
	uint32 marker;
	uint32 guild_id;
	uint32 reserved;
};

struct AppearanceHeader {
	uint32 reserved[2];
	uint32 spawn_id;
	uint32 background;
	uint32 emblem;
	uint32 background_tint;
	uint32 emblem_tint;
};
#pragma pack(pop)

static_assert(sizeof(OpenGuildWindowRequest) == 8);
static_assert(sizeof(KitRequest) == 141);
static_assert(sizeof(KitListHeader) == 16);
static_assert(sizeof(KitListRow) == 137);
static_assert(sizeof(StatusRequest) == 80);
static_assert(sizeof(StatusReply) == 188);
static_assert(sizeof(TokenReply) == 80);
static_assert(sizeof(SaveRequest) == 24);
static_assert(sizeof(PlantRequest) == 87);
static_assert(sizeof(RemoveRequest) == 12);
static_assert(sizeof(AppearanceHeader) == 28);

template <typename Request>
bool ReadRequest(const unsigned char* payload, std::size_t size, Request& request)
{
	if (!payload || size != sizeof(Request)) {
		return false;
	}
	std::memcpy(&request, payload, sizeof(Request));
	return true;
}

} // namespace GuildBanners::Wire

#endif
