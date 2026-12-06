#ifndef EQEMU_FELLOWSHIP_REPOSITORY_H
#define EQEMU_FELLOWSHIP_REPOSITORY_H

#include "../database.h"
#include "../fellowship.h"
#include "../strings.h"

#include <optional>
#include <fmt/format.h>

#include <ctime>
#include <cstdlib>
#include <limits>
#include <string>
#include <vector>

class FellowshipRepository {
public:
	static bool GetFellowship(Database& db, uint32 fellowship_id, EQ::Fellowship::Fellowship& out)
	{
		auto results = db.QueryDatabase(fmt::format(
			"SELECT `id`, `leader_character_id`, `name`, `motd`, `created_at`, `updated_at` "
			"FROM `fellowships` WHERE `id` = {} LIMIT 1",
			fellowship_id
		));

		auto row = results.begin();
		if (results.RowCount() != 1) {
			return false;
		}

		out.id = row[0] ? static_cast<uint32>(strtoul(row[0], nullptr, 10)) : 0;
		out.leader_character_id = row[1] ? static_cast<uint32>(strtoul(row[1], nullptr, 10)) : 0;
		out.name = row[2] ? row[2] : "";
		out.motd = row[3] ? row[3] : "";
		out.created_at = row[4] ? static_cast<uint32>(strtoul(row[4], nullptr, 10)) : 0;
		out.updated_at = row[5] ? static_cast<uint32>(strtoul(row[5], nullptr, 10)) : 0;
		return true;
	}

	static bool GetMember(Database& db, uint32 character_id, EQ::Fellowship::Member& out)
	{
		auto results = db.QueryDatabase(fmt::format(
			"SELECT `fellowship_id`, `character_id`, `name`, `level`, `class_id`, `zone_id`, `instance_id`, "
			"`rank`, `joined_at`, `last_seen`, `last_join_time`, `exp_sharing_enabled` "
			"FROM `fellowship_members` WHERE `character_id` = {} LIMIT 1",
			character_id
		));

		auto row = results.begin();
		if (results.RowCount() != 1) {
			return false;
		}

		out.fellowship_id = row[0] ? static_cast<uint32>(strtoul(row[0], nullptr, 10)) : 0;
		out.character_id = row[1] ? static_cast<uint32>(strtoul(row[1], nullptr, 10)) : 0;
		out.name = row[2] ? row[2] : "";
		out.level = row[3] ? static_cast<uint8>(strtoul(row[3], nullptr, 10)) : 0;
		out.class_id = row[4] ? static_cast<uint8>(strtoul(row[4], nullptr, 10)) : 0;
		out.zone_id = row[5] ? static_cast<uint32>(strtoul(row[5], nullptr, 10)) : 0;
		out.instance_id = row[6] ? static_cast<uint16>(strtoul(row[6], nullptr, 10)) : 0;
		out.rank = row[7] ? static_cast<uint8>(strtoul(row[7], nullptr, 10)) : 0;
		out.joined_at = row[8] ? static_cast<uint32>(strtoul(row[8], nullptr, 10)) : 0;
		out.last_seen = row[9] ? static_cast<uint32>(strtoul(row[9], nullptr, 10)) : 0;
		out.last_join_time = row[10] ? static_cast<uint32>(strtoul(row[10], nullptr, 10)) : 0;
		out.exp_sharing_enabled = row[11] ? atoi(row[11]) != 0 : false;
		return true;
	}

	static std::vector<EQ::Fellowship::Member> GetMembers(Database& db, uint32 fellowship_id)
	{
		std::vector<EQ::Fellowship::Member> members;
		auto results = db.QueryDatabase(fmt::format(
			"SELECT `character_id` FROM `fellowship_members` WHERE `fellowship_id` = {} ORDER BY `rank` DESC, `joined_at` ASC",
			fellowship_id
		));

		for (auto row = results.begin(); row != results.end(); ++row) {
			EQ::Fellowship::Member member;
			if (row[0] && GetMember(db, static_cast<uint32>(strtoul(row[0], nullptr, 10)), member)) {
				members.push_back(member);
			}
		}

		return members;
	}

	static uint32 CountMembers(Database& db, uint32 fellowship_id)
	{
		auto results = db.QueryDatabase(fmt::format(
			"SELECT COUNT(*) FROM `fellowship_members` WHERE `fellowship_id` = {}",
			fellowship_id
		));

		auto row = results.begin();
		return row[0] ? static_cast<uint32>(strtoul(row[0], nullptr, 10)) : 0;
	}

