#include "fellowship.h"
#include "camp_placement.h"

#include "../common/classes.h"
#include "../common/eqemu_logsys_log_aliases.h"
#include "../common/eq_constants.h"
#include "../common/eq_packet.h"
#include "../common/eq_packet_structs.h"
#include "../common/opcodemgr.h"
#include "../common/repositories/character_data_repository.h"
#include "../common/repositories/fellowship_repository.h"
#include "../common/rulesys.h"
#include "../common/servertalk.h"
#include "../common/spdat.h"
#include "../common/strings.h"
#include "../common/timer.h"
#include "../common/zone_store.h"

#include "client.h"
#include "entity.h"
#include "map.h"
#include "npc.h"
#include "position.h"
#include "string_ids.h"
#include "worldserver.h"
#include "zone.h"
#include "zonedb.h"

#include <fmt/format.h>

#include <algorithm>
#include <array>
#include <cctype>
#include <cstddef>
#include <ctime>
#include <cstring>
#include <cmath>
#include <limits>
#include <sstream>
#include <unordered_map>
#include <vector>

extern Zone* zone;
extern ZoneDatabase database;
extern WorldServer worldserver;

namespace {
constexpr size_t FellowshipNameLength = 64;
constexpr size_t FellowshipMotDLength = 1024;
constexpr size_t FellowshipMemberNameLength = 64;
constexpr size_t FellowshipPlayerHandleLength = 32;
constexpr size_t FellowshipMaxMembers = EQ::Fellowship::MaxMembers;
constexpr uint32 MaxUInt16Value = 65535;
constexpr uint32 FellowshipInviteAction = 5;
constexpr uint32 FellowshipHonorCampItemID = 1;
constexpr uint32 FellowshipHonorCampTypeID = 1;
constexpr const char* FellowshipCampRuntimeEntityVariable = "fellowship_camp_runtime";

#pragma pack(push, 1)
struct EQLibFellowshipMember_Struct {
	uint32 unique_entity_id;
	char name[FellowshipMemberNameLength];
	int32 zone_id;
	int32 level;
	int32 class_id;
	int32 last_on;
};

struct EQLibFellowshipUpdate_Struct {
	uint32 version;
	int32 fellowship_id;
	char fellowship_name[FellowshipNameLength];
	char motd[FellowshipMotDLength];
	int32 members;
	EQLibFellowshipMember_Struct fellowship_members[FellowshipMaxMembers];
	uint32 unknown_083c;
	char player_handles[FellowshipMaxMembers][FellowshipPlayerHandleLength];
	uint8 exp_sharing_enabled[FellowshipMaxMembers];
	uint8 shared_exp_capped[FellowshipMaxMembers];
	uint8 offline_mode[FellowshipMaxMembers];
};

struct RoF2FellowshipCampData_Struct {
	float y;
	float x;
	float z;
	uint32 zone_id;
	uint32 timestamp;
	uint32 timestamp2;
	uint32 unknown_18;
	uint32 active;
};

struct RoF2FellowshipNativeUpdate_Struct {
	EQLibFellowshipUpdate_Struct fellowship;
	RoF2FellowshipCampData_Struct camp;
};

struct EQCoreFellowshipMember_Struct {
	uint32 unique_entity_id;
	char name[FellowshipMemberNameLength];
	uint16 zone_id;
	uint16 instance_id;
	uint32 level;
	uint32 class_id;
	uint32 last_on;
};

struct EQCoreFellowshipUpdate_Struct {
	uint32 version;
	uint32 fellowship_id;
	char leader[FellowshipNameLength];
	char motd[FellowshipMotDLength];
	uint32 members;
	EQCoreFellowshipMember_Struct fellowship_members[FellowshipMaxMembers];
	uint32 unknown_083c;
	char player_handles[FellowshipMaxMembers][FellowshipPlayerHandleLength];
	uint8 exp_sharing_enabled[FellowshipMaxMembers];
	uint8 shared_exp_capped[FellowshipMaxMembers];
	uint8 offline_mode[FellowshipMaxMembers];
};

struct LiveFellowshipMember_Struct {
	uint32 rank;
	uint32 unknown1;
	uint32 unique_entity_id;
	uint32 class_id;
	char name[FellowshipMemberNameLength];
	uint32 zone_id;
	uint32 level;
};

struct LiveFellowshipUpdate_Struct {
	uint32 unknown0;
	uint32 unknown1;
	uint32 unknown2;
	uint32 unknown3;
	uint32 fellowship_id;
	uint32 members;
	char motd[FellowshipMotDLength];
	LiveFellowshipMember_Struct fellowship_members[FellowshipMaxMembers];
	uint8 unknown_footer[80];
};
#pragma pack(pop)

struct PendingFellowshipInvite {
	uint32 leader_character_id = 0;
	uint32 fellowship_id = 0;
	uint32 expires_at = 0;
};

Timer fellowship_camp_process_timer(5000);

static_assert(sizeof(EQLibFellowshipMember_Struct) == 0x54, "EQLib fellowship member size must match SFellowshipMember");
static_assert(sizeof(EQLibFellowshipUpdate_Struct) == 0x9e4, "EQLib fellowship update size must match SFellowship");
static_assert(sizeof(RoF2FellowshipCampData_Struct) == 0x20, "RoF2 native fellowship camp-data size must match player spawn fields");
static_assert(sizeof(RoF2FellowshipNativeUpdate_Struct) == 0xa04, "RoF2 native fellowship update size must match client dispatcher payload");
static_assert(offsetof(RoF2FellowshipNativeUpdate_Struct, camp) == 0x9e4, "RoF2 native fellowship camp-data offset must match client dispatcher payload");
static_assert(offsetof(EQLibFellowshipUpdate_Struct, fellowship_id) == 0x004, "EQLib fellowship id offset must match RoF2");
static_assert(offsetof(EQLibFellowshipUpdate_Struct, fellowship_name) == 0x008, "EQLib fellowship name offset must match RoF2");
static_assert(offsetof(EQLibFellowshipUpdate_Struct, motd) == 0x048, "EQLib fellowship MOTD offset must match RoF2");
static_assert(offsetof(EQLibFellowshipUpdate_Struct, members) == 0x448, "EQLib fellowship member count offset must match RoF2");
static_assert(offsetof(EQLibFellowshipUpdate_Struct, fellowship_members) == 0x44c, "EQLib fellowship member array offset must match RoF2");
static_assert(offsetof(EQLibFellowshipUpdate_Struct, unknown_083c) == 0x83c, "EQLib fellowship 0x83c flag offset must match RoF2");
static_assert(offsetof(EQLibFellowshipUpdate_Struct, player_handles) == 0x840, "EQLib fellowship player handle offset must match RoF2");
static_assert(offsetof(EQLibFellowshipUpdate_Struct, exp_sharing_enabled) == 0x9c0, "EQLib fellowship XP sharing offset must match RoF2");
static_assert(offsetof(EQLibFellowshipUpdate_Struct, shared_exp_capped) == 0x9cc, "EQLib fellowship XP capped offset must match RoF2");
static_assert(offsetof(EQLibFellowshipUpdate_Struct, offline_mode) == 0x9d8, "EQLib fellowship offline-mode offset must match RoF2");
static_assert(sizeof(EQCoreFellowshipMember_Struct) == 0x54, "EQCore fellowship member size must match FELLOWSHIPMEMBER");
static_assert(sizeof(EQCoreFellowshipUpdate_Struct) == 0x9e4, "EQCore fellowship update size must match FELLOWSHIPINFO");
static_assert(offsetof(EQCoreFellowshipUpdate_Struct, members) == 0x448, "EQCore fellowship member count offset must match RoF2");
static_assert(offsetof(EQCoreFellowshipUpdate_Struct, fellowship_members) == 0x44c, "EQCore fellowship member array offset must match RoF2");
static_assert(offsetof(EQCoreFellowshipUpdate_Struct, unknown_083c) == 0x83c, "EQCore fellowship 0x83c flag offset must match RoF2");
static_assert(offsetof(EQCoreFellowshipUpdate_Struct, player_handles) == 0x840, "EQCore fellowship player handle offset must match RoF2");
static_assert(offsetof(EQCoreFellowshipUpdate_Struct, exp_sharing_enabled) == 0x9c0, "EQCore fellowship XP sharing offset must match RoF2");
static_assert(offsetof(EQCoreFellowshipUpdate_Struct, shared_exp_capped) == 0x9cc, "EQCore fellowship XP capped offset must match RoF2");
static_assert(offsetof(EQCoreFellowshipUpdate_Struct, offline_mode) == 0x9d8, "EQCore fellowship offline-mode offset must match RoF2");
static_assert(sizeof(LiveFellowshipMember_Struct) == 0x58, "Live fellowship member size must match captured roster member");
static_assert(sizeof(LiveFellowshipUpdate_Struct) == 0x888, "Live fellowship update size must match captured roster packet");

template <typename Payload>
void QueueFellowshipPayload(Client* client, EmuOpcode opcode, const char* layout_name, const Payload& payload)
{
	auto outapp = new EQApplicationPacket(opcode, reinterpret_cast<const unsigned char*>(&payload), sizeof(payload));
	const auto eq_opcode = client->Connection() && client->Connection()->GetOpcodeManager() ?
		client->Connection()->GetOpcodeManager()->EmuToEQ(opcode) :
		0;
	LogFellowshipDetail(
		"Sending native fellowship packet [{}] opcode [{}] eq_opcode [{:#06x}] size [{}] to [{}]",
		layout_name,
		OpcodeManager::EmuToName(opcode),
		eq_opcode,
		sizeof(payload),
		client->GetCleanName()
	);
	client->QueuePacket(outapp);
	safe_delete(outapp);
}

void QueueFellowshipPayload(Client* client, EmuOpcode opcode, const char* layout_name, const std::vector<uint8>& payload)
{
	auto outapp = new EQApplicationPacket(opcode, payload.data(), static_cast<uint32>(payload.size()));
	const auto eq_opcode = client->Connection() && client->Connection()->GetOpcodeManager() ?
		client->Connection()->GetOpcodeManager()->EmuToEQ(opcode) :
		0;
	LogFellowshipDetail(
		"Sending native fellowship packet [{}] opcode [{}] eq_opcode [{:#06x}] size [{}] to [{}]",
		layout_name,
		OpcodeManager::EmuToName(opcode),
		eq_opcode,
		payload.size(),
		client->GetCleanName()
	);
	client->QueuePacket(outapp);
	safe_delete(outapp);
}

std::unordered_map<uint32, PendingFellowshipInvite> pending_invites;
std::unordered_map<uint32, uint32> last_cross_zone_vitality_refresh_at;

void WriteFellowshipActionDWord(std::vector<uint8>& payload, size_t offset, uint32 value)
{
	if (offset + sizeof(uint32) > payload.size()) {
		return;
	}

	std::memcpy(payload.data() + offset, &value, sizeof(value));
}

void FormatCooldownParts(uint32 remaining_seconds, std::string& hours_string, std::string& minutes_string)
{
	uint32 hours = remaining_seconds / 3600;
	uint32 minutes = ((remaining_seconds % 3600) + 59) / 60;
	if (minutes >= 60) {
		++hours;
		minutes = 0;
	}

	hours_string = std::to_string(hours);
	minutes_string = std::to_string(minutes);
}

uint64 GetAAVitalityCap()
{
	const auto aa_cap_points = std::max<int32>(0, RuleI(Fellowship, AAVitalityCapPoints));
	return static_cast<uint64>(RuleI(AA, ExpPerPoint)) * static_cast<uint64>(aa_cap_points);
}

uint64 GetNormalVitalityCap(Client* client)
{
	if (!client) {
		return static_cast<uint64>(RuleI(AA, ExpPerPoint)) * static_cast<uint64>(std::max<int32>(0, RuleI(Fellowship, NormalVitalityCapLevels)));
	}

	const auto cap_levels = std::max<int32>(0, RuleI(Fellowship, NormalVitalityCapLevels));
	const auto current_level = client->GetLevel();
	uint64 cap = 0;
	for (int32 i = 0; i < cap_levels; ++i) {
		const auto level = current_level + i;
		const auto level_start = client->GetEXPForLevel(level);
		const auto next_level = client->GetEXPForLevel(level + 1);
		if (next_level == 0xFFFFFFFF || level_start == 0xFFFFFFFF || next_level <= level_start) {
			break;
		}

		cap += next_level - level_start;
	}

	return cap > 0 ? cap : static_cast<uint64>(RuleI(AA, ExpPerPoint)) * static_cast<uint64>(cap_levels);
}

uint64 GetFellowshipExperienceLevelWeight(uint8 level)
{
	return std::max<uint64>(1, level);
}

uint64 DivideRoundUp(uint64 value, uint64 divisor)
{
	if (divisor == 0) {
		return value;
	}

	return (value / divisor) + ((value % divisor) ? 1 : 0);
}

uint64 CalculateVitalityBonusCap(uint64 base_exp, int32 bonus_percent)
{
	const auto clamped_percent = std::clamp<int32>(bonus_percent, 0, 10000);
	return static_cast<uint64>(
		std::floor(static_cast<long double>(base_exp) * (static_cast<long double>(clamped_percent) / 100.0L))
	);
}

uint64 CalculateVitalityDrain(uint64 available_vitality, uint64 applied_bonus)
{
	if (applied_bonus == 0 || available_vitality == 0) {
		return 0;
	}

	const auto drain_percent = std::max<long double>(0.0L, static_cast<long double>(RuleR(Fellowship, VitalityDrainPercentPerKill)));
	if (drain_percent <= 0.0L) {
		return std::min(available_vitality, applied_bonus);
	}

	const auto percent_drain = static_cast<uint64>(
		std::floor(static_cast<long double>(available_vitality) * (drain_percent / 100.0L))
	);
	const auto minimum_drain = std::max<uint64>(1, percent_drain);
	return std::min(available_vitality, std::max(applied_bonus, minimum_drain));
}

uint32 GetConfiguredMaxFellowshipMembers()
{
	return static_cast<uint32>(std::clamp<int>(RuleI(Fellowship, MaxMembers), 1, static_cast<int>(EQ::Fellowship::MaxMembers)));
}

bool IsFellowshipExperienceLevelEligible(uint8 donor_level, uint8 receiver_level)
{
	const auto ratio_percent = std::clamp<int32>(RuleI(Fellowship, SharedExperienceMinLevelRatioPercent), 0, 100);
	if (ratio_percent <= 0) {
		return true;
	}

	// Operators can opt into group-range-style sharing. By default this is off
	// because live captures showed very low-level donors sharing to high levels.
	const uint32 lower_level = std::min<uint32>(donor_level, receiver_level);
	const uint32 higher_level = std::max<uint32>(donor_level, receiver_level);
	if (higher_level == 0) {
		return false;
	}

	return (lower_level * 100U) >= (higher_level * static_cast<uint32>(ratio_percent));
}

void UpdateMemberVitalityCaps(Client* client, EQ::Fellowship::Member& member)
{
	member.vitality_normal_cap = GetNormalVitalityCap(client);
	member.vitality_aa_cap = GetAAVitalityCap();
	member.vitality_normal = std::min(member.vitality_normal, member.vitality_normal_cap);
	member.vitality_aa = std::min(member.vitality_aa, member.vitality_aa_cap);
}

void LoadMemberVitality(EQ::Fellowship::Member& member)
{
	auto vitality = CharacterDataRepository::GetFellowshipVitality(database, member.character_id);
	member.vitality_normal = vitality.normal;
	member.vitality_aa = vitality.aa;
}

void QueueCrossZoneVitalityRefresh(uint32 character_id)
{
	const int interval_ms = RuleI(Fellowship, VitalityCrossZoneUpdateIntervalMS);
	if (character_id == 0 || interval_ms <= 0 || !worldserver.Connected()) {
		return;
	}

	const uint32 now = Timer::GetCurrentTime();
	const auto last = last_cross_zone_vitality_refresh_at.find(character_id);
	if (last != last_cross_zone_vitality_refresh_at.end() && now < last->second + static_cast<uint32>(interval_ms)) {
		return;
	}

	last_cross_zone_vitality_refresh_at[character_id] = now;

	ServerPacket packet(ServerOP_FellowshipRefresh, sizeof(ServerFellowshipRefresh_Struct));
	auto* request = reinterpret_cast<ServerFellowshipRefresh_Struct*>(packet.pBuffer);
	request->character_id = character_id;
	request->refresh_vitality_only = true;
	request->previous_fellowship_id = 0;
	worldserver.SendPacket(&packet);

	LogFellowshipDetail(
		"Queued cross-zone fellowship vitality refresh for character_id [{}] interval_ms [{}]",
		character_id,
		interval_ms
	);
}

void QueueCrossZoneFellowshipWindowRefresh(uint32 character_id, uint32 previous_fellowship_id = 0)
{
	if (character_id == 0 || !worldserver.Connected()) {
		return;
	}

	ServerPacket packet(ServerOP_FellowshipRefresh, sizeof(ServerFellowshipRefresh_Struct));
	auto* request = reinterpret_cast<ServerFellowshipRefresh_Struct*>(packet.pBuffer);
	request->character_id = character_id;
	request->refresh_vitality_only = false;
	request->previous_fellowship_id = previous_fellowship_id;
	worldserver.SendPacket(&packet);

	LogFellowshipDetail("Queued cross-zone fellowship window refresh for character_id [{}]", character_id);
}

void LoadAndCapMemberVitality(Client* client, EQ::Fellowship::Member& member)
{
	if (!RuleB(Fellowship, EnableVitality)) {
		return;
	}

	LoadMemberVitality(member);
	const uint64 old_normal = member.vitality_normal;
	const uint64 old_aa = member.vitality_aa;
	UpdateMemberVitalityCaps(client, member);

	if (!client) {
		return;
	}

	// Only the client's own zone knows its actual normal vitality cap.
	if (member.vitality_normal != old_normal || member.vitality_aa != old_aa) {
		CharacterDataRepository::AddFellowshipVitality(
			database, member.character_id, {}, {member.vitality_normal_cap, member.vitality_aa_cap}
		);
		LoadMemberVitality(member);
		UpdateMemberVitalityCaps(client, member);
	}

	auto& pp = client->GetPP();
	pp.fellowship_vitality_normal = member.vitality_normal;
	pp.fellowship_vitality_aa = member.vitality_aa;
}

bool IsVitalityCapped(const EQ::Fellowship::Member& member)
{
	const bool normal_capped = member.vitality_normal_cap > 0 && member.vitality_normal >= member.vitality_normal_cap;
	const bool aa_capped = member.vitality_aa_cap > 0 && member.vitality_aa >= member.vitality_aa_cap;
	return normal_capped && aa_capped;
}

bool ResolveCampType(uint32 camp_type_or_item_id, EQ::Fellowship::CampType& camp_type)
{
	if (FellowshipRepository::GetCampType(content_db, camp_type_or_item_id, camp_type)) {
		return true;
	}

	if (FellowshipRepository::GetCampTypeByCreateItemID(content_db, camp_type_or_item_id, camp_type)) {
		return true;
	}

	return FellowshipRepository::GetCampTypeByDescriptionDbstrID(content_db, camp_type_or_item_id, camp_type);
}

bool ResolveCampTypeByNameOrID(const std::string& camp_name_or_id, EQ::Fellowship::CampType& camp_type)
{
	if (camp_name_or_id.empty()) {
		return false;
	}

	const bool is_id = std::all_of(
		camp_name_or_id.begin(),
		camp_name_or_id.end(),
		[](unsigned char character) { return std::isdigit(character) != 0; }
	);
	if (is_id) {
		const auto camp_type_id = static_cast<uint32>(strtoul(camp_name_or_id.c_str(), nullptr, 10));
		return FellowshipRepository::GetCampType(content_db, camp_type_id, camp_type);
	}

	for (const auto& candidate : FellowshipRepository::ListCampTypes(content_db, 0, true)) {
		if (!strcasecmp(candidate.name.c_str(), camp_name_or_id.c_str())) {
			camp_type = candidate;
			return true;
		}
	}

	return false;
}

std::vector<EQ::Fellowship::Member> GetNearbyFellowshipMembers(
	uint32 fellowship_id,
	const glm::vec4& position,
	float distance
)
{
	const float distance_squared = distance * distance;
	std::vector<EQ::Fellowship::Member> members;
	const auto fellowship_members = FellowshipRepository::GetMembers(database, fellowship_id);
	members.reserve(fellowship_members.size());

	for (auto member : fellowship_members) {
		auto client = entity_list.GetClientByCharID(member.character_id);
		if (!client) {
			continue;
		}

		if (DistanceSquaredNoZ(client->GetPosition(), position) <= distance_squared) {
			member.level = client->GetLevel();
			members.push_back(member);
		}
	}

	return members;
}

uint32 GetFellowshipAverageLevel(const std::vector<EQ::Fellowship::Member>& members)
{
	uint32 level_total = 0;
	uint32 counted_members = 0;
	for (const auto& member : members) {
		if (member.level == 0) {
			continue;
		}

		level_total += member.level;
		++counted_members;
	}

	return counted_members > 0 ? (level_total / counted_members) : 0;
}

bool ClientMeetsCampLevelRequirements(Client* client, const EQ::Fellowship::CampType& camp_type, uint32 average_level, bool notify)
{
	if (!client) {
		return false;
	}

	if (camp_type.min_level > 0 && client->GetLevel() < camp_type.min_level) {
		if (notify) {
			client->Message(Chat::Fellowship, "You are not high enough level to create that fellowship camp.");
		}
		return false;
	}

	if (camp_type.max_level > 0 && client->GetLevel() > camp_type.max_level) {
		if (notify) {
			client->Message(Chat::Fellowship, "You are too high level to create that fellowship camp.");
		}
		return false;
	}

	if (camp_type.min_average_level > 0 && average_level < camp_type.min_average_level) {
		if (notify) {
			client->Message(Chat::Fellowship, "Your fellowship's average level is not high enough to create that camp.");
		}
		return false;
	}

	if (camp_type.max_average_level > 0 && average_level > camp_type.max_average_level) {
		if (notify) {
			client->Message(Chat::Fellowship, "Your fellowship's average level is too high to create that camp.");
		}
		return false;
	}

	return true;
}

bool ClientMeetsCampAuraLevelRequirements(Client* client, const EQ::Fellowship::CampType& camp_type)
{
	if (!client) {
		return false;
	}

	if (camp_type.min_level > 0 && client->GetLevel() < camp_type.min_level) {
		return false;
	}

	if (camp_type.max_level > 0 && client->GetLevel() > camp_type.max_level) {
		return false;
	}

	return true;
}

int32 GetCampAuraCasterLevel(Client* client, const EQ::Fellowship::CampType& camp_type)
{
	if (!client) {
		return 1;
	}

	uint32 caster_level = client->GetLevel();
	if (camp_type.min_level > 0) {
		caster_level = std::max(caster_level, static_cast<uint32>(camp_type.min_level));
	}

	if (camp_type.max_level > 0) {
		caster_level = std::min(caster_level, static_cast<uint32>(camp_type.max_level));
	}

	return static_cast<int32>(std::clamp(caster_level, 1U, 255U));
}

int32 GetCampAuraDurationTicks()
{
	const auto duration_seconds = static_cast<uint32>(std::max(6, RuleI(Fellowship, CampAuraDurationSeconds)));
	return static_cast<int32>(std::max(2U, (duration_seconds + 5U) / 6U));
}

int32 GetCampAuraRefreshIntervalTicks()
{
	const auto refresh_seconds = static_cast<uint32>(std::max(1, RuleI(Fellowship, CampAuraRefreshSeconds)));
	return static_cast<int32>(std::max(1U, (refresh_seconds + 5U) / 6U));
}

bool IsSupportedCampAuraSpell(int32 spell_id)
{
	return spell_id > 0 && spell_id < SPELL_UNKNOWN && IsValidSpell(spell_id);
}

int GetCampAuraBuffSlot(Client* client, uint16 spell_id, uint16 caster_id)
{
	if (!client) {
		return -1;
	}

	for (int slot = 0; slot < client->GetMaxTotalSlots(); ++slot) {
		const auto& buff = client->GetBuffs()[slot];
		if (buff.spellid == spell_id && buff.casterid == caster_id) {
			return slot;
		}
	}

	return -1;
}

std::string DescribeCampAuraSpellEffects(uint16 spell_id)
{
	std::vector<std::string> effects;
	for (int effect_index = 0; effect_index < EFFECT_COUNT; ++effect_index) {
		if (IsBlankSpellEffect(spell_id, effect_index)) {
			continue;
		}

		effects.emplace_back(fmt::format(
			"slot={} effect={} base={} max={} formula={}",
			effect_index + 1,
			spells[spell_id].effect_id[effect_index],
			spells[spell_id].base_value[effect_index],
			spells[spell_id].max_value[effect_index],
			spells[spell_id].formula[effect_index]
		));
	}

	return Strings::Implode(", ", effects);
}

bool CampAuraSpellHasTrackedStatEffect(uint16 spell_id)
{
	for (int effect_index = 0; effect_index < EFFECT_COUNT; ++effect_index) {
		if (IsBlankSpellEffect(spell_id, effect_index)) {
			continue;
		}

		switch (spells[spell_id].effect_id[effect_index]) {
			case SpellEffect::TotalHP:
			case SpellEffect::STR:
			case SpellEffect::STA:
			case SpellEffect::DEX:
			case SpellEffect::AGI:
			case SpellEffect::INT:
			case SpellEffect::WIS:
			case SpellEffect::CHA:
			case SpellEffect::ManaPool:
			case SpellEffect::EndurancePool:
				return true;
			default:
				break;
		}
	}

	return false;
}

void SendCampAuraStatRefresh(Client* client)
{
	if (!client) {
		return;
	}

	client->SendHPUpdate(true);
	client->SendAppearancePacket(
		AppearanceType::MaxHealth,
		static_cast<uint32>(std::clamp<int64>(client->GetMaxHP(), 0, std::numeric_limits<uint32>::max()))
	);
	client->SendManaUpdate();
	client->SendEnduranceUpdate();
}

bool ApplyCampAuraToClient(Client* client, const EQ::Fellowship::CampType& camp_type)
{
	if (!client || !IsSupportedCampAuraSpell(camp_type.aura_spell_id)) {
		return false;
	}

	const auto aura_spell_id = static_cast<uint16>(camp_type.aura_spell_id);
	const auto aura_caster_id = client->GetID();
	const auto aura_caster_level = GetCampAuraCasterLevel(client, camp_type);
	const auto aura_duration_ticks = GetCampAuraDurationTicks();
	const auto aura_refresh_interval_ticks = GetCampAuraRefreshIntervalTicks();
	const auto aura_refresh_at_ticks = std::max<int32>(1, aura_duration_ticks - aura_refresh_interval_ticks);
	const int buff_slot = GetCampAuraBuffSlot(client, aura_spell_id, aura_caster_id);
	if (buff_slot == -1) {
		if (client->FindBuff(aura_spell_id)) {
			client->BuffFadeBySpellID(aura_spell_id);
		}

		const auto before_max_hp = client->GetMaxHP();
		const auto before_str = client->GetSTR();
		if (!client->SpellOnTarget(aura_spell_id, client, 0, false, 0, false, aura_caster_level, aura_duration_ticks)) {
			LogFellowship(
				"Fellowship camp aura spell [{}] from camp type [{}] failed to apply to client [{}]",
				aura_spell_id,
				camp_type.id,
				client->GetCleanName()
			);
			return false;
		}

		const int applied_buff_slot = GetCampAuraBuffSlot(client, aura_spell_id, aura_caster_id);
		if (applied_buff_slot == -1) {
			LogFellowship(
				"Fellowship camp aura spell [{}] from camp type [{}] reported success on client [{}] but no maintained self-cast buff was found. Check spell short_buff_box, duration, stacking, and slot data.",
				aura_spell_id,
				camp_type.id,
				client->GetCleanName()
			);
			return false;
		}

		if (applied_buff_slot < client->GetMaxBuffSlots()) {
			LogFellowship(
				"Fellowship camp aura spell [{}] from camp type [{}] landed in normal buff slot [{}] on client [{}]. Camp aura spells must use short_buff_box so they display in the Song window.",
				aura_spell_id,
				camp_type.id,
				applied_buff_slot,
				client->GetCleanName()
			);
			client->BuffFadeBySpellIDAndCaster(aura_spell_id, aura_caster_id);
			SendCampAuraStatRefresh(client);
			return false;
		}

		client->CalcBonuses();
		SendCampAuraStatRefresh(client);
		if (CampAuraSpellHasTrackedStatEffect(aura_spell_id)) {
			const auto spell_bonuses = client->GetSpellBonuses();
			LogFellowshipDetail(
				"Fellowship camp aura spell [{}] applied to [{}]. MaxHP [{} -> {}] STR [{} -> {}]. Spell bonuses HP [{}] STR [{}] STA [{}] DEX [{}] AGI [{}] INT [{}] WIS [{}]. Loaded effects: [{}]",
				aura_spell_id,
				client->GetCleanName(),
				before_max_hp,
				client->GetMaxHP(),
				before_str,
				client->GetSTR(),
				spell_bonuses.FlatMaxHPChange,
				spell_bonuses.STR,
				spell_bonuses.STA,
				spell_bonuses.DEX,
				spell_bonuses.AGI,
				spell_bonuses.INT,
				spell_bonuses.WIS,
				DescribeCampAuraSpellEffects(aura_spell_id)
			);
		}

		return true;
	}

	if (buff_slot < client->GetMaxBuffSlots()) {
		LogFellowship(
			"Fellowship camp aura spell [{}] from camp type [{}] is active in normal buff slot [{}] on client [{}]. Fading it so the Song-window version can be reapplied.",
			aura_spell_id,
			camp_type.id,
			buff_slot,
			client->GetCleanName()
		);
		client->BuffFadeBySpellIDAndCaster(aura_spell_id, aura_caster_id);
		SendCampAuraStatRefresh(client);
		return false;
	}

	if (client->GetBuffs()[buff_slot].ticsremaining <= aura_refresh_at_ticks) {
		auto& buff = client->GetBuffs()[buff_slot];
		buff.ticsremaining = aura_duration_ticks;
		if (buff.casterlevel != aura_caster_level) {
			buff.casterlevel = aura_caster_level;
		}

		buff.UpdateClient = true;
	}

	return true;
}

bool ClientHasCampSupplies(Client* client, const EQ::Fellowship::CampType& camp_type, bool notify)
{
	if (!client) {
		return false;
	}

	const auto requirements = FellowshipRepository::ListCampRequirements(content_db, camp_type.id);
	if (camp_type.empowered && requirements.empty()) {
		if (notify) {
			client->Message(Chat::Fellowship, "That fellowship camp is missing its required supply configuration.");
		}
		return false;
	}

	for (const auto& requirement : requirements) {
		if (requirement.item_id == 0 || requirement.item_count == 0) {
			continue;
		}

		if (client->CountItem(requirement.item_id) < requirement.item_count) {
			if (notify) {
				client->Message(
					Chat::Fellowship,
					"You do not have the required fellowship camp supplies. Missing item %u x%u.",
					requirement.item_id,
					requirement.item_count
				);
			}
			return false;
		}
	}

	return true;
}

void ConsumeCampSupplies(Client* client, const EQ::Fellowship::CampType& camp_type)
{
	if (!client) {
		return;
	}

	const auto requirements = FellowshipRepository::ListCampRequirements(content_db, camp_type.id);
	for (const auto& requirement : requirements) {
		if (!requirement.consume || requirement.item_id == 0 || requirement.item_count == 0) {
			continue;
		}

		client->RemoveItem(requirement.item_id, requirement.item_count);
	}
}

bool IsCampPlacementFlat(Client* client)
{
	if (!client || !zone || !zone->zonemap) {
		return true;
	}

	const float radius = RuleR(Fellowship, CampSlopeCheckRadius);
	if (radius <= 0.0f) {
		return true;
	}

	return FindCampPlacementGround(
		*zone->zonemap, glm::vec3(client->GetX(), client->GetY(), client->GetZ() + 20.0f),
		radius, RuleR(Fellowship, CampMaxGroundSlopeDelta)
	).has_value();
}

uint32 GetCampDurationSeconds(const EQ::Fellowship::CampType& camp_type)
{
	if (camp_type.duration_seconds > 0) {
		return camp_type.duration_seconds;
	}

	return camp_type.empowered ? RuleI(Fellowship, CampEmpoweredDurationSeconds) : RuleI(Fellowship, CampBasicDurationSeconds);
}

uint32 GetCampRuntimeNPCTypeID(const EQ::Fellowship::CampType& camp_type)
{
	if (camp_type.aura_npc_type_id > 0) {
		return camp_type.aura_npc_type_id;
	}

	return camp_type.id == FellowshipHonorCampTypeID ? static_cast<uint32>(std::max(0, RuleI(Fellowship, CampRuntimeNPCTypeID))) : 0;
}

bool SpawnCampAuraNPC(EQ::Fellowship::ActiveCamp& camp, const EQ::Fellowship::CampType& camp_type)
{
	const uint32 npc_type_id = GetCampRuntimeNPCTypeID(camp_type);
	if (npc_type_id == 0 || !zone) {
		return false;
	}

	const auto base = content_db.LoadNPCTypesData(npc_type_id);
	if (!base) {
		LogFellowship(
			"Unable to load fellowship camp aura NPC type [{}] for camp type [{}]",
			npc_type_id,
			camp_type.id
		);
		return false;
	}

	auto npc_type = new NPCType;
	memcpy(npc_type, base, sizeof(NPCType));
	auto npc = new NPC(npc_type, nullptr, glm::vec4(camp.x, camp.y, camp.z, camp.heading), GravityBehavior::Ground);
	npc->GiveNPCTypeData(npc_type);
	npc->SetEntityVariable(FellowshipCampRuntimeEntityVariable, std::to_string(camp.fellowship_id));
	entity_list.AddNPC(npc, true);

	camp.aura_spawn_id = npc->GetID();
	LogFellowship(
		"Spawned fellowship camp runtime NPC [{}] entity [{}] for fellowship [{}] camp type [{}] in zone [{}] instance [{}] at [{:.2f}, {:.2f}, {:.2f}, {:.2f}]",
		npc_type_id,
		camp.aura_spawn_id,
		camp.fellowship_id,
		camp_type.id,
		camp.zone_id,
		camp.instance_id,
		camp.x,
		camp.y,
		camp.z,
		camp.heading
	);
	return true;
}

NPC* GetCampRuntimeNPC(const EQ::Fellowship::ActiveCamp& camp)
{
	if (!zone || camp.zone_id != zone->GetZoneID() || camp.instance_id != zone->GetInstanceID() ||
		camp.aura_spawn_id == 0) {
		return nullptr;
	}

	auto* mob = entity_list.GetMob(static_cast<uint16>(camp.aura_spawn_id));
	if (!mob || !mob->IsNPC() ||
		Strings::ToUnsignedInt(mob->GetEntityVariable(FellowshipCampRuntimeEntityVariable)) != camp.fellowship_id) {
		return nullptr;
	}
	return mob->CastToNPC();
}

bool EnsureCampRuntimeNPC(EQ::Fellowship::ActiveCamp& camp, const EQ::Fellowship::CampType& camp_type, bool persist_spawn_id)
{
	if (GetCampRuntimeNPCTypeID(camp_type) == 0) {
		return true;
	}

	const uint32 previous_spawn_id = camp.aura_spawn_id;
	if (GetCampRuntimeNPC(camp)) {
		return true;
	}

	camp.aura_spawn_id = 0;
	if (!SpawnCampAuraNPC(camp, camp_type)) {
		return false;
	}

	if (persist_spawn_id && camp.aura_spawn_id != previous_spawn_id &&
		!FellowshipRepository::UpdateActiveCampRuntime(database, camp)) {
		if (auto* npc = GetCampRuntimeNPC(camp)) {
			npc->Depop(false);
		}
		return false;
	}

	return true;
}

void DespawnCampAuraNPC(const EQ::Fellowship::ActiveCamp& camp)
{
	if (auto* npc = GetCampRuntimeNPC(camp)) {
		LogFellowship(
			"Despawning fellowship camp runtime NPC entity [{}] for fellowship [{}]",
			camp.aura_spawn_id,
			camp.fellowship_id
		);
		npc->RemoveAllAuras();
		npc->Depop(false);
	}
}
void FadeCampAuraFromZone(const EQ::Fellowship::ActiveCamp& camp, const EQ::Fellowship::CampType& camp_type)
{
	if (!IsSupportedCampAuraSpell(camp_type.aura_spell_id)) {
		return;
	}

	const auto aura_spell_id = static_cast<uint16>(camp_type.aura_spell_id);
	for (const auto& client_entry : entity_list.GetClientList()) {
		auto client = client_entry.second;
		if (!client) {
			continue;
		}

		EQ::Fellowship::Member member;
		const bool in_fellowship =
			FellowshipRepository::GetMember(database, client->CharacterID(), member) &&
			member.fellowship_id == camp.fellowship_id;
		if (!in_fellowship) {
			continue;
		}

		client->BuffFadeBySpellIDAndCaster(aura_spell_id, client->GetID());
		if (camp.aura_spawn_id > 0) {
			client->BuffFadeBySpellIDAndCaster(aura_spell_id, static_cast<uint16>(camp.aura_spawn_id));
		}
		SendCampAuraStatRefresh(client);
		LogFellowshipDetail(
			"Faded fellowship camp aura spell [{}] from [{}] for fellowship [{}]",
			aura_spell_id,
			client->GetCleanName(),
			camp.fellowship_id
		);
	}
}

bool DeleteCampRuntime(const EQ::Fellowship::ActiveCamp& camp, const EQ::Fellowship::CampType& camp_type)
{
	if (!FellowshipRepository::DeleteActiveCamp(database, camp)) {
		return false;
	}

	LogFellowship(
		"Deleting fellowship camp fellowship [{}] camp type [{}] [{}] zone [{}] instance [{}]",
		camp.fellowship_id,
		camp_type.id,
		camp_type.name,
		camp.zone_id,
		camp.instance_id
	);
	if (zone && camp.zone_id == zone->GetZoneID() && camp.instance_id == zone->GetInstanceID()) {
		FadeCampAuraFromZone(camp, camp_type);
		DespawnCampAuraNPC(camp);
	}
	FellowshipManager::SendFellowshipWindowToOnlineMembers(camp.fellowship_id);
	return true;
}

bool CampHasExpired(const EQ::Fellowship::ActiveCamp& camp, uint32 now)
{
	return (camp.expires_at != 0 && camp.expires_at <= now) ||
		(camp.rapid_decay_expires_at != 0 && camp.rapid_decay_expires_at <= now);
}

void FillRoF2FellowshipCampData(uint32 fellowship_id, RoF2FellowshipCampData_Struct& camp_data)
{
	EQ::Fellowship::ActiveCamp camp;
	if (!FellowshipRepository::GetActiveCamp(database, fellowship_id, camp)) {
		return;
	}

	const uint32 now = static_cast<uint32>(time(nullptr));
	if (CampHasExpired(camp, now)) {
		return;
	}

	camp_data.y = camp.y;
	camp_data.x = camp.x;
	camp_data.z = camp.z;
	camp_data.zone_id = camp.zone_id;
	camp_data.timestamp = camp.expires_at;
	camp_data.timestamp2 = camp.expires_at;
	camp_data.active = 1;
}

bool ValidateEmpoweredCampRuntime(Client* client, const EQ::Fellowship::CampType& camp_type)
{
	if (!camp_type.empowered) {
		return true;
	}

	if (!IsSupportedCampAuraSpell(camp_type.aura_spell_id) || camp_type.aura_npc_type_id == 0) {
		if (client) {
			client->Message(Chat::Fellowship, "That fellowship camp is missing its aura configuration.");
		}

		LogFellowship(
			"Fellowship camp type [{}] [{}] missing aura configuration: aura_spell_id [{}] aura_npc_type_id [{}]",
			camp_type.id,
			camp_type.name,
			camp_type.aura_spell_id,
			camp_type.aura_npc_type_id
		);
		return false;
	}

	return true;
}

void ProcessCampAura(EQ::Fellowship::ActiveCamp& camp, const EQ::Fellowship::CampType& camp_type)
{
	if (!IsSupportedCampAuraSpell(camp_type.aura_spell_id)) {
		return;
	}

	if (!EnsureCampRuntimeNPC(camp, camp_type, true)) {
		return;
	}

	const float aura_distance_squared = static_cast<float>(RuleI(Fellowship, CampAuraRadius) * RuleI(Fellowship, CampAuraRadius));
	for (const auto& client_entry : entity_list.GetClientList()) {
		auto client = client_entry.second;
		if (!client) {
			continue;
		}

		EQ::Fellowship::Member member;
		const bool in_fellowship =
			FellowshipRepository::GetMember(database, client->CharacterID(), member) &&
			member.fellowship_id == camp.fellowship_id;
		const bool in_range = DistanceSquaredNoZ(client->GetPosition(), glm::vec4(camp.x, camp.y, camp.z, camp.heading)) <= aura_distance_squared;
		if (!in_fellowship || !in_range) {
			continue;
		}

		if (ClientMeetsCampAuraLevelRequirements(client, camp_type)) {
			ApplyCampAuraToClient(client, camp_type);
		}
	}
}
}

