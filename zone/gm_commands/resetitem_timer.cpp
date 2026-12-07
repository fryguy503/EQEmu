#include "../client.h"

void command_resetitem_timer(Client *c, const Seperator *sep)
{
	const auto arguments = sep->argnum;
	if (!arguments) {
		c->Message(Chat::White, "Usage: #resetitem_timer all - Reset all item recast timers");
		c->Message(Chat::White, "Usage: #resetitem_timer [Item ID] - Reset an item recast timer by item ID");
		return;
	}

	auto target = c;
	if (c->GetTarget() && c->GetTarget()->IsClient()) {
		target = c->GetTarget()->CastToClient();
	}

	const bool is_all = !strcasecmp(sep->arg[1], "all");
	if (is_all) {
		const auto timestamps = database.GetItemRecastTimestamps(target->CharacterID());

		for (const auto& e : timestamps) {
			const auto recast_type = e.first;

			database.DeleteItemRecast(target->CharacterID(), recast_type);
			target->GetPTimers().Clear(&database, static_cast<pTimerType>(pTimerNegativeItemReuse * recast_type));
			target->SendItemRecastTimer(recast_type, 1, true);
		}

		for (int timer_id = pTimerItemStart; timer_id <= pTimerItemEnd; ++timer_id) {
			target->GetPTimers().Clear(&database, static_cast<pTimerType>(timer_id));
		}

		c->Message(
			Chat::White,
			fmt::format(
				"Reset {} item recast timer{} for {}.",
				timestamps.size(),
				timestamps.size() == 1 ? "" : "s",
				c->GetTargetDescription(target)
			).c_str()
		);

		return;
	}

	if (!sep->IsNumber(1)) {
		c->Message(Chat::White, "Usage: #resetitem_timer all - Reset all item recast timers");
		c->Message(Chat::White, "Usage: #resetitem_timer [Item ID] - Reset an item recast timer by item ID");
		return;
	}

	const auto item_id = Strings::ToUnsignedInt(sep->arg[1]);
	const auto item = database.GetItem(item_id);
	if (!item) {
		c->Message(Chat::White, fmt::format("Item ID {} was not found.", item_id).c_str());
		return;
	}

	target->DeleteItemRecastTimer(item_id);

	c->Message(
		Chat::White,
		fmt::format(
			"Reset item recast timer for {} on {}.",
			database.CreateItemLink(item_id),
			c->GetTargetDescription(target)
		).c_str()
	);
}