	static uint32 CreateFellowship(Database& db, uint32 leader_character_id, const std::string& name)
	{
		const uint32 now = static_cast<uint32>(time(nullptr));
		auto results = db.QueryDatabase(fmt::format(
			"INSERT INTO `fellowships` (`leader_character_id`, `name`, `created_at`, `updated_at`) "
			"VALUES ({}, '{}', {}, {})",
			leader_character_id,
			Strings::Escape(name),
			now,
			now
		));

		return results.Success() ? static_cast<uint32>(results.LastInsertedID()) : 0;
	}

	static bool SetMOTD(Database& db, uint32 fellowship_id, const std::string& motd)
	{
		return db.QueryDatabase(fmt::format(
			"UPDATE `fellowships` SET `motd` = '{}', `updated_at` = {} WHERE `id` = {}",
			Strings::Escape(motd),
			static_cast<uint32>(time(nullptr)),
			fellowship_id
		)).Success();
	}

	static bool UpsertMember(Database& db, const EQ::Fellowship::Member& member)
	{
		auto results = db.QueryDatabase(fmt::format(
			"REPLACE INTO `fellowship_members` "
			"(`fellowship_id`, `character_id`, `name`, `level`, `class_id`, `zone_id`, `instance_id`, `rank`, `joined_at`, `last_seen`, `last_join_time`, "
			"`exp_sharing_enabled`) "
			"VALUES ({}, {}, '{}', {}, {}, {}, {}, {}, {}, {}, {}, {})",
			member.fellowship_id,
			member.character_id,
			Strings::Escape(member.name),
			member.level,
			member.class_id,
			member.zone_id,
			member.instance_id,
			member.rank,
			member.joined_at,
			member.last_seen,
			member.last_join_time,
			member.exp_sharing_enabled ? 1 : 0
		));

		return results.Success();
	}

	static bool SetExpSharing(Database& db, uint32 character_id, bool enabled)
	{
		return db.QueryDatabase(fmt::format(
			"UPDATE `fellowship_members` SET `exp_sharing_enabled` = {} WHERE `character_id` = {}",
			enabled ? 1 : 0,
			character_id
		)).Success();
	}

	static uint32 GetLastJoinTime(Database& db, uint32 character_id)
	{
		auto results = db.QueryDatabase(fmt::format(
			"SELECT `last_join_time` FROM `fellowship_join_history` WHERE `character_id` = {} LIMIT 1",
			character_id
		));

		auto row = results.begin();
		return results.RowCount() == 1 && row[0] ? static_cast<uint32>(strtoul(row[0], nullptr, 10)) : 0;
	}

	static bool SetLastJoinTime(Database& db, uint32 character_id, uint32 join_time)
	{
		return db.QueryDatabase(fmt::format(
			"REPLACE INTO `fellowship_join_history` (`character_id`, `last_join_time`) VALUES ({}, {})",
			character_id,
			join_time
		)).Success();
	}

	static bool DeleteMember(Database& db, uint32 character_id)
	{
		return db.QueryDatabase(fmt::format(
			"DELETE FROM `fellowship_members` WHERE `character_id` = {}",
			character_id
		)).Success();
	}

	static bool DeleteFellowship(Database& db, uint32 fellowship_id)
	{
		db.QueryDatabase(fmt::format("DELETE FROM `fellowship_camps` WHERE `fellowship_id` = {}", fellowship_id));
		db.QueryDatabase(fmt::format("DELETE FROM `fellowship_members` WHERE `fellowship_id` = {}", fellowship_id));
		return db.QueryDatabase(fmt::format("DELETE FROM `fellowships` WHERE `id` = {}", fellowship_id)).Success();
	}