void FellowshipManager::OnClientEnterZone(Client* client)
{
	if (!client || !RuleB(Fellowship, Enable)) {
		SendVitalityUpdate(client);
		return;
	}

	EQ::Fellowship::Member member;
	if (FellowshipRepository::GetMember(database, client->CharacterID(), member)) {
		LoadAndCapMemberVitality(client, member);
		FellowshipRepository::UpdateMemberPresence(
			database,
			client->CharacterID(),
			client->GetLevel(),
			client->GetClass(),
			zone->GetZoneID(),
			zone->GetInstanceID()
		);

		SendFellowshipWindowToOnlineMembers(member.fellowship_id);
	}

	SendVitalityUpdate(client);
}

void FellowshipManager::OnClientDisconnect(Client* client)
{
	if (!client || !RuleB(Fellowship, Enable) || client->IsZoning()) {
		return;
	}

	EQ::Fellowship::Member member;
	if (!FellowshipRepository::GetMember(database, client->CharacterID(), member)) {
		return;
	}

	FellowshipRepository::UpdateMemberPresence(
		database,
		client->CharacterID(),
		client->GetLevel(),
		client->GetClass(),
		0,
		0
	);

	LogFellowshipDetail(
		"Cleared fellowship presence for disconnecting client [{}:{}] fellowship [{}]",
		client->GetCleanName(),
		client->CharacterID(),
		member.fellowship_id
	);

	SendFellowshipWindowToOnlineMembers(member.fellowship_id);
}

