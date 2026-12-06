#include "../client.h"
#include "../fellowship.h"
#include "../../common/repositories/character_data_repository.h"
#include "../../common/rulesys.h"

namespace {

void ShowVitalityUsage(Client* c)
{
	c->Message(Chat::Fellowship, "Usage: #vitality [show] - Show your fellowship normal and AA vitality");
	if (c && c->Admin() >= static_cast<int16>(AccountStatus::GMMgmt)) {
		c->Message(Chat::Fellowship, "GM Usage: #vitality show - Show fellowship vitality for you or your player target");
		c->Message(Chat::Fellowship, "GM Usage: #vitality clear [Normal|AA|All] - Clear fellowship vitality");
		c->Message(Chat::Fellowship, "GM Usage: #vitality set [Normal|AA|All] [Amount] - Set fellowship vitality");
		c->Message(Chat::Fellowship, "GM Usage: #vitality add [Normal|AA|All] [Amount] - Add fellowship vitality");
		c->Message(Chat::Fellowship, "GM Usage: #vitality fill [Normal|AA|All] - Fill fellowship vitality to current cap");
	}
}

bool CanManageVitality(Client* c)
{
	return c && c->Admin() >= static_cast<int16>(AccountStatus::GMMgmt);
}

Client* GetVitalityTarget(Client* c, bool can_manage)
{
	if (can_manage && c && c->GetTarget() && c->GetTarget()->IsClient()) {
		return c->GetTarget()->CastToClient();
	}

	return c;
}

bool IsNormalVitalityPool(const char* pool)
{
	return !strcasecmp(pool, "normal") || !strcasecmp(pool, "regular") || !strcasecmp(pool, "reg");
}

bool IsAAVitalityPool(const char* pool)
{
	return !strcasecmp(pool, "aa") || !strcasecmp(pool, "alternate");
}

bool IsAllVitalityPools(const char* pool)
{
	return !strcasecmp(pool, "all") || !strcasecmp(pool, "both");
}

bool IsValidVitalityPool(const char* pool)
{
	return IsNormalVitalityPool(pool) || IsAAVitalityPool(pool) || IsAllVitalityPools(pool);
}

void GetVitalityValues(Client* target, uint64& normal, uint64& aa, uint64& normal_cap, uint64& aa_cap)
{
	auto vitality = CharacterDataRepository::GetFellowshipVitality(database, target->CharacterID());
	normal = vitality.normal;
	aa = vitality.aa;

	uint64 unused_normal = 0;
	uint64 unused_aa = 0;
	normal_cap = 0;
	aa_cap = 0;
	FellowshipManager::GetVitality(target, unused_normal, normal_cap, unused_aa, aa_cap);
}

void SendVitalityCommandUpdate(Client* target)
{
	FellowshipManager::SendVitalityUpdate(target);
	FellowshipManager::SendFellowshipWindow(target);
}

void SaveVitalityValues(Client* target, uint64 normal, uint64 aa)
{
	CharacterDataRepository::SetFellowshipVitality(database, target->CharacterID(), normal, aa);
	target->GetPP().fellowship_vitality_normal = normal;
	target->GetPP().fellowship_vitality_aa = aa;
	SendVitalityCommandUpdate(target);
}

void ShowVitalityValues(Client* c, Client* target)
{
	uint64 normal = 0;
	uint64 aa = 0;
	uint64 normal_cap = 0;
	uint64 aa_cap = 0;
	GetVitalityValues(target, normal, aa, normal_cap, aa_cap);

	const auto normal_percent = normal_cap > 0 ? (static_cast<double>(normal) / static_cast<double>(normal_cap)) * 100.0 : 0.0;
	const auto aa_percent = aa_cap > 0 ? (static_cast<double>(aa) / static_cast<double>(aa_cap)) * 100.0 : 0.0;

	c->Message(
		Chat::Fellowship,
		fmt::format(
			"Fellowship vitality for {}: Normal {} / {} ({:.2f}%), AA {} / {} ({:.2f}%).",
			c->GetTargetDescription(target),
			Strings::Commify(normal),
			Strings::Commify(normal_cap),
			normal_percent,
			Strings::Commify(aa),
			Strings::Commify(aa_cap),
			aa_percent
		).c_str()
	);
}

} // namespace