	static bool GetActiveCamp(Database& db, uint32 fellowship_id, EQ::Fellowship::ActiveCamp& out)
	{
		auto results = db.QueryDatabase(fmt::format(
			"SELECT `fellowship_id`, `camp_type_id`, `zone_id`, `instance_id`, `x`, `y`, `z`, `heading`, "
			"`created_at`, `expires_at`, `rapid_decay_started_at`, `rapid_decay_expires_at`, "
			"`placed_by_character_id`, `aura_spawn_id`, `location_label` "
			"FROM `fellowship_camps` WHERE `fellowship_id` = {} LIMIT 1",
			fellowship_id
		));

		auto row = results.begin();
		if (results.RowCount() != 1) {
			return false;
		}

		out.fellowship_id = row[0] ? static_cast<uint32>(strtoul(row[0], nullptr, 10)) : 0;
		out.camp_type_id = row[1] ? static_cast<uint32>(strtoul(row[1], nullptr, 10)) : 0;
		out.zone_id = row[2] ? static_cast<uint32>(strtoul(row[2], nullptr, 10)) : 0;
		out.instance_id = row[3] ? static_cast<uint16>(strtoul(row[3], nullptr, 10)) : 0;
		out.x = row[4] ? static_cast<float>(std::atof(row[4])) : 0.0f;
		out.y = row[5] ? static_cast<float>(std::atof(row[5])) : 0.0f;
		out.z = row[6] ? static_cast<float>(std::atof(row[6])) : 0.0f;
		out.heading = row[7] ? static_cast<float>(std::atof(row[7])) : 0.0f;
		out.created_at = row[8] ? static_cast<uint32>(strtoul(row[8], nullptr, 10)) : 0;
		out.expires_at = row[9] ? static_cast<uint32>(strtoul(row[9], nullptr, 10)) : 0;
		out.rapid_decay_started_at = row[10] ? static_cast<uint32>(strtoul(row[10], nullptr, 10)) : 0;
		out.rapid_decay_expires_at = row[11] ? static_cast<uint32>(strtoul(row[11], nullptr, 10)) : 0;
		out.placed_by_character_id = row[12] ? static_cast<uint32>(strtoul(row[12], nullptr, 10)) : 0;
		out.aura_spawn_id = row[13] ? static_cast<uint32>(strtoul(row[13], nullptr, 10)) : 0;
		out.location_label = row[14] ? row[14] : "";
		return true;
	}

	static std::vector<EQ::Fellowship::CampType> ListCampTypes(Database& db, uint32 category, bool /*show_all*/)
	{
		std::string filter;
		if (category != 0 && category != std::numeric_limits<uint32>::max()) {
			filter = fmt::format("AND `category` = {} ", category);
		}

		auto results = db.QueryDatabase(fmt::format(
			"SELECT `id`, `name`, `category`, `create_item_id`, `description_dbstr_id`, `description`, "
			"`is_empowered`, `aura_spell_id`, `aura_npc_type_id`, `min_level`, `max_level`, "
			"`min_average_level`, `max_average_level`, `duration_seconds`, `display_order`, `enabled` "
			"FROM `fellowship_camp_types` WHERE `enabled` = 1 {}ORDER BY `display_order`, `name`",
			filter
		));

		std::vector<EQ::Fellowship::CampType> camps;
		camps.reserve(results.RowCount());
		for (auto row = results.begin(); row != results.end(); ++row) {
			EQ::Fellowship::CampType camp;
			camp.id = row[0] ? static_cast<uint32>(strtoul(row[0], nullptr, 10)) : 0;
			camp.name = row[1] ? row[1] : "";
			camp.category = row[2] ? static_cast<uint32>(strtoul(row[2], nullptr, 10)) : 0;
			camp.create_item_id = row[3] ? static_cast<uint32>(strtoul(row[3], nullptr, 10)) : 0;
			camp.description_dbstr_id = row[4] ? static_cast<uint32>(strtoul(row[4], nullptr, 10)) : 0;
			camp.description = row[5] ? row[5] : "";
			camp.empowered = row[6] && atoi(row[6]) != 0;
			camp.aura_spell_id = row[7] ? static_cast<int32>(atoi(row[7])) : 0;
			camp.aura_npc_type_id = row[8] ? static_cast<uint32>(strtoul(row[8], nullptr, 10)) : 0;
			camp.min_level = row[9] ? static_cast<uint8>(strtoul(row[9], nullptr, 10)) : 0;
			camp.max_level = row[10] ? static_cast<uint8>(strtoul(row[10], nullptr, 10)) : 0;
			camp.min_average_level = row[11] ? static_cast<uint8>(strtoul(row[11], nullptr, 10)) : 0;
			camp.max_average_level = row[12] ? static_cast<uint8>(strtoul(row[12], nullptr, 10)) : 0;
			camp.duration_seconds = row[13] ? static_cast<uint32>(strtoul(row[13], nullptr, 10)) : 0;
			camp.display_order = row[14] ? static_cast<uint32>(strtoul(row[14], nullptr, 10)) : 0;
			camp.enabled = row[15] && atoi(row[15]) != 0;
			camps.push_back(camp);
		}

		return camps;
	}