bool FellowshipManager::CreateFellowship(Client* leader)
{
	if (!leader || !RuleB(Fellowship, Enable)) {
		return false;
	}

	EQ::Fellowship::Member existing;
	if (FellowshipRepository::GetMember(database, leader->CharacterID(), existing)) {
		leader->MessageString(Chat::Fellowship, FELLOWSHIP_ALREADY_IN);
		SendFellowshipWindow(leader);
		return false;
	}

	const uint32 now = static_cast<uint32>(time(nullptr));
	const uint32 last_join_time = FellowshipRepository::GetLastJoinTime(database, leader->CharacterID());
	const uint32 cooldown = RuleI(Fellowship, JoinCooldownSeconds);
	if (cooldown > 0 && last_join_time > 0 && now < last_join_time + cooldown) {
		const uint32 remaining = (last_join_time + cooldown) - now;
		std::string hours_string;
		std::string minutes_string;
		FormatCooldownParts(remaining, hours_string, minutes_string);
		leader->MessageString(Chat::Fellowship, FELLOWSHIP_JOIN_COOLDOWN, hours_string.c_str(), minutes_string.c_str());
		return false;
	}

	const auto fellowship_id = FellowshipRepository::CreateFellowship(database, leader->CharacterID(), fmt::format("{}'s Fellowship", leader->GetCleanName()));
	if (!fellowship_id) {
		leader->Message(Chat::Fellowship, "Unable to create a fellowship.");
		return false;
	}

	auto member = BuildMember(leader, fellowship_id, static_cast<uint8>(EQ::Fellowship::MemberRank::Leader), now);
	if (!FellowshipRepository::UpsertMember(database, member)) {
		FellowshipRepository::DeleteFellowship(database, fellowship_id);
		leader->Message(Chat::Fellowship, "Unable to create a fellowship.");
		return false;
	}

	FellowshipRepository::SetLastJoinTime(database, leader->CharacterID(), now);
	leader->GetPP().last_fellowship_join = now;
	leader->MessageString(Chat::Fellowship, FELLOWSHIP_CREATED);
	LogFellowship(
		"Created fellowship [{}] leader [{}:{}]",
		fellowship_id,
		leader->GetCleanName(),
		leader->CharacterID()
	);
	SendFellowshipWindowToOnlineMembers(fellowship_id);
	return true;
}

