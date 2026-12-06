#pragma once

#include "../common/emu_constants.h"

namespace GuildBanners {

constexpr bool IsCarriedSupplySlot(int16 slot)
{
	// Server bag slots are numbered above bank slots. The cursor's visible item
	// is a possession, while the cursor bag range is also used for queued items.
	return (slot >= EQ::invslot::POSSESSIONS_BEGIN && slot <= EQ::invslot::POSSESSIONS_END) ||
		(slot >= EQ::invbag::GENERAL_BAGS_BEGIN && slot <= EQ::invbag::GENERAL_BAGS_END);
}

} // namespace GuildBanners