void command_vitality(Client* c, const Seperator* sep)
{
	if (!RuleB(Fellowship, Enable) || !RuleB(Fellowship, EnableVitality)) {
		c->Message(Chat::Fellowship, "Fellowship vitality is disabled on this server.");
		return;
	}

	const auto arguments = sep->argnum;
	const bool can_manage = CanManageVitality(c);
	if (!arguments || !strcasecmp(sep->arg[1], "help")) {
		if (!arguments) {
			ShowVitalityValues(c, c);
			return;
		}

		ShowVitalityUsage(c);
		return;
	}

	auto target = GetVitalityTarget(c, can_manage);
	if (!target) {
		c->Message(Chat::Fellowship, "You must target a player to manage fellowship vitality.");
		return;
	}

	if (!strcasecmp(sep->arg[1], "show")) {
		ShowVitalityValues(c, target);
		return;
	}

	if (!can_manage) {
		c->Message(Chat::Fellowship, "You may only view your own fellowship vitality.");
		return;
	}

	if (!strcasecmp(sep->arg[1], "clear")) {
		const char* pool = arguments >= 2 ? sep->arg[2] : "all";
		if (!IsValidVitalityPool(pool)) {
			ShowVitalityUsage(c);
			return;
		}

		uint64 normal = 0;
		uint64 aa = 0;
		uint64 normal_cap = 0;
		uint64 aa_cap = 0;
		GetVitalityValues(target, normal, aa, normal_cap, aa_cap);

		if (IsNormalVitalityPool(pool) || IsAllVitalityPools(pool)) {
			normal = 0;
		}

		if (IsAAVitalityPool(pool) || IsAllVitalityPools(pool)) {
			aa = 0;
		}

		SaveVitalityValues(target, normal, aa);
		c->Message(Chat::Fellowship, fmt::format("Cleared {} fellowship vitality for {}.", pool, c->GetTargetDescription(target)).c_str());
		ShowVitalityValues(c, target);
		return;
	}

	if (!strcasecmp(sep->arg[1], "fill")) {
		const char* pool = arguments >= 2 ? sep->arg[2] : "all";
		if (!IsValidVitalityPool(pool)) {
			ShowVitalityUsage(c);
			return;
		}

		uint64 normal = 0;
		uint64 aa = 0;
		uint64 normal_cap = 0;
		uint64 aa_cap = 0;
		GetVitalityValues(target, normal, aa, normal_cap, aa_cap);

		if (IsNormalVitalityPool(pool) || IsAllVitalityPools(pool)) {
			normal = normal_cap;
		}

		if (IsAAVitalityPool(pool) || IsAllVitalityPools(pool)) {
			aa = aa_cap;
		}

		SaveVitalityValues(target, normal, aa);
		c->Message(Chat::Fellowship, fmt::format("Filled {} fellowship vitality for {}.", pool, c->GetTargetDescription(target)).c_str());
		ShowVitalityValues(c, target);
		return;
	}

	const bool is_set = !strcasecmp(sep->arg[1], "set");
	const bool is_add = !strcasecmp(sep->arg[1], "add");
	if (!is_set && !is_add) {
		ShowVitalityUsage(c);
		return;
	}

	if (arguments < 3 || !IsValidVitalityPool(sep->arg[2]) || !sep->IsNumber(3)) {
		ShowVitalityUsage(c);
		return;
	}

	const auto amount = Strings::ToUnsignedBigInt(sep->arg[3]);
	uint64 normal = 0;
	uint64 aa = 0;
	uint64 normal_cap = 0;
	uint64 aa_cap = 0;
	GetVitalityValues(target, normal, aa, normal_cap, aa_cap);

	if (IsNormalVitalityPool(sep->arg[2]) || IsAllVitalityPools(sep->arg[2])) {
		normal = is_set ? amount : normal + amount;
	}

	if (IsAAVitalityPool(sep->arg[2]) || IsAllVitalityPools(sep->arg[2])) {
		aa = is_set ? amount : aa + amount;
	}

	SaveVitalityValues(target, normal, aa);
	c->Message(
		Chat::Fellowship,
		fmt::format(
			"{} {} fellowship vitality by {} for {}.",
			is_set ? "Set" : "Added",
			sep->arg[2],
			Strings::Commify(amount),
			c->GetTargetDescription(target)
		).c_str()
	);
	ShowVitalityValues(c, target);
}