bool FellowshipManager::InviteMember(Client* leader, Client* invitee)
{
	if (!ValidateInvite(leader, invitee, true)) {
		return false;
	}

	EQ::Fellowship::Member leader_member;
	if (!FellowshipRepository::GetMember(database, leader->CharacterID(), leader_member)) {
		return false;
	}

	const uint32 now = static_cast<uint32>(time(nullptr));
	const uint32 invite_timeout = std::max<uint32>(1, RuleI(Fellowship, InviteResponseTimeoutSeconds));
	pending_invites[invitee->CharacterID()] = PendingFellowshipInvite{
		leader->CharacterID(),
		leader_member.fellowship_id,
		now + invite_timeout
	};

	SendNativeInvite(leader, invitee);
	leader->Message(Chat::Fellowship, "You have invited %s to join your fellowship.", invitee->GetCleanName());
	LogFellowship(
		"Fellowship [{}] invite leader [{}:{}] invitee [{}:{}] expires_at [{}]",
		leader_member.fellowship_id,
		leader->GetCleanName(),
		leader->CharacterID(),
		invitee->GetCleanName(),
		invitee->CharacterID(),
		now + invite_timeout
	);
	return true;
}

bool FellowshipManager::AcceptInvite(Client* invitee)
{
	if (!invitee || !RuleB(Fellowship, Enable)) {
		return false;
	}

	const uint32 now = static_cast<uint32>(time(nullptr));
	auto invite_iter = pending_invites.find(invitee->CharacterID());
	if (invite_iter == pending_invites.end() || invite_iter->second.expires_at < now) {
		LogFellowshipDetail(
			"Rejected fellowship invite accept from [{}:{}]: no pending invite or invite expired",
			invitee->GetCleanName(),
			invitee->CharacterID()
		);
		pending_invites.erase(invitee->CharacterID());
		invitee->Message(Chat::Fellowship, "You do not have a pending fellowship invite.");
		return false;
	}

	Client* leader = entity_list.GetClientByCharID(invite_iter->second.leader_character_id);
	const uint32 fellowship_id = invite_iter->second.fellowship_id;
	pending_invites.erase(invitee->CharacterID());

	if (!leader) {
		invitee->Message(Chat::Fellowship, "The fellowship leader is no longer available.");
		return false;
	}

	EQ::Fellowship::Member leader_member;
	if (!FellowshipRepository::GetMember(database, leader->CharacterID(), leader_member) || leader_member.fellowship_id != fellowship_id) {
		invitee->Message(Chat::Fellowship, "That fellowship invite is no longer valid.");
		return false;
	}

	return AddMember(leader, invitee);
}

bool FellowshipManager::AddMember(Client* leader, Client* invitee)
{
	if (!ValidateInvite(leader, invitee, true)) {
		return false;
	}

	EQ::Fellowship::Member leader_member;
	if (!FellowshipRepository::GetMember(database, leader->CharacterID(), leader_member)) {
		return false;
	}

	const uint32 now = static_cast<uint32>(time(nullptr));
	const uint32 last_join_time = FellowshipRepository::GetLastJoinTime(database, invitee->CharacterID());
	const uint32 cooldown = RuleI(Fellowship, JoinCooldownSeconds);
	if (cooldown > 0 && last_join_time > 0 && now < last_join_time + cooldown) {
		const uint32 remaining = (last_join_time + cooldown) - now;
		std::string hours_string;
		std::string minutes_string;
		FormatCooldownParts(remaining, hours_string, minutes_string);
		leader->MessageString(Chat::Fellowship, FELLOWSHIP_CANNOT_ADD_COOLDOWN, invitee->GetCleanName(), hours_string.c_str(), minutes_string.c_str());
		return false;
	}

	auto member = BuildMember(invitee, leader_member.fellowship_id, static_cast<uint8>(EQ::Fellowship::MemberRank::Member), now);
	if (!FellowshipRepository::UpsertMember(database, member)) {
		leader->Message(Chat::Fellowship, "Unable to add %s to the fellowship.", invitee->GetCleanName());
		return false;
	}

	FellowshipRepository::SetLastJoinTime(database, invitee->CharacterID(), now);
	invitee->GetPP().last_fellowship_join = now;
	leader->Message(Chat::Fellowship, "%s has joined your fellowship.", invitee->GetCleanName());
	invitee->Message(Chat::Fellowship, "You have joined %s's fellowship.", leader->GetCleanName());
	LogFellowship(
		"Fellowship [{}] added member [{}:{}] by leader [{}:{}]",
		leader_member.fellowship_id,
		invitee->GetCleanName(),
		invitee->CharacterID(),
		leader->GetCleanName(),
		leader->CharacterID()
	);
	SendFellowshipWindowToOnlineMembers(leader_member.fellowship_id);
	return true;
}

bool FellowshipManager::LeaveFellowship(Client* client)
{
	if (!client || !RuleB(Fellowship, Enable)) {
		return false;
	}

	EQ::Fellowship::Member member;
	if (!FellowshipRepository::GetMember(database, client->CharacterID(), member)) {
		client->MessageString(Chat::Fellowship, FELLOWSHIP_NOT_MEMBER);
		return false;
	}

	const bool was_leader = IsLeader(member);
	const auto fellowship_id = member.fellowship_id;
	FellowshipRepository::DeleteMember(database, client->CharacterID());
	client->MessageString(Chat::Fellowship, FELLOWSHIP_NOT_MEMBER);
	SendEmptyFellowshipPacket(client, fellowship_id);
	LogFellowship(
		"Fellowship [{}] member [{}:{}] left was_leader [{}]",
		fellowship_id,
		client->GetCleanName(),
		client->CharacterID(),
		was_leader
	);

	auto remaining = FellowshipRepository::GetMembers(database, fellowship_id);
	if (remaining.empty()) {
		FellowshipRepository::DeleteFellowship(database, fellowship_id);
		LogFellowship("Deleted empty fellowship [{}] after last member left", fellowship_id);
		return true;
	}

	if (was_leader) {
		FellowshipRepository::SetLeader(database, fellowship_id, remaining.front().character_id);
		LogFellowship(
			"Fellowship [{}] auto-promoted new leader character_id [{}] after leader left",
			fellowship_id,
			remaining.front().character_id
		);
		if (auto new_leader = entity_list.GetClientByCharID(remaining.front().character_id)) {
			new_leader->Message(Chat::Fellowship, "You are now the fellowship leader.");
		}
	}

	SendFellowshipWindowToOnlineMembers(fellowship_id);
	return true;
}

bool FellowshipManager::EndFellowship(Client* leader)
{
	if (!leader || !RuleB(Fellowship, Enable)) {
		return false;
	}

	EQ::Fellowship::Member leader_member;
	if (!FellowshipRepository::GetMember(database, leader->CharacterID(), leader_member) || !IsLeader(leader_member)) {
		leader->Message(Chat::Fellowship, "You must be the fellowship leader to end the fellowship.");
		return false;
	}

	const auto fellowship_id = leader_member.fellowship_id;
	const auto members = FellowshipRepository::GetMembers(database, fellowship_id);
	FellowshipRepository::DeleteFellowship(database, fellowship_id);
	LogFellowship(
		"Fellowship [{}] disbanded by leader [{}:{}] member_count [{}]",
		fellowship_id,
		leader->GetCleanName(),
		leader->CharacterID(),
		members.size()
	);
	for (const auto& member : members) {
		if (auto* member_client = entity_list.GetClientByCharID(member.character_id)) {
			member_client->MessageString(Chat::Fellowship, FELLOWSHIP_DISBANDED);
			SendEmptyFellowshipPacket(member_client, fellowship_id);
		} else {
			QueueCrossZoneFellowshipWindowRefresh(member.character_id, fellowship_id);
		}
	}

	return true;
}

