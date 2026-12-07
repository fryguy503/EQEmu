#include "../common/database/guild_banner_catalog.h"
#include "../common/guild_banner.h"
#include "../zone/guild_banner_supply.h"
#include "../zone/guild_banner_wire.h"

#include <array>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <string_view>

using namespace GuildBanners::Wire;

static_assert(offsetof(OpenGuildWindowRequest, character_id) == 4);
static_assert(offsetof(KitRequest, owned_kit_ids) == 5);
static_assert(offsetof(KitRequest, owned_count) == 133);
static_assert(offsetof(KitRequest, category_mask) == 137);
static_assert(offsetof(KitListRow, available) == 132);
static_assert(offsetof(KitListRow, description_id) == 133);
static_assert(offsetof(StatusReply, mode) == 4);
static_assert(offsetof(StatusReply, remaining_ms) == 20);
static_assert(offsetof(StatusReply, name) == 24);
static_assert(offsetof(StatusReply, planted_kit_id) == 168);
static_assert(offsetof(StatusReply, emblem_color) == 184);
static_assert(offsetof(TokenReply, item_id) == 8);
static_assert(offsetof(TokenReply, name) == 16);
static_assert(offsetof(PlantRequest, y) == 68);
static_assert(offsetof(PlantRequest, x) == 72);
static_assert(offsetof(PlantRequest, list_row) == 80);
static_assert(offsetof(PlantRequest, reapply) == 81);
static_assert(offsetof(AppearanceHeader, spawn_id) == 8);
static_assert(offsetof(AppearanceHeader, emblem_tint) == 24);

