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

inline bool RequiresKitSupplies(const GuildBanner::State& state, uint32 kit_id, uint32 now)
{
	// Every enhanced placement costs supplies, even during a running enhancement.
	(void)state;
	(void)now;
	return kit_id != GuildBanner::BasicKitID;
}

template <typename PlanSupplies>
bool PrepareKitForPlacement(GuildBanner::State& state, const GuildBanner::Type& kit, uint32 now, PlanSupplies plan_supplies)
{
	const bool requires_supplies = RequiresKitSupplies(state, kit.id, now);
	if (requires_supplies && !plan_supplies(kit)) {
		return false;
	}

	state.kit_id = kit.id;
	if (requires_supplies) {
		state.enhancement_kit_id = kit.id;
		// Keep the original deadline while the enhancement window is running.
		if (!state.HasEnhancement(now)) {
			state.enhancement_expires_at = now + std::max(1u, kit.duration_seconds);
		}
	} else {
		state.enhancement_kit_id = GuildBanner::InvalidKitID;
		state.enhancement_expires_at = 0;
	}
	return true;
}

} // namespace GuildBanners