bool FellowshipManager::RemoveMember(Client* leader, uint32 character_id)
{
	if (!leader || !RuleB(Fellowship, Enable)) {
		return false;
	}

	EQ::Fellowship::Member leader_member;
	EQ::Fellowship::Member target_member;
	if (!FellowshipRepository::GetMember(database, leader->CharacterID(), leader_member) || !IsLeader(leader_member)) {
		leader->Message(Chat::Fellowship, "You must be the fellowship leader to remove members.");
		return false;
	}

	if (!FellowshipRepository::GetMember(database, character_id, target_member) || target_member.fellowship_id != leader_member.fellowship_id) {
		leader->Message(Chat::Fellowship, "That character is not in your fellowship.");
		return false;
	}

	if (target_member.character_id == leader_member.character_id) {
		leader->Message(Chat::Fellowship, "Use the Leave button to leave your fellowship.");
		return false;
	}

	FellowshipRepository::DeleteMember(database, character_id);
	leader->Message(Chat::Fellowship, "%s has been removed from your fellowship.", target_member.name.c_str());
	LogFellowship(
		"Fellowship [{}] removed member [{}:{}] by leader [{}:{}]",
		leader_member.fellowship_id,
		target_member.name,
		target_member.character_id,
		leader->GetCleanName(),
		leader->CharacterID()
	);
	if (auto target = entity_list.GetClientByCharID(character_id)) {
		target->Message(Chat::Fellowship, "You have been removed from your fellowship.");
		SendEmptyFellowshipPacket(target, leader_member.fellowship_id);
	} else {
		QueueCrossZoneFellowshipWindowRefresh(character_id, leader_member.fellowship_id);
	}

	SendFellowshipWindowToOnlineMembers(leader_member.fellowship_id);
	return true;
}

bool FellowshipManager::PromoteMember(Client* leader, uint32 character_id)
{
	if (!leader || !RuleB(Fellowship, Enable)) {
		return false;
	}

	EQ::Fellowship::Member leader_member;
	EQ::Fellowship::Member target_member;
	if (!FellowshipRepository::GetMember(database, leader->CharacterID(), leader_member) || !IsLeader(leader_member)) {
		leader->Message(Chat::Fellowship, "You must be the fellowship leader to promote members.");
		return false;
	}

	if (!FellowshipRepository::GetMember(database, character_id, target_member) || target_member.fellowship_id != leader_member.fellowship_id) {
		leader->Message(Chat::Fellowship, "That character is not in your fellowship.");
		return false;
	}

	if (target_member.character_id == leader_member.character_id) {
		leader->MessageString(Chat::Fellowship, FELLOWSHIP_ALREADY_LEADER);
		return true;
	}

	if (!FellowshipRepository::SetLeader(database, leader_member.fellowship_id, character_id)) {
		leader->Message(Chat::Fellowship, "Unable to promote %s.", target_member.name.c_str());
		return false;
	}

	leader->Message(Chat::Fellowship, "%s is now the fellowship leader.", target_member.name.c_str());
	LogFellowship(
		"Fellowship [{}] promoted member [{}:{}] to leader by [{}:{}]",
		leader_member.fellowship_id,
		target_member.name,
		target_member.character_id,
		leader->GetCleanName(),
		leader->CharacterID()
	);
	if (auto target = entity_list.GetClientByCharID(character_id)) {
		target->Message(Chat::Fellowship, "You are now the fellowship leader.");
	}

	SendFellowshipWindowToOnlineMembers(leader_member.fellowship_id);
	return true;
}

bool FellowshipManager::UpdateMOTD(Client* client, const std::string& motd)
{
	if (!client || !RuleB(Fellowship, Enable)) {
		return false;
	}

	EQ::Fellowship::Member member;
	if (!FellowshipRepository::GetMember(database, client->CharacterID(), member)) {
		client->MessageString(Chat::Fellowship, FELLOWSHIP_NOT_MEMBER);
		return false;
	}

	if (!IsLeader(member)) {
		client->Message(Chat::Fellowship, "You must be the fellowship leader to update the MOTD.");
		return false;
	}

	auto stored_motd = motd;
	if (stored_motd.size() > 255) {
		stored_motd.resize(255);
	}

	if (!FellowshipRepository::SetMOTD(database, member.fellowship_id, stored_motd)) {
		client->Message(Chat::Fellowship, "Unable to update your fellowship MOTD.");
		return false;
	}

	client->Message(Chat::Fellowship, "Your fellowship MOTD has been updated.");
	LogFellowship(
		"Fellowship [{}] MOTD updated by [{}:{}] length [{}]",
		member.fellowship_id,
		client->GetCleanName(),
		client->CharacterID(),
		stored_motd.size()
	);
	SendFellowshipWindowToOnlineMembers(member.fellowship_id);
	return true;
}

bool FellowshipManager::IsClientInFellowship(Client* client, uint32 fellowship_id)
{
	if (!client || fellowship_id == 0 || !RuleB(Fellowship, Enable)) {
		return false;
	}

	EQ::Fellowship::Member member;
	return FellowshipRepository::GetMember(database, client->CharacterID(), member) && member.fellowship_id == fellowship_id;
}

uint32 FellowshipManager::GetClientFellowshipID(Client* client)
{
	if (!client || !RuleB(Fellowship, Enable)) {
		return 0;
	}

	EQ::Fellowship::Member member;
	return FellowshipRepository::GetMember(database, client->CharacterID(), member) ? member.fellowship_id : 0;
}

bool FellowshipManager::SendFellowshipMessage(Client* sender, uint8 language, uint8 lang_skill, const char* message)
{
	if (!sender || !message || !RuleB(Fellowship, Enable)) {
		return false;
	}

	EQ::Fellowship::Member member;
	if (!FellowshipRepository::GetMember(database, sender->CharacterID(), member)) {
		sender->MessageString(Chat::Fellowship, FELLOWSHIP_NOT_MEMBER);
		return false;
	}

	if (!worldserver.SendChannelMessage(sender, nullptr, ChatChannel_Fellowship, member.fellowship_id, language, lang_skill, message)) {
		sender->Message(Chat::Fellowship, "Error: World server disconnected");
		return false;
	}

	LogFellowshipDetail(
		"Fellowship [{}] chat sender [{}:{}] language [{}] skill [{}] message_length [{}]",
		member.fellowship_id,
		sender->GetCleanName(),
		sender->CharacterID(),
		language,
		lang_skill,
		std::strlen(message)
	);
	return true;
}

bool FellowshipManager::ToggleExpSharing(Client* client, uint32 character_id)
{
	if (!client || !RuleB(Fellowship, Enable)) {
		return false;
	}
	if (!RuleB(Fellowship, EnableVitality)) {
		client->Message(Chat::Fellowship, "Fellowship XP sharing is disabled on this server.");
		SendFellowshipWindow(client);
		return false;
	}

	EQ::Fellowship::Member actor;
	if (!FellowshipRepository::GetMember(database, client->CharacterID(), actor)) {
		client->MessageString(Chat::Fellowship, FELLOWSHIP_NOT_MEMBER);
		return false;
	}

	if (character_id == 0) {
		character_id = client->CharacterID();
	}

	EQ::Fellowship::Member target;
	if (!FellowshipRepository::GetMember(database, character_id, target) || target.fellowship_id != actor.fellowship_id) {
		client->Message(Chat::Fellowship, "Please select a fellowship member.");
		return false;
	}

	if (target.character_id != actor.character_id && !IsLeader(actor)) {
		client->Message(Chat::Fellowship, "Only the fellowship leader can change another member's XP sharing.");
		return false;
	}

	LoadAndCapMemberVitality(entity_list.GetClientByCharID(target.character_id), target);

	const bool next_state = !target.exp_sharing_enabled;
	if (next_state && IsVitalityCapped(target)) {
		client->Message(Chat::Fellowship, "%s's fellowship vitality is capped.", target.name.c_str());
		SendFellowshipWindow(client);
		return false;
	}

	if (!FellowshipRepository::SetExpSharing(database, target.character_id, next_state)) {
		client->Message(Chat::Fellowship, "Unable to update fellowship XP sharing.");
		return false;
	}

	target.exp_sharing_enabled = next_state;
	client->Message(Chat::Fellowship, "%s is now %s fellowship XP.", target.name.c_str(), next_state ? "sharing" : "not sharing");
	LogFellowship(
		"Fellowship [{}] XP sharing [{}] for [{}:{}] changed by [{}:{}]",
		actor.fellowship_id,
		next_state ? "enabled" : "disabled",
		target.name,
		target.character_id,
		client->GetCleanName(),
		client->CharacterID()
	);
	if (target.character_id != client->CharacterID()) {
		if (auto target_client = entity_list.GetClientByCharID(target.character_id)) {
			target_client->Message(Chat::Fellowship, "Your fellowship XP sharing has been %s.", next_state ? "enabled" : "disabled");
		}
	}

	SendFellowshipWindowToOnlineMembers(actor.fellowship_id);
	return true;
}

void FellowshipManager::BankKillVitality(Client* client, uint64 normal_exp, uint64 aa_exp)
{
	if (!client || !RuleB(Fellowship, Enable) || !RuleB(Fellowship, EnableVitality) || (normal_exp == 0 && aa_exp == 0)) {
		LogFellowshipDetail(
			"Skipped fellowship vitality banking client [{}:{}] enable [{}] vitality_enable [{}] normal [{}] aa [{}]",
			client ? client->GetCleanName() : "nullptr",
			client ? client->CharacterID() : 0,
			RuleB(Fellowship, Enable),
			RuleB(Fellowship, EnableVitality),
			normal_exp,
			aa_exp
		);
		return;
	}

	EQ::Fellowship::Member member;
	if (!FellowshipRepository::GetMember(database, client->CharacterID(), member)) {
		LogFellowshipDetail(
			"Skipped fellowship vitality banking client [{}:{}]: client is not in a fellowship",
			client->GetCleanName(),
			client->CharacterID()
		);
		return;
	}

	if (member.exp_sharing_enabled && !RuleB(Fellowship, VitalityBankWhileSharing)) {
		LogFellowshipDetail(
			"Skipped fellowship vitality banking client [{}:{}]: XP sharing is enabled and Fellowship:VitalityBankWhileSharing is disabled",
			client->GetCleanName(),
			client->CharacterID()
		);
		return;
	}

	const CharacterDataRepository::FellowshipVitality caps = {GetNormalVitalityCap(client), GetAAVitalityCap()};
	const auto bank_percent = std::max<int32>(0, RuleI(Fellowship, VitalityBankPercent));
	const auto calculate_credit = [bank_percent](uint64 amount, uint64 cap) {
		const auto credit = std::floor(static_cast<long double>(amount) * (bank_percent / 100.0L));
		return static_cast<uint64>(std::min(credit, static_cast<long double>(cap)));
	};
	const CharacterDataRepository::FellowshipVitality credit = {
		calculate_credit(normal_exp, caps.normal), calculate_credit(aa_exp, caps.aa)
	};
	if (credit.normal == 0 && credit.aa == 0) {
		return;
	}

	if (CharacterDataRepository::AddFellowshipVitality(database, member.character_id, credit, caps)) {
		SendVitalityUpdate(client);
		LogFellowshipDetail(
			"Fellowship [{}] member [{}:{}] banked kill vitality up to [{}] normal and [{}] AA",
			member.fellowship_id,
			client->GetCleanName(),
			client->CharacterID(),
			credit.normal,
			credit.aa
		);
	}
}

