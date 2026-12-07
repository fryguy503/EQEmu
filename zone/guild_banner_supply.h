#pragma once

#include "../common/emu_constants.h"
#include "../common/guild_banner.h"

#include <algorithm>

namespace GuildBanners {

constexpr bool IsCarriedSupplySlot(int16 slot)
{
	// Server bag slots are numbered above bank slots. The cursor's visible item
	// is a possession, while the cursor bag range is also used for queued items.
	return (slot >= EQ::invslot::POSSESSIONS_BEGIN && slot <= EQ::invslot::POSSESSIONS_END) ||
		(slot >= EQ::invbag::GENERAL_BAGS_BEGIN && slot <= EQ::invbag::GENERAL_BAGS_END);
}

template <typename PlanSupplies>
bool PrepareKitForPlacement(GuildBanner::State& state, const GuildBanner::Type& kit, uint32 now, PlanSupplies plan_supplies)
{
	const bool basic = kit.id == GuildBanner::BasicKitID;
	if (!basic && !plan_supplies(kit)) {
		return false;
	}

	state.kit_id = kit.id;
	state.enhancement_kit_id = basic ? GuildBanner::InvalidKitID : kit.id;
	state.enhancement_expires_at = basic ? 0 : now + std::max(1u, kit.duration_seconds);
	return true;
}

} // namespace GuildBanners