namespace {

void Expect(bool condition, const char* failure)
{
	if (!condition) {
		std::fputs(failure, stderr);
		std::fputc('\n', stderr);
		std::exit(EXIT_FAILURE);
	}
}

void CheckBannerLifetime()
{
	GuildBanner::State state;
	Expect(!state.IsPlanted(100), "An empty guild cannot have a planted banner");
	Expect(!state.HasEnhancement(100), "An empty guild cannot have a saved enhancement");
	state.zone_id = Zones::QEYNOS;
	state.kit_id = GuildBanner::BasicKitID;
	state.expires_at = 700;
	Expect(state.IsPlanted(699) && !state.IsPlanted(700), "A plant expires at its cutoff");
	state.rapid_decay_at = 200;
	Expect(state.IsPlanted(199) && !state.IsPlanted(200), "Empty-zone decay can end a plant earlier");
	state.enhancement_kit_id = 40300;
	state.enhancement_expires_at = 500;
	state.zone_id = 0;
	Expect(!state.IsPlanted(499) && state.HasEnhancement(499), "Removing the actor preserves an unexpired enhancement");
	Expect(!state.HasEnhancement(500), "The enhancement deadline is exclusive");
}

void CheckBannerPlacement()
{
	Expect(GuildBanner::AllowsPlacement(Zones::QEYNOS), "Ordinary zones remain eligible for banner placement");
	Expect(!GuildBanner::AllowsPlacement(Zones::POKNOWLEDGE), "Plane of Knowledge does not permit banner placement");
	GuildBanner::State state;
	state.kit_id = GuildBanner::BasicKitID;
	state.expires_at = 700;
	state.zone_id = Zones::POKNOWLEDGE;
	Expect(!state.IsPlanted(100), "An unexpired Plane of Knowledge banner is no longer treated as planted");
}

void CheckBannerSupplySlots()
{
	using GuildBanners::IsCarriedSupplySlot;
	Expect(IsCarriedSupplySlot(EQ::invslot::EQUIPMENT_BEGIN), "Existing equipment-slot behavior is preserved");
	Expect(IsCarriedSupplySlot(EQ::invslot::GENERAL_BEGIN) && IsCarriedSupplySlot(EQ::invslot::GENERAL_END),
		"Loose general inventory can supply banner costs");
	Expect(IsCarriedSupplySlot(EQ::invslot::slotCursor), "The visible cursor can supply banner costs");
	Expect(IsCarriedSupplySlot(EQ::invbag::GENERAL_BAGS_BEGIN) && IsCarriedSupplySlot(EQ::invbag::GENERAL_BAGS_END),
		"Carried bag contents are eligible even though their server slot numbers exceed the bank's");
	Expect(!IsCarriedSupplySlot(EQ::invslot::BANK_BEGIN) && !IsCarriedSupplySlot(EQ::invbag::BANK_BAGS_BEGIN) &&
		!IsCarriedSupplySlot(EQ::invslot::SHARED_BANK_BEGIN) && !IsCarriedSupplySlot(EQ::invbag::SHARED_BANK_BAGS_BEGIN),
		"Banked items cannot supply banner costs, including items inside bank bags");
	Expect(!IsCarriedSupplySlot(EQ::invbag::CURSOR_BAG_BEGIN) && !IsCarriedSupplySlot(EQ::invbag::CURSOR_BAG_END),
		"The cursor bag and queue range is excluded");
	Expect(!IsCarriedSupplySlot(EQ::invslot::TRADE_BEGIN) && !IsCarriedSupplySlot(EQ::invbag::TRADE_BAGS_BEGIN) &&
		!IsCarriedSupplySlot(EQ::invslot::WORLD_END) && !IsCarriedSupplySlot(EQ::invslot::SLOT_INVALID),
		"Trade, world container, and invalid slots are excluded");
}

void CheckEnhancedPlacementCharges()
{
	GuildBanner::State state;
	GuildBanner::Type kit;
	kit.id = 40300;
	kit.material_count = 1;
	kit.dye_count = 1;
	kit.duration_seconds = 3600;
	uint32 materials = 1;
	uint32 dyes = 1;
	const auto plant = [&](const GuildBanner::Type& banner, uint32 now) {
		if (!GuildBanners::PrepareKitForPlacement(state, banner, now, [&](const GuildBanner::Type& selected) {
			return materials >= selected.material_count && dyes >= selected.dye_count;
		})) {
			return false;
		}
		// Simulate committing the planned inventory deductions with placement.
		materials -= banner.material_count;
		dyes -= banner.dye_count;
		return true;
	};
	Expect(plant(kit, 100) && materials == 0 && dyes == 0 && state.enhancement_expires_at == 3700,
		"The first enhanced plant consumes both components and starts the timer");
	state.kit_id = GuildBanner::InvalidKitID;
	Expect(GuildBanners::RequiresKitSupplies(state, kit.id, 3699) &&
		!GuildBanners::RequiresKitSupplies(state, GuildBanner::BasicKitID, 3699),
		"The catalog requires supplies for an enhanced replant and keeps Basic available");
	Expect(!plant(kit, 3699) && state.kit_id == GuildBanner::InvalidKitID && state.enhancement_expires_at == 3700,
		"A replant without supplies fails even during a running enhancement");
	materials = dyes = 1;
	Expect(plant(kit, 3699) && materials == 0 && dyes == 0 && state.kit_id == kit.id &&
		state.enhancement_expires_at == 3700,
		"Replanting consumes both components and retains the original deadline");

	GuildBanner::Type other_kit = kit;
	++other_kit.id;
	state.kit_id = GuildBanner::InvalidKitID;
	materials = dyes = 1;
	Expect(plant(other_kit, 3699) && materials == 0 && dyes == 0 && state.enhancement_kit_id == other_kit.id &&
		state.enhancement_expires_at == 3700,
		"A different enhanced kit uses the time remaining in the running window");

	state.kit_id = GuildBanner::InvalidKitID;
	Expect(!plant(other_kit, 3700) && state.kit_id == GuildBanner::InvalidKitID && state.enhancement_expires_at == 3700,
		"At expiration a failed plant leaves the state intact");
	materials = dyes = 1;
	Expect(plant(other_kit, 3700) && materials == 0 && dyes == 0 && state.enhancement_expires_at == 7300,
		"Paying for placement after expiry starts a new timer");

	GuildBanner::Type basic;
	basic.id = GuildBanner::BasicKitID;
	Expect(GuildBanners::PrepareKitForPlacement(state, basic, 3750, [](const GuildBanner::Type&) { return false; }) &&
		state.kit_id == GuildBanner::BasicKitID && !state.HasEnhancement(3750),
		"The basic banner remains free and clears the previous enhancement");
}

void CheckBannerPackets()
{
	constexpr std::array<unsigned char, 10> data{0, 0x73, 0x56, 0x34, 0x12, 0x24, 0x68, 0xac, 0xe0, 0};
	OpenGuildWindowRequest open{};
	Expect(ReadRequest(data.data() + 1, 8, open), "The 8-byte RoF2 open request is accepted");
	Expect(open.guild_id == 0x12345673 && open.character_id == 0xe0ac6824, "Opening carries guild then character ID");
	Expect(!ReadRequest(data.data() + 1, 7, open), "A truncated banner request is rejected");
	Expect(!ReadRequest(data.data() + 1, 9, open), "A banner request with extra bytes is rejected");
	Expect(!ReadRequest(nullptr, 8, open), "A missing banner payload is rejected");
}

void CheckBannerCatalog()
{
	const std::string_view catalog = GuildBannerCatalog;
	Expect(catalog.find("(40300, 'Simple Standard of Anger I', 40300, 2, 15821, 1, 22875, 1, 44300)") != catalog.npos,
		"The first enhanced banner must keep RoF2's description and its material, dye, and aura mapping");
}

} // namespace

int main()
{
	CheckBannerLifetime();
	CheckBannerPlacement();
	CheckBannerSupplySlots();
	CheckEnhancedPlacementCharges();
	CheckBannerPackets();
	CheckBannerCatalog();
}