bool FellowshipManager::ApplyVitalityToKillExperience(Client* client, uint64& normal_exp, uint64& aa_exp, uint64 normal_bonus_limit, uint64 aa_bonus_limit)
{
	if (!client || !RuleB(Fellowship, Enable) || !RuleB(Fellowship, EnableVitality) || (normal_exp == 0 && aa_exp == 0)) {
		return false;
	}

	EQ::Fellowship::Member member;
	if (!FellowshipRepository::GetMember(database, client->CharacterID(), member)) {
		return false;
	}
	member.level = client->GetLevel();

	const auto sharers_for_max_bonus = std::max<int32>(1, RuleI(Fellowship, VitalitySharersForMaxBonus));
	uint64 normal_bonus_remaining = CalculateVitalityBonusCap(normal_exp, RuleI(Fellowship, VitalityMaxNormalBonusPercent));
	uint64 aa_bonus_remaining = CalculateVitalityBonusCap(aa_exp, RuleI(Fellowship, VitalityMaxAABonusPercent));
	normal_bonus_remaining = std::min(normal_bonus_remaining, normal_bonus_limit);
	aa_bonus_remaining = std::min(aa_bonus_remaining, aa_bonus_limit);

	if (normal_bonus_remaining == 0 && aa_bonus_remaining == 0) {
		return false;
	}

	auto members = FellowshipRepository::GetMembers(database, member.fellowship_id);
	std::vector<EQ::Fellowship::Member> eligible_donors;
	uint64 normal_bonus = 0;
	uint64 aa_bonus = 0;
	bool refresh_window = false;

	for (auto& donor : members) {
		if (donor.character_id == member.character_id || !donor.exp_sharing_enabled) {
			continue;
		}

		if (!IsFellowshipExperienceLevelEligible(donor.level, member.level)) {
			LogFellowshipDetail(
				"Skipped fellowship vitality donor [{}:{}] for killer [{}:{}]: level eligibility failed donor_level [{}] killer_level [{}]",
				donor.name,
				donor.character_id,
				client->GetCleanName(),
				client->CharacterID(),
				donor.level,
				member.level
			);
			continue;
		}

		LoadMemberVitality(donor);
		if (donor.vitality_normal == 0 && donor.vitality_aa == 0) {
			FellowshipRepository::SetExpSharing(database, donor.character_id, false);
			donor.exp_sharing_enabled = false;
			refresh_window = true;
			LogFellowship(
				"Fellowship [{}] XP sharing auto-disabled for [{}:{}]; vitality depleted before sharing",
				member.fellowship_id,
				donor.name,
				donor.character_id
			);
			continue;
		}

		eligible_donors.push_back(donor);
	}

	const uint64 normal_participants = std::count_if(
		eligible_donors.begin(),
		eligible_donors.end(),
		[](const EQ::Fellowship::Member& donor) { return donor.vitality_normal > 0; }
	);
	const uint64 aa_participants = std::count_if(
		eligible_donors.begin(),
		eligible_donors.end(),
		[](const EQ::Fellowship::Member& donor) { return donor.vitality_aa > 0; }
	);

	const uint64 sharers_for_max_bonus_u64 = static_cast<uint64>(sharers_for_max_bonus);
	if (normal_participants < sharers_for_max_bonus_u64) {
		normal_bonus_remaining = DivideRoundUp(normal_bonus_remaining * normal_participants, sharers_for_max_bonus_u64);
	}

	if (aa_participants < sharers_for_max_bonus_u64) {
		aa_bonus_remaining = DivideRoundUp(aa_bonus_remaining * aa_participants, sharers_for_max_bonus_u64);
	}

	uint64 normal_donors_remaining = normal_participants;
	uint64 aa_donors_remaining = aa_participants;

	for (auto& donor : eligible_donors) {
		if (normal_bonus_remaining == 0 && aa_bonus_remaining == 0) {
			break;
		}

		const uint64 old_normal = donor.vitality_normal;
		const uint64 old_aa = donor.vitality_aa;
		const bool normal_donor_available = donor.vitality_normal > 0 && normal_donors_remaining > 0;
		const bool aa_donor_available = donor.vitality_aa > 0 && aa_donors_remaining > 0;
		const uint64 donor_normal_bonus = normal_donor_available ?
			std::min(donor.vitality_normal, DivideRoundUp(normal_bonus_remaining, normal_donors_remaining)) :
			0;
		const uint64 donor_aa_bonus = aa_donor_available ?
			std::min(donor.vitality_aa, DivideRoundUp(aa_bonus_remaining, aa_donors_remaining)) :
			0;

		if (normal_donor_available) {
			--normal_donors_remaining;
		}

		if (aa_donor_available) {
			--aa_donors_remaining;
		}

		if (donor_normal_bonus == 0 && donor_aa_bonus == 0) {
			continue;
		}

		const uint64 donor_normal_drain = CalculateVitalityDrain(donor.vitality_normal, donor_normal_bonus);
		const uint64 donor_aa_drain = CalculateVitalityDrain(donor.vitality_aa, donor_aa_bonus);
		if (!CharacterDataRepository::TrySpendFellowshipVitality(database, donor.character_id, donor_normal_drain, donor_aa_drain)) {
			LogFellowshipDetail(
				"Skipped fellowship vitality donor [{}:{}] for killer [{}:{}]: atomic spend failed normal_drain [{}] aa_drain [{}]",
				donor.name,
				donor.character_id,
				client->GetCleanName(),
				client->CharacterID(),
				donor_normal_drain,
				donor_aa_drain
			);
			continue;
		}

		LoadMemberVitality(donor);
		normal_bonus += donor_normal_bonus;
		aa_bonus += donor_aa_bonus;
		normal_bonus_remaining -= donor_normal_bonus;
		aa_bonus_remaining -= donor_aa_bonus;

		if (donor.vitality_normal == 0 && donor.vitality_aa == 0) {
			FellowshipRepository::SetExpSharing(database, donor.character_id, false);
			donor.exp_sharing_enabled = false;
			refresh_window = true;
			LogFellowship(
				"Fellowship [{}] XP sharing auto-disabled for [{}:{}]; vitality depleted by sharing",
				member.fellowship_id,
				donor.name,
				donor.character_id
			);
		}

		if (auto donor_client = entity_list.GetClientByCharID(donor.character_id)) {
			auto& pp = donor_client->GetPP();
			pp.fellowship_vitality_normal = donor.vitality_normal;
			pp.fellowship_vitality_aa = donor.vitality_aa;
			SendVitalityUpdate(donor_client);
		} else {
			QueueCrossZoneVitalityRefresh(donor.character_id);
		}

		LogFellowship(
			"Fellowship [{}] donor [{}:{}] shared vitality with killer [{}:{}] normal [{} -> {}] aa [{} -> {}] applied_normal [{}] applied_aa [{}] drained_normal [{}] drained_aa [{}] normal_donors_remaining [{}] aa_donors_remaining [{}]",
			member.fellowship_id,
			donor.name,
			donor.character_id,
			client->GetCleanName(),
			client->CharacterID(),
			old_normal,
			donor.vitality_normal,
			old_aa,
			donor.vitality_aa,
			donor_normal_bonus,
			donor_aa_bonus,
			donor_normal_drain,
			donor_aa_drain,
			normal_donors_remaining,
			aa_donors_remaining
		);
	}

	if (normal_bonus == 0 && aa_bonus == 0) {
		LogFellowshipDetail(
			"Fellowship [{}] applied no shared vitality to [{}:{}]; requested_normal_remaining [{}] requested_aa_remaining [{}]",
			member.fellowship_id,
			client->GetCleanName(),
			client->CharacterID(),
			normal_bonus_remaining,
			aa_bonus_remaining
		);
		if (refresh_window) {
			SendFellowshipWindowToOnlineMembers(member.fellowship_id);
		}
		return false;
	}

	normal_exp += normal_bonus;
	aa_exp += aa_bonus;
	LogFellowship(
		"Fellowship [{}] applied shared vitality to [{}:{}] normal_bonus [{}] aa_bonus [{}] final_normal_gain [{}] final_aa_gain [{}] sharers_for_max_bonus [{}] max_normal_bonus_percent [{}] max_aa_bonus_percent [{}] drain_percent_per_kill [{:.2f}]",
		member.fellowship_id,
		client->GetCleanName(),
		client->CharacterID(),
		normal_bonus,
		aa_bonus,
		normal_exp,
		aa_exp,
		sharers_for_max_bonus,
		RuleI(Fellowship, VitalityMaxNormalBonusPercent),
		RuleI(Fellowship, VitalityMaxAABonusPercent),
		RuleR(Fellowship, VitalityDrainPercentPerKill)
	);

	SendVitalityUpdate(client);
	if (refresh_window) {
		SendFellowshipWindowToOnlineMembers(member.fellowship_id);
	}

	return true;
}

bool FellowshipManager::GetVitality(Client* client, uint64& normal_vitality, uint64& normal_cap, uint64& aa_vitality, uint64& aa_cap)
{
	normal_vitality = 0;
	normal_cap = 0;
	aa_vitality = 0;
	aa_cap = 0;

	if (!client || !RuleB(Fellowship, Enable) || !RuleB(Fellowship, EnableVitality)) {
		return false;
	}

	EQ::Fellowship::Member member;
	if (!FellowshipRepository::GetMember(database, client->CharacterID(), member)) {
		return false;
	}

	LoadAndCapMemberVitality(client, member);

	normal_vitality = member.vitality_normal;
	normal_cap = member.vitality_normal_cap;
	aa_vitality = member.vitality_aa;
	aa_cap = member.vitality_aa_cap;
	return true;
}

bool FellowshipManager::RefreshClientVitality(Client* client, bool send_window)
{
	if (!client || !RuleB(Fellowship, Enable) || !RuleB(Fellowship, EnableVitality)) {
		return false;
	}

	EQ::Fellowship::Member member;
	if (!FellowshipRepository::GetMember(database, client->CharacterID(), member)) {
		return false;
	}

	LoadAndCapMemberVitality(client, member);
	SendVitalityUpdate(client);
	if (send_window) {
		SendFellowshipWindow(client);
	}

	LogFellowshipDetail(
		"Refreshed fellowship vitality for [{}:{}] from database normal [{}] aa [{}] send_window [{}]",
		client->GetCleanName(),
		client->CharacterID(),
		member.vitality_normal,
		member.vitality_aa,
		send_window
	);
	return true;
}

void FellowshipManager::SendVitalityUpdate(Client* client)
{
	if (!client) {
		return;
	}

	if (client->ClientVersion() != EQ::versions::ClientVersion::RoF2) {
		return;
	}

	uint64 normal_vitality = 0;
	uint64 normal_cap = 0;
	uint64 aa_vitality = 0;
	uint64 aa_cap = 0;
	GetVitality(client, normal_vitality, normal_cap, aa_vitality, aa_cap);

	EQApplicationPacket outapp(OP_FellowshipVitalityUpdate, sizeof(FellowshipVitalityUpdate_Struct));
	auto* vitality = reinterpret_cast<FellowshipVitalityUpdate_Struct*>(outapp.pBuffer);
	vitality->normal_vitality = normal_vitality;
	vitality->normal_vitality_cap = normal_cap;
	vitality->aa_vitality = static_cast<uint32>(std::min<uint64>(aa_vitality, std::numeric_limits<uint32>::max()));
	vitality->unknown020 = 0;
	vitality->aa_vitality_cap = static_cast<uint32>(std::min<uint64>(aa_cap, std::numeric_limits<uint32>::max()));
	client->QueuePacket(&outapp);
	LogFellowshipDetail(
		"Sent fellowship vitality update to [{}:{}] normal [{}/{}] aa [{}/{}]",
		client->GetCleanName(),
		client->CharacterID(),
		normal_vitality,
		normal_cap,
		aa_vitality,
		aa_cap
	);
}

bool FellowshipManager::GetActiveCamp(Client* client, EQ::Fellowship::ActiveCamp& camp)
{
	if (!client || !RuleB(Fellowship, Enable)) {
		return false;
	}

	EQ::Fellowship::Member member;
	if (!FellowshipRepository::GetMember(database, client->CharacterID(), member)) {
		return false;
	}

	if (!FellowshipRepository::GetActiveCamp(database, member.fellowship_id, camp)) {
		return false;
	}

	const uint32 now = static_cast<uint32>(time(nullptr));
	return !CampHasExpired(camp, now);
}

bool FellowshipManager::CreateCamp(Client* client, uint32 camp_type_or_item_id)
{
	if (!client || !RuleB(Fellowship, Enable)) {
		return false;
	}

	EQ::Fellowship::Member member;
	if (!FellowshipRepository::GetMember(database, client->CharacterID(), member)) {
		client->MessageString(Chat::Fellowship, FELLOWSHIP_NOT_MEMBER);
		return false;
	}

	EQ::Fellowship::CampType camp_type;
	if (!ResolveCampType(camp_type_or_item_id, camp_type)) {
		LogFellowship(
			"Fellowship camp create failed for [{}:{}]: unresolved camp type/item [{}]",
			client->GetCleanName(),
			client->CharacterID(),
			camp_type_or_item_id
		);
		client->Message(Chat::Fellowship, "You can't create a campfire for some reason. Perhaps your wood is wet?");
		return false;
	}

	EQ::Fellowship::ActiveCamp existing_camp;
	if (FellowshipRepository::GetActiveCamp(database, member.fellowship_id, existing_camp)) {
		const uint32 now = static_cast<uint32>(time(nullptr));
		if (!CampHasExpired(existing_camp, now)) {
			LogFellowshipDetail(
				"Fellowship [{}] camp create denied for [{}:{}]: camp already active camp_type [{}] expires_at [{}]",
				member.fellowship_id,
				client->GetCleanName(),
				client->CharacterID(),
				existing_camp.camp_type_id,
				existing_camp.expires_at
			);
			client->Message(Chat::Fellowship, "Your fellowship already has a campsite.");
			SendFellowshipWindow(client);
			return false;
		}
		if (!FellowshipRepository::DeleteActiveCamp(database, existing_camp)) {
			return false;
		}
	}

	const auto nearby_members = GetNearbyFellowshipMembers(
		member.fellowship_id,
		client->GetPosition(),
		static_cast<float>(RuleI(Fellowship, CampCreateNearbyDistance))
	);
	const uint32 average_level = GetFellowshipAverageLevel(nearby_members);
	if (!ClientMeetsCampLevelRequirements(client, camp_type, average_level, true)) {
		return false;
	}

	if (!ValidateEmpoweredCampRuntime(client, camp_type)) {
		return false;
	}

	if (!ClientHasCampSupplies(client, camp_type, true)) {
		return false;
	}

	const uint32 nearby_member_count = static_cast<uint32>(nearby_members.size());
	if (nearby_member_count < static_cast<uint32>(RuleI(Fellowship, CampCreateNearbyMembersRequired))) {
		LogFellowshipDetail(
			"Fellowship [{}] camp create denied for [{}:{}]: nearby_members [{}] required [{}] distance [{}]",
			member.fellowship_id,
			client->GetCleanName(),
			client->CharacterID(),
			nearby_member_count,
			RuleI(Fellowship, CampCreateNearbyMembersRequired),
			RuleI(Fellowship, CampCreateNearbyDistance)
		);
		client->MessageString(Chat::Fellowship, FELLOWSHIP_CAMP_NOT_ENOUGH);
		return false;
	}

	if (!IsCampPlacementFlat(client)) {
		LogFellowshipDetail(
			"Fellowship [{}] camp create denied for [{}:{}]: ground too steep at [{:.2f}, {:.2f}, {:.2f}]",
			member.fellowship_id,
			client->GetCleanName(),
			client->CharacterID(),
			client->GetX(),
			client->GetY(),
			client->GetZ()
		);
		client->Message(Chat::Fellowship, "The ground here is too steep to camp.");
		return false;
	}

	const uint32 now = static_cast<uint32>(time(nullptr));
	EQ::Fellowship::ActiveCamp camp;
	camp.fellowship_id = member.fellowship_id;
	camp.camp_type_id = camp_type.id;
	camp.zone_id = zone ? zone->GetZoneID() : 0;
	camp.instance_id = zone ? zone->GetInstanceID() : 0;
	camp.x = client->GetX();
	camp.y = client->GetY();
	camp.z = client->GetZ();
	camp.heading = client->GetHeading();
	camp.created_at = now;
	const uint32 duration = GetCampDurationSeconds(camp_type);
	camp.expires_at = duration > 0 ? now + duration : 0;
	camp.placed_by_character_id = client->CharacterID();
	camp.location_label = zone ? zone->GetLongName() : "";

	if (!EnsureCampRuntimeNPC(camp, camp_type, false)) {
		client->Message(Chat::Fellowship, "That fellowship camp could not be created because its campfire could not be spawned.");
		LogFellowship(
			"Fellowship camp type [{}] [{}] failed to spawn runtime npc type [{}] in zone [{}] instance [{}]",
			camp_type.id,
			camp_type.name,
			camp_type.aura_npc_type_id,
			camp.zone_id,
			camp.instance_id
		);
		return false;
	}

	if (!FellowshipRepository::InsertActiveCamp(database, camp)) {
		DespawnCampAuraNPC(camp);
		client->Message(Chat::Fellowship, "You can't create a campfire for some reason. Perhaps your wood is wet?");
		LogFellowship(
			"Fellowship [{}] failed to persist camp type [{}] [{}] placed by [{}:{}]",
			member.fellowship_id,
			camp_type.id,
			camp_type.name,
			client->GetCleanName(),
			client->CharacterID()
		);
		return false;
	}

	ConsumeCampSupplies(client, camp_type);
	LogFellowship(
		"Fellowship [{}] created camp type [{}] [{}] by [{}:{}] zone [{}] instance [{}] at [{:.2f}, {:.2f}, {:.2f}, {:.2f}] expires_at [{}] aura_spawn_id [{}]",
		member.fellowship_id,
		camp_type.id,
		camp_type.name,
		client->GetCleanName(),
		client->CharacterID(),
		camp.zone_id,
		camp.instance_id,
		camp.x,
		camp.y,
		camp.z,
		camp.heading,
		camp.expires_at,
		camp.aura_spawn_id
	);
	SendFellowshipWindowToOnlineMembers(member.fellowship_id);
	return true;
}