	static bool GetCampType(Database& db, uint32 camp_type_id, EQ::Fellowship::CampType& out)
	{
		auto results = db.QueryDatabase(fmt::format(
			"SELECT `id`, `name`, `category`, `create_item_id`, `description_dbstr_id`, `description`, "
			"`is_empowered`, `aura_spell_id`, `aura_npc_type_id`, `min_level`, `max_level`, "
			"`min_average_level`, `max_average_level`, `duration_seconds`, `display_order`, `enabled` "
			"FROM `fellowship_camp_types` WHERE `id` = {} AND `enabled` = 1 LIMIT 1",
			camp_type_id
		));

		auto row = results.begin();
		if (results.RowCount() != 1) {
			return false;
		}

		out.id = row[0] ? static_cast<uint32>(strtoul(row[0], nullptr, 10)) : 0;
		out.name = row[1] ? row[1] : "";
		out.category = row[2] ? static_cast<uint32>(strtoul(row[2], nullptr, 10)) : 0;
		out.create_item_id = row[3] ? static_cast<uint32>(strtoul(row[3], nullptr, 10)) : 0;
		out.description_dbstr_id = row[4] ? static_cast<uint32>(strtoul(row[4], nullptr, 10)) : 0;
		out.description = row[5] ? row[5] : "";
		out.empowered = row[6] && atoi(row[6]) != 0;
		out.aura_spell_id = row[7] ? static_cast<int32>(atoi(row[7])) : 0;
		out.aura_npc_type_id = row[8] ? static_cast<uint32>(strtoul(row[8], nullptr, 10)) : 0;
		out.min_level = row[9] ? static_cast<uint8>(strtoul(row[9], nullptr, 10)) : 0;
		out.max_level = row[10] ? static_cast<uint8>(strtoul(row[10], nullptr, 10)) : 0;
		out.min_average_level = row[11] ? static_cast<uint8>(strtoul(row[11], nullptr, 10)) : 0;
		out.max_average_level = row[12] ? static_cast<uint8>(strtoul(row[12], nullptr, 10)) : 0;
		out.duration_seconds = row[13] ? static_cast<uint32>(strtoul(row[13], nullptr, 10)) : 0;
		out.display_order = row[14] ? static_cast<uint32>(strtoul(row[14], nullptr, 10)) : 0;
		out.enabled = row[15] && atoi(row[15]) != 0;
		return true;
	}

	static bool GetCampTypeByCreateItemID(Database& db, uint32 create_item_id, EQ::Fellowship::CampType& out)
	{
		auto results = db.QueryDatabase(fmt::format(
			"SELECT `id` FROM `fellowship_camp_types` WHERE `create_item_id` = {} AND `enabled` = 1 LIMIT 1",
			create_item_id
		));

		auto row = results.begin();
		if (results.RowCount() != 1 || !row[0]) {
			return false;
		}

		return GetCampType(db, static_cast<uint32>(strtoul(row[0], nullptr, 10)), out);
	}

	static bool GetCampTypeByDescriptionDbstrID(Database& db, uint32 description_dbstr_id, EQ::Fellowship::CampType& out)
	{
		auto results = db.QueryDatabase(fmt::format(
			"SELECT `id` FROM `fellowship_camp_types` WHERE `description_dbstr_id` = {} AND `enabled` = 1 LIMIT 1",
			description_dbstr_id
		));

		auto row = results.begin();
		if (results.RowCount() != 1 || !row[0]) {
			return false;
		}

		return GetCampType(db, static_cast<uint32>(strtoul(row[0], nullptr, 10)), out);
	}

	static std::vector<EQ::Fellowship::CampRequirement> ListCampRequirements(Database& db, uint32 camp_type_id)
	{
		auto results = db.QueryDatabase(fmt::format(
			"SELECT `camp_type_id`, `item_id`, `item_count`, `consume` "
			"FROM `fellowship_camp_type_requirements` WHERE `camp_type_id` = {} ORDER BY `item_id`",
			camp_type_id
		));

		std::vector<EQ::Fellowship::CampRequirement> requirements;
		requirements.reserve(results.RowCount());
		for (auto row = results.begin(); row != results.end(); ++row) {
			EQ::Fellowship::CampRequirement requirement;
			requirement.camp_type_id = row[0] ? static_cast<uint32>(strtoul(row[0], nullptr, 10)) : 0;
			requirement.item_id = row[1] ? static_cast<uint32>(strtoul(row[1], nullptr, 10)) : 0;
			requirement.item_count = row[2] ? static_cast<uint32>(strtoul(row[2], nullptr, 10)) : 0;
			requirement.consume = row[3] && atoi(row[3]) != 0;
			requirements.push_back(requirement);
		}

		return requirements;
	}

	static std::vector<EQ::Fellowship::CampRequirement> ListCampRequirements(Database& db, const std::vector<uint32>& camp_type_ids)
	{
		std::string camp_type_id_list;
		for (const auto camp_type_id : camp_type_ids) {
			if (camp_type_id == 0) {
				continue;
			}

			if (!camp_type_id_list.empty()) {
				camp_type_id_list += ",";
			}

			camp_type_id_list += std::to_string(camp_type_id);
		}

		if (camp_type_id_list.empty()) {
			return {};
		}

		auto results = db.QueryDatabase(fmt::format(
			"SELECT `camp_type_id`, `item_id`, `item_count`, `consume` "
			"FROM `fellowship_camp_type_requirements` WHERE `camp_type_id` IN ({}) ORDER BY `camp_type_id`, `item_id`",
			camp_type_id_list
		));

		std::vector<EQ::Fellowship::CampRequirement> requirements;
		requirements.reserve(results.RowCount());
		for (auto row = results.begin(); row != results.end(); ++row) {
			EQ::Fellowship::CampRequirement requirement;
			requirement.camp_type_id = row[0] ? static_cast<uint32>(strtoul(row[0], nullptr, 10)) : 0;
			requirement.item_id = row[1] ? static_cast<uint32>(strtoul(row[1], nullptr, 10)) : 0;
			requirement.item_count = row[2] ? static_cast<uint32>(strtoul(row[2], nullptr, 10)) : 0;
			requirement.consume = row[3] && atoi(row[3]) != 0;
			requirements.push_back(requirement);
		}

		return requirements;
	}

	static bool InsertActiveCamp(Database& db, const EQ::Fellowship::ActiveCamp& camp)
	{
		return db.QueryDatabase(fmt::format(
			"INSERT INTO `fellowship_camps` "
			"(`fellowship_id`, `camp_type_id`, `zone_id`, `instance_id`, `x`, `y`, `z`, `heading`, "
			"`created_at`, `expires_at`, `rapid_decay_started_at`, `rapid_decay_expires_at`, "
			"`placed_by_character_id`, `aura_spawn_id`, `location_label`) "
			"VALUES ({}, {}, {}, {}, {:.3f}, {:.3f}, {:.3f}, {:.3f}, {}, {}, {}, {}, {}, {}, '{}')",
			camp.fellowship_id,
			camp.camp_type_id,
			camp.zone_id,
			camp.instance_id,
			camp.x,
			camp.y,
			camp.z,
			camp.heading,
			camp.created_at,
			camp.expires_at,
			camp.rapid_decay_started_at,
			camp.rapid_decay_expires_at,
			camp.placed_by_character_id,
			camp.aura_spawn_id,
			Strings::Escape(camp.location_label)
		)).Success();
	}

	static std::string ActiveCampMatch(const EQ::Fellowship::ActiveCamp& camp)
	{
		return fmt::format(
			"fellowship_id = {} AND zone_id = {} AND instance_id = {} AND created_at = {} AND placed_by_character_id = {}",
			camp.fellowship_id, camp.zone_id, camp.instance_id, camp.created_at, camp.placed_by_character_id
		);
	}

	static bool UpdateActiveCampRuntime(Database& db, const EQ::Fellowship::ActiveCamp& camp)
	{
		auto result = db.QueryDatabase(fmt::format(
			"UPDATE fellowship_camps SET aura_spawn_id = {}, rapid_decay_started_at = {}, rapid_decay_expires_at = {} WHERE {}",
			camp.aura_spawn_id, camp.rapid_decay_started_at, camp.rapid_decay_expires_at, ActiveCampMatch(camp)
		));
		return result.Success() && result.RowsAffected() != 0;
	}

	static bool DeleteActiveCamp(Database& db, const EQ::Fellowship::ActiveCamp& camp)
	{
		auto result = db.QueryDatabase(fmt::format(
			"DELETE FROM fellowship_camps WHERE {}", ActiveCampMatch(camp)
		));
		return result.Success() && result.RowsAffected() != 0;
	}