bool FellowshipManager::DestroyCamp(Client* client)
{
	if (!client || !RuleB(Fellowship, Enable)) {
		return false;
	}

	EQ::Fellowship::Member member;
	if (!FellowshipRepository::GetMember(database, client->CharacterID(), member)) {
		client->MessageString(Chat::Fellowship, FELLOWSHIP_NOT_MEMBER);
		return false;
	}

	EQ::Fellowship::ActiveCamp camp;
	if (!FellowshipRepository::GetActiveCamp(database, member.fellowship_id, camp)) {
		client->MessageString(Chat::Fellowship, FELLOWSHIP_NO_CAMPSITE);
		return false;
	}

	EQ::Fellowship::CampType camp_type;
	ResolveCampType(camp.camp_type_id, camp_type);
	LogFellowship(
		"Fellowship [{}] destroy camp requested by [{}:{}] camp type [{}] [{}]",
		member.fellowship_id,
		client->GetCleanName(),
		client->CharacterID(),
		camp.camp_type_id,
		camp_type.name
	);
	return DeleteCampRuntime(camp, camp_type);
}

bool FellowshipManager::CreateCampByNameOrID(Client* client, const std::string& camp_name_or_id)
{
	if (!client) {
		return false;
	}

	if (!RuleB(Fellowship, Enable) || !RuleB(Fellowship, AllowCampfireBuffCommand)) {
		client->Message(Chat::Fellowship, "The fellowship camp creation command is not enabled on this server.");
		return false;
	}

	EQ::Fellowship::CampType camp_type;
	if (!ResolveCampTypeByNameOrID(camp_name_or_id, camp_type)) {
		client->Message(
			Chat::Fellowship,
			"No enabled fellowship camp matches '%s'. Use the exact camp name or its listed ID.",
			camp_name_or_id.c_str()
		);
		return false;
	}

	LogFellowship(
		"Fellowship camp creation command from [{}:{}] resolved [{}] to camp type [{}] [{}]",
		client->GetCleanName(),
		client->CharacterID(),
		camp_name_or_id,
		camp_type.id,
		camp_type.name
	);
	return CreateCamp(client, camp_type.id);
}

void FellowshipManager::Process()
{
	if (!RuleB(Fellowship, Enable) || !zone || !fellowship_camp_process_timer.Check()) {
		return;
	}

	fellowship_camp_process_timer.Start(RuleI(Fellowship, CampProcessIntervalMS));
	const uint32 now = static_cast<uint32>(time(nullptr));
	auto camps = FellowshipRepository::ListActiveCampsInZone(database, zone->GetZoneID(), zone->GetInstanceID());
	if (!camps) {
		return;
	}

	std::unordered_map<uint16, uint32> active_runtime_entities;
	for (auto& camp : *camps) {
		EQ::Fellowship::CampType camp_type;
		if (!ResolveCampType(camp.camp_type_id, camp_type)) {
			LogFellowship(
				"Deleting fellowship [{}] active camp with unresolved camp type [{}]",
				camp.fellowship_id,
				camp.camp_type_id
			);
			DeleteCampRuntime(camp, camp_type);
			continue;
		}

		if (CampHasExpired(camp, now)) {
			LogFellowship(
				"Fellowship [{}] camp type [{}] [{}] expired at [{}]",
				camp.fellowship_id,
				camp_type.id,
				camp_type.name,
				camp.expires_at
			);
			DeleteCampRuntime(camp, camp_type);
			continue;
		}

		const uint32 maintain_required = RuleI(Fellowship, CampMembersRequiredToMaintain);
		if (maintain_required > 0) {
			const uint32 maintain_nearby = static_cast<uint32>(GetNearbyFellowshipMembers(
				camp.fellowship_id,
				glm::vec4(camp.x, camp.y, camp.z, camp.heading),
				static_cast<float>(RuleI(Fellowship, CampMaintainNearbyDistance))
			).size());

			if (maintain_nearby < maintain_required) {
				if (camp.rapid_decay_expires_at == 0) {
					camp.rapid_decay_started_at = now;
					camp.rapid_decay_expires_at = now + RuleI(Fellowship, CampRapidDecaySeconds);
					FellowshipRepository::UpdateActiveCampRuntime(database, camp);
					LogFellowship(
						"Fellowship [{}] camp type [{}] [{}] rapid decay started nearby [{}] required [{}] expires_at [{}]",
						camp.fellowship_id,
						camp_type.id,
						camp_type.name,
						maintain_nearby,
						maintain_required,
						camp.rapid_decay_expires_at
					);
				}
			}
			else if (camp.rapid_decay_expires_at != 0 || camp.rapid_decay_started_at != 0) {
				camp.rapid_decay_started_at = 0;
				camp.rapid_decay_expires_at = 0;
				FellowshipRepository::UpdateActiveCampRuntime(database, camp);
				LogFellowship(
					"Fellowship [{}] camp type [{}] [{}] rapid decay cleared nearby [{}] required [{}]",
					camp.fellowship_id,
					camp_type.id,
					camp_type.name,
					maintain_nearby,
					maintain_required
				);
			}
		}

		if (!EnsureCampRuntimeNPC(camp, camp_type, true)) {
			LogFellowship(
				"Fellowship camp type [{}] [{}] failed to spawn runtime npc type [{}] during process in zone [{}] instance [{}]",
				camp_type.id,
				camp_type.name,
				camp_type.aura_npc_type_id,
				camp.zone_id,
				camp.instance_id
			);
			continue;
		}

		if (camp.aura_spawn_id != 0) {
			active_runtime_entities.emplace(static_cast<uint16>(camp.aura_spawn_id), camp.fellowship_id);
		}
		ProcessCampAura(camp, camp_type);
	}

	// A remote destruction removes the row. Only its owning zone can despawn the entity.
	for (const auto& [entity_id, npc] : entity_list.GetNPCList()) {
		if (!npc || !npc->EntityVariableExists(FellowshipCampRuntimeEntityVariable)) {
			continue;
		}

		const auto id = Strings::ToUnsignedInt(npc->GetEntityVariable(FellowshipCampRuntimeEntityVariable));
		const auto camp = active_runtime_entities.find(entity_id);
		if (camp == active_runtime_entities.end() || camp->second != id) {
			npc->RemoveAllAuras();
			npc->Depop(false);
		}
	}
}

void FellowshipManager::SendCampList(Client* client, uint32 category, bool show_all)
{
	if (!client || !RuleB(Fellowship, Enable)) {
		return;
	}

	EQ::Fellowship::Member member;
	if (!FellowshipRepository::GetMember(database, client->CharacterID(), member)) {
		client->MessageString(Chat::Fellowship, FELLOWSHIP_NOT_MEMBER);
		return;
	}

	auto camps = FellowshipRepository::ListCampTypes(content_db, category, show_all);
	std::vector<uint32> camp_type_ids;
	camp_type_ids.reserve(camps.size());
	for (const auto& camp : camps) {
		camp_type_ids.push_back(camp.id);
	}

	std::unordered_map<uint32, std::vector<EQ::Fellowship::CampRequirement>> requirements_by_camp_id;
	for (const auto& requirement : FellowshipRepository::ListCampRequirements(content_db, camp_type_ids)) {
		requirements_by_camp_id[requirement.camp_type_id].push_back(requirement);
	}

	const auto nearby_members = GetNearbyFellowshipMembers(
		member.fellowship_id,
		client->GetPosition(),
		static_cast<float>(RuleI(Fellowship, CampCreateNearbyDistance))
	);
	const uint32 average_level = GetFellowshipAverageLevel(nearby_members);
	std::unordered_map<uint32, uint32> item_count_cache;
	std::unordered_map<uint32, bool> availability_by_camp_id;
	auto camp_available = [&](const EQ::Fellowship::CampType& camp_type) {
		const auto cached_availability = availability_by_camp_id.find(camp_type.id);
		if (cached_availability != availability_by_camp_id.end()) {
			return cached_availability->second;
		}

		bool available = ClientMeetsCampLevelRequirements(client, camp_type, average_level, false);
		const auto requirements = requirements_by_camp_id.find(camp_type.id);
		if (available && camp_type.empowered && requirements == requirements_by_camp_id.end()) {
			available = false;
		}

		if (available && requirements != requirements_by_camp_id.end()) {
			for (const auto& requirement : requirements->second) {
				if (requirement.item_id == 0 || requirement.item_count == 0) {
					continue;
				}

				auto item_count = item_count_cache.find(requirement.item_id);
				if (item_count == item_count_cache.end()) {
					item_count = item_count_cache.emplace(requirement.item_id, client->CountItem(requirement.item_id)).first;
				}

				if (item_count->second < requirement.item_count) {
					available = false;
					break;
				}
			}
		}

		availability_by_camp_id[camp_type.id] = available;
		return available;
	};

	if (!show_all) {
		camps.erase(
			std::remove_if(
				camps.begin(),
				camps.end(),
				[&camp_available](const EQ::Fellowship::CampType& camp_type) {
					return !camp_available(camp_type);
				}
			),
			camps.end()
		);
	}

	if (camps.empty()) {
		EQ::Fellowship::CampType camp;
		camp.id = FellowshipHonorCampTypeID;
		camp.name = "Fellowship of Honor";
		camp.create_item_id = FellowshipHonorCampItemID;
		camps.push_back(camp);
	}

	if (RuleB(Fellowship, AllowCampfireBuffCommand)) {
		for (auto& camp : camps) {
			camp.name = fmt::format("[{}] {}", camp.id, camp.name);
		}
	}

	size_t payload_size = sizeof(uint32);
	for (const auto& camp : camps) {
		payload_size += sizeof(uint32) * 2 + sizeof(uint8) + camp.name.size() + 1;
	}

	std::vector<uint8> payload(payload_size);
	uint32 count = static_cast<uint32>(camps.size());
	size_t offset = 0;
	std::memcpy(payload.data() + offset, &count, sizeof(count));
	offset += sizeof(count);

	for (const auto& camp : camps) {
		const uint32 camp_type_id = camp.id;
		const uint32 camp_reference_id = camp.description_dbstr_id;
		const uint8 available = camp_available(camp) ? 1 : 0;
		payload[offset++] = available;
		std::memcpy(payload.data() + offset, &camp_type_id, sizeof(camp_type_id));
		offset += sizeof(camp_type_id);
		std::memcpy(payload.data() + offset, &camp_reference_id, sizeof(camp_reference_id));
		offset += sizeof(camp_reference_id);
		std::memcpy(payload.data() + offset, camp.name.c_str(), camp.name.size() + 1);
		offset += camp.name.size() + 1;
	}

	LogFellowshipDetail(
		"Sending fellowship camp list category [{}] show_all [{}] count [{}] size [{}] to [{}]",
		category,
		show_all,
		count,
		payload.size(),
		client->GetCleanName()
	);

	auto outapp = new EQApplicationPacket(OP_FellowshipUpdateAltResponse, payload.data(), static_cast<uint32>(payload.size()));
	client->QueuePacket(outapp);
	safe_delete(outapp);
}