	static std::optional<std::vector<EQ::Fellowship::ActiveCamp>> ListActiveCampsInZone(
		Database& db, uint32 zone_id, uint16 instance_id
	)
	{
		auto results = db.QueryDatabase(fmt::format(
			"SELECT `fellowship_id`, `camp_type_id`, `zone_id`, `instance_id`, `x`, `y`, `z`, `heading`, "
			"`created_at`, `expires_at`, `rapid_decay_started_at`, `rapid_decay_expires_at`, "
			"`placed_by_character_id`, `aura_spawn_id`, `location_label` "
			"FROM `fellowship_camps` WHERE `zone_id` = {} AND `instance_id` = {}",
			zone_id,
			instance_id
		));

		if (!results.Success()) {
			return std::nullopt;
		}

		std::vector<EQ::Fellowship::ActiveCamp> camps;
		camps.reserve(results.RowCount());
		for (auto row = results.begin(); row != results.end(); ++row) {
			EQ::Fellowship::ActiveCamp camp;
			camp.fellowship_id = row[0] ? static_cast<uint32>(strtoul(row[0], nullptr, 10)) : 0;
			camp.camp_type_id = row[1] ? static_cast<uint32>(strtoul(row[1], nullptr, 10)) : 0;
			camp.zone_id = row[2] ? static_cast<uint32>(strtoul(row[2], nullptr, 10)) : 0;
			camp.instance_id = row[3] ? static_cast<uint16>(strtoul(row[3], nullptr, 10)) : 0;
			camp.x = row[4] ? static_cast<float>(std::atof(row[4])) : 0.0f;
			camp.y = row[5] ? static_cast<float>(std::atof(row[5])) : 0.0f;
			camp.z = row[6] ? static_cast<float>(std::atof(row[6])) : 0.0f;
			camp.heading = row[7] ? static_cast<float>(std::atof(row[7])) : 0.0f;
			camp.created_at = row[8] ? static_cast<uint32>(strtoul(row[8], nullptr, 10)) : 0;
			camp.expires_at = row[9] ? static_cast<uint32>(strtoul(row[9], nullptr, 10)) : 0;
			camp.rapid_decay_started_at = row[10] ? static_cast<uint32>(strtoul(row[10], nullptr, 10)) : 0;
			camp.rapid_decay_expires_at = row[11] ? static_cast<uint32>(strtoul(row[11], nullptr, 10)) : 0;
			camp.placed_by_character_id = row[12] ? static_cast<uint32>(strtoul(row[12], nullptr, 10)) : 0;
			camp.aura_spawn_id = row[13] ? static_cast<uint32>(strtoul(row[13], nullptr, 10)) : 0;
			camp.location_label = row[14] ? row[14] : "";
			camps.push_back(camp);
		}

		return camps;
	}

	static bool SetLeader(Database& db, uint32 fellowship_id, uint32 character_id)
	{
		const uint32 now = static_cast<uint32>(time(nullptr));
		db.QueryDatabase(fmt::format(
			"UPDATE `fellowship_members` SET `rank` = {} WHERE `fellowship_id` = {}",
			static_cast<uint8>(EQ::Fellowship::MemberRank::Member),
			fellowship_id
		));
		db.QueryDatabase(fmt::format(
			"UPDATE `fellowship_members` SET `rank` = {} WHERE `fellowship_id` = {} AND `character_id` = {}",
			static_cast<uint8>(EQ::Fellowship::MemberRank::Leader),
			fellowship_id,
			character_id
		));
		return db.QueryDatabase(fmt::format(
			"UPDATE `fellowships` SET `leader_character_id` = {}, `updated_at` = {} WHERE `id` = {}",
			character_id,
			now,
			fellowship_id
		)).Success();
	}

	static bool UpdateMemberPresence(Database& db, uint32 character_id, uint8 level, uint8 class_id, uint32 zone_id, uint16 instance_id)
	{
		return db.QueryDatabase(fmt::format(
			"UPDATE `fellowship_members` SET `level` = {}, `class_id` = {}, `zone_id` = {}, `instance_id` = {}, `last_seen` = {} "
			"WHERE `character_id` = {}",
			level,
			class_id,
			zone_id,
			instance_id,
			static_cast<uint32>(time(nullptr)),
			character_id
		)).Success();
	}
};

#endif