void FellowshipManager::SendFellowshipWindow(Client* client, uint32 previous_fellowship_id)
{
	if (!client || !RuleB(Fellowship, Enable)) {
		return;
	}

	EQ::Fellowship::Member member;
	if (!FellowshipRepository::GetMember(database, client->CharacterID(), member)) {
		if (previous_fellowship_id != 0) {
			SendEmptyFellowshipPacket(client, previous_fellowship_id);
		}
		return;
	}

	FellowshipRepository::UpdateMemberPresence(
		database,
		client->CharacterID(),
		client->GetLevel(),
		client->GetClass(),
		zone->GetZoneID(),
		zone->GetInstanceID()
	);

	EQ::Fellowship::Fellowship fellowship;
	if (!FellowshipRepository::GetFellowship(database, member.fellowship_id, fellowship)) {
		return;
	}

	const auto members = FellowshipRepository::GetMembers(database, member.fellowship_id);

	if (RuleB(Fellowship, SendInferredPacket)) {
		SendInferredFellowshipPacket(client, fellowship, members);
	}

	if (RuleB(Fellowship, PopupFallback)) {
		const auto text = BuildMemberListWindowText(fellowship, members);
		client->SendPopupToClient("Fellowship", text.c_str());
	}
}

void FellowshipManager::SendFellowshipWindowToOnlineMembers(uint32 fellowship_id)
{
	if (!RuleB(Fellowship, Enable)) {
		return;
	}

	EQ::Fellowship::Fellowship fellowship;
	if (!FellowshipRepository::GetFellowship(database, fellowship_id, fellowship)) {
		return;
	}

	const auto members = FellowshipRepository::GetMembers(database, fellowship_id);
	for (const auto& member : members) {
		if (auto client = entity_list.GetClientByCharID(member.character_id)) {
			if (RuleB(Fellowship, SendInferredPacket)) {
				SendInferredFellowshipPacket(client, fellowship, members);
			}

			if (RuleB(Fellowship, PopupFallback)) {
				const auto text = BuildMemberListWindowText(fellowship, members);
				client->SendPopupToClient("Fellowship", text.c_str());
			}
		} else {
			QueueCrossZoneFellowshipWindowRefresh(member.character_id);
		}
	}
}

EQ::Fellowship::Member FellowshipManager::BuildMember(Client* client, uint32 fellowship_id, uint8 rank, uint32 joined_at)
{
	EQ::Fellowship::Member member;
	member.fellowship_id = fellowship_id;
	member.character_id = client->CharacterID();
	member.name = client->GetCleanName();
	member.level = client->GetLevel();
	member.class_id = client->GetClass();
	member.zone_id = zone->GetZoneID();
	member.instance_id = zone->GetInstanceID();
	member.rank = rank;
	member.joined_at = joined_at;
	member.last_seen = joined_at;
	member.last_join_time = joined_at;
	LoadAndCapMemberVitality(client, member);
	return member;
}

bool FellowshipManager::ValidateInvite(Client* leader, Client* invitee, bool notify_leader)
{
	if (!leader || !invitee || !RuleB(Fellowship, Enable)) {
		return false;
	}

	EQ::Fellowship::Member leader_member;
	if (!FellowshipRepository::GetMember(database, leader->CharacterID(), leader_member) || !IsLeader(leader_member)) {
		if (notify_leader) {
			leader->Message(Chat::Fellowship, "You must be the fellowship leader to invite members.");
		}
		return false;
	}

	if (leader->CharacterID() == invitee->CharacterID()) {
		if (notify_leader) {
			leader->MessageString(Chat::Fellowship, FELLOWSHIP_ALREADY_IN);
		}
		return false;
	}

	if (leader->GetZoneID() != invitee->GetZoneID() || leader->GetInstanceID() != invitee->GetInstanceID()) {
		if (notify_leader) {
			leader->Message(Chat::Fellowship, "%s must be in your zone to join your fellowship.", invitee->GetCleanName());
		}
		return false;
	}

	EQ::Fellowship::Member existing;
	if (FellowshipRepository::GetMember(database, invitee->CharacterID(), existing)) {
		if (notify_leader) {
			leader->MessageString(Chat::Fellowship, FELLOWSHIP_ALREADY_IN);
		}
		return false;
	}

	if (FellowshipRepository::CountMembers(database, leader_member.fellowship_id) >= GetConfiguredMaxFellowshipMembers()) {
		if (notify_leader) {
			leader->MessageString(Chat::Fellowship, FELLOWSHIP_FULL);
		}
		return false;
	}

	return true;
}

bool FellowshipManager::IsLeader(const EQ::Fellowship::Member& member)
{
	return member.rank == static_cast<uint8>(EQ::Fellowship::MemberRank::Leader);
}

void FellowshipManager::SendNativeInvite(Client* leader, Client* invitee)
{
	if (!leader || !invitee) {
		return;
	}

	std::vector<uint8> payload(1080, 0);
	const uint32 leader_entity_id = leader->GetID();
	const uint32 invitee_entity_id = invitee->GetID();

	WriteFellowshipActionDWord(payload, 0x00, FellowshipInviteAction);
	WriteFellowshipActionDWord(payload, 0x04, leader_entity_id);
	WriteFellowshipActionDWord(payload, 0x08, invitee_entity_id);
	WriteFellowshipActionDWord(payload, 0x0c, leader_entity_id);
	WriteFellowshipActionDWord(payload, 0x18, leader_entity_id);

	LogFellowshipDetail(
		"Prepared native fellowship invite action leader [{}:{}] invitee [{}:{}]",
		leader->GetCleanName(),
		leader_entity_id,
		invitee->GetCleanName(),
		invitee_entity_id
	);

	QueueFellowshipPayload(invitee, OP_FellowshipInvite, "rof2-native/invite", payload);
}

void FellowshipManager::SendEmptyFellowshipPacket(Client* client, uint32 fellowship_id)
{
	if (!client || !RuleB(Fellowship, Enable) || !RuleB(Fellowship, SendInferredPacket)) {
		return;
	}

	RoF2FellowshipNativeUpdate_Struct rof2_native_payload{};
	rof2_native_payload.fellowship.version = 5;
	rof2_native_payload.fellowship.fellowship_id = static_cast<int32>(fellowship_id);
	QueueFellowshipPayload(client, OP_FellowshipUpdateResponse, "rof2-native/empty", rof2_native_payload);
}

void FellowshipManager::SendInferredFellowshipPacket(Client* client, const EQ::Fellowship::Fellowship& fellowship, const std::vector<EQ::Fellowship::Member>& members)
{
	const auto member_count = std::min<size_t>(members.size(), FellowshipMaxMembers);
	const auto layout_mode = RuleI(Fellowship, NativePacketLayout);
	const auto opcode_mode = RuleI(Fellowship, NativeResponseOpcode);
	const bool vitality_enabled = RuleB(Fellowship, EnableVitality);
	const auto* leader_name = member_count > 0 ? members.front().name.c_str() : fellowship.name.c_str();

	EQLibFellowshipUpdate_Struct eqlib_payload{};
	eqlib_payload.version = 5;
	eqlib_payload.fellowship_id = static_cast<int32>(fellowship.id);
	eqlib_payload.members = static_cast<int32>(member_count);
	eqlib_payload.unknown_083c = 1;
	strn0cpy(eqlib_payload.fellowship_name, fellowship.name.c_str(), sizeof(eqlib_payload.fellowship_name));
	strn0cpy(eqlib_payload.motd, fellowship.motd.c_str(), sizeof(eqlib_payload.motd));

	EQCoreFellowshipUpdate_Struct eqcore_payload{};
	eqcore_payload.version = 5;
	eqcore_payload.fellowship_id = fellowship.id;
	eqcore_payload.members = static_cast<uint32>(member_count);
	eqcore_payload.unknown_083c = 1;
	strn0cpy(eqcore_payload.leader, leader_name, sizeof(eqcore_payload.leader));
	strn0cpy(eqcore_payload.motd, fellowship.motd.c_str(), sizeof(eqcore_payload.motd));

	LiveFellowshipUpdate_Struct live_payload{};
	live_payload.fellowship_id = fellowship.id;
	live_payload.members = static_cast<uint32>(member_count);
	strn0cpy(live_payload.motd, fellowship.motd.c_str(), sizeof(live_payload.motd));

	for (size_t i = 0; i < member_count; ++i) {
		auto member = members[i];
		auto online_client = entity_list.GetClientByCharID(member.character_id);
		LoadAndCapMemberVitality(online_client, member);

		const bool online = online_client != nullptr || member.zone_id != 0;
		const uint32 display_zone_id = online_client ? zone->GetZoneID() : (online ? member.zone_id : 0);
		const uint16 display_instance_id = online_client ? zone->GetInstanceID() : (online ? member.instance_id : 0);
		const auto last_on = static_cast<uint32>(member.last_seen);
		const auto live_rank = IsLeader(member) ? 2 : 1;
		const uint8 sharing_enabled = vitality_enabled && member.exp_sharing_enabled;
		const uint8 sharing_capped = vitality_enabled && IsVitalityCapped(member);

		auto& eqlib_member = eqlib_payload.fellowship_members[i];
		eqlib_member.unique_entity_id = member.character_id;
		strn0cpy(eqlib_member.name, member.name.c_str(), sizeof(eqlib_member.name));
		eqlib_member.zone_id = static_cast<int32>(display_zone_id);
		eqlib_member.level = static_cast<int32>(member.level);
		eqlib_member.class_id = static_cast<int32>(member.class_id);
		eqlib_member.last_on = static_cast<int32>(last_on);

		auto& eqcore_member = eqcore_payload.fellowship_members[i];
		eqcore_member.unique_entity_id = member.character_id;
		strn0cpy(eqcore_member.name, member.name.c_str(), sizeof(eqcore_member.name));
		eqcore_member.zone_id = static_cast<uint16>(std::min<uint32>(display_zone_id, MaxUInt16Value));
		eqcore_member.instance_id = static_cast<uint16>(std::min<uint32>(display_instance_id, MaxUInt16Value));
		eqcore_member.level = member.level;
		eqcore_member.class_id = member.class_id;
		eqcore_member.last_on = last_on;

		strn0cpy(eqlib_payload.player_handles[i], member.name.c_str(), sizeof(eqlib_payload.player_handles[i]));
		eqlib_payload.exp_sharing_enabled[i] = sharing_enabled;
		eqlib_payload.shared_exp_capped[i] = sharing_capped;
		eqlib_payload.offline_mode[i] = 0;

		strn0cpy(eqcore_payload.player_handles[i], member.name.c_str(), sizeof(eqcore_payload.player_handles[i]));
		eqcore_payload.exp_sharing_enabled[i] = sharing_enabled;
		eqcore_payload.shared_exp_capped[i] = sharing_capped;
		eqcore_payload.offline_mode[i] = 0;

		auto& live_member = live_payload.fellowship_members[i];
		live_member.rank = live_rank;
		live_member.unique_entity_id = member.character_id;
		live_member.class_id = member.class_id;
		strn0cpy(live_member.name, member.name.c_str(), sizeof(live_member.name));
		live_member.zone_id = display_zone_id;
		live_member.level = member.level;
	}

	RoF2FellowshipNativeUpdate_Struct rof2_native_payload{};
	rof2_native_payload.fellowship = eqlib_payload;
	FillRoF2FellowshipCampData(fellowship.id, rof2_native_payload.camp);

	const bool send_all_layouts = layout_mode == 5;
	const bool send_eqlib = layout_mode == 1 || layout_mode == 3 || send_all_layouts;
	const bool send_eqcore = layout_mode == 2 || layout_mode == 3 || send_all_layouts;
	const bool send_live = layout_mode == 4 || send_all_layouts;
	const bool send_primary_opcode = opcode_mode == 1 || opcode_mode == 3 || opcode_mode == 5;
	const bool send_request_opcode = opcode_mode == 4 || opcode_mode == 5;

	if (send_eqlib && send_primary_opcode) {
		QueueFellowshipPayload(client, OP_FellowshipUpdateResponse, "rof2-native/primary", rof2_native_payload);
	}

	if (send_eqlib && send_request_opcode) {
		QueueFellowshipPayload(client, OP_FellowshipUpdate, "rof2-native/request", rof2_native_payload);
	}

	if (send_eqcore && send_primary_opcode) {
		QueueFellowshipPayload(client, OP_FellowshipUpdateResponse, "eq-core/primary", eqcore_payload);
	}

	if (send_eqcore && send_request_opcode) {
		QueueFellowshipPayload(client, OP_FellowshipUpdate, "eq-core/request", eqcore_payload);
	}

	if (send_live && send_primary_opcode) {
		QueueFellowshipPayload(client, OP_FellowshipUpdateResponse, "live-capture/primary", live_payload);
	}

	if (send_live && send_request_opcode) {
		QueueFellowshipPayload(client, OP_FellowshipUpdate, "live-capture/request", live_payload);
	}
}

std::string FellowshipManager::BuildMemberListWindowText(const EQ::Fellowship::Fellowship& fellowship, const std::vector<EQ::Fellowship::Member>& members)
{
	std::ostringstream out;
	out << "<c \"#FFFF00\">" << fellowship.name << "</c><br>";
	if (!fellowship.motd.empty()) {
		out << "MOTD: " << fellowship.motd << "<br>";
	}

	out << "<br><c \"#9EBBFF\">Name - Lvl - Class - Rank - Zone - Last Seen</c><br>";
	for (const auto& member : members) {
		const auto rank = IsLeader(member) ? "Leader" : "Member";
		const auto online = entity_list.GetClientByCharID(member.character_id) != nullptr;
		const auto last_seen = online ? std::string("Online") : fmt::format("{} seconds ago", static_cast<uint32>(time(nullptr)) - member.last_seen);
		const char* zone_name = member.zone_id ? ZoneName(member.zone_id, true) : "Unknown";

		out
			<< member.name
			<< " - " << static_cast<uint32>(member.level)
			<< " - " << GetClassIDName(member.class_id)
			<< " - " << rank
			<< " - " << zone_name
			<< " - " << last_seen
			<< "<br>";
	}

	return out.str();
}
