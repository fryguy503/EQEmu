#ifndef EQEMU_GUILD_BANNER_REPOSITORY_H
#define EQEMU_GUILD_BANNER_REPOSITORY_H

#include "../database.h"
#include "../guild_banner.h"
#include "../mysql_request_result.h"

#include <cstdlib>
#include <fmt/format.h>
#include <optional>
#include <string_view>
#include <vector>

class GuildBannerRepository {
public:
	static bool Get(Database& db, uint32 guild_id, GuildBanner::State& state)
	{
		auto result = db.QueryDatabase(fmt::format("{} WHERE b.guild_id = {}", Select, guild_id));
		if (!result.Success()) {
			return false;
		}

		state = result.RowCount() ? ReadState(result.begin()) : GuildBanner::State{.guild_id = guild_id};
		return true;
	}

	static std::optional<std::vector<GuildBanner::State>> InZone(Database& db, uint32 zone_id, uint16 instance_id)
	{
		auto result = db.QueryDatabase(fmt::format(
			"{} WHERE b.zone_id = {} AND b.instance_id = {}", Select, zone_id, instance_id
		));
		if (!result.Success()) {
			return std::nullopt;
		}

		std::vector<GuildBanner::State> banners;
		banners.reserve(result.RowCount());
		for (auto row = result.begin(); row != result.end(); ++row) {
			banners.push_back(ReadState(row));
		}
		return banners;
	}

	static std::vector<GuildBanner::Type> ListTypes(Database& db)
	{
		auto result = db.QueryDatabase(
			"SELECT id, name, description_id, category, material_item_id, material_count, "
			"dye_item_id, dye_count, aura_spell_id, duration_seconds FROM guild_banner_types "
			"WHERE enabled = 1 ORDER BY category, display_order, id"
		);

		std::vector<GuildBanner::Type> types;
		types.reserve(result.RowCount());
		for (auto row = result.begin(); row != result.end(); ++row) {
			types.push_back({
				.id = Unsigned(row[0]),
				.name = row[1],
				.description_id = Unsigned(row[2]),
				.category = Unsigned(row[3]),
				.material_item_id = Unsigned(row[4]),
				.material_count = Unsigned(row[5]),
				.dye_item_id = Unsigned(row[6]),
				.dye_count = Unsigned(row[7]),
				.aura_spell_id = Unsigned(row[8]),
				.duration_seconds = Unsigned(row[9])
			});
		}
		return types;
	}

	static uint8 GetZonePolicy(Database& db, uint32 zone_id, uint16 version, uint8 default_policy)
	{
		auto result = db.QueryDatabase(fmt::format(
			"SELECT policy FROM guild_banner_zone_policy WHERE zone_id = {} AND version IN (-1, {}) "
			"ORDER BY version DESC LIMIT 1",
			zone_id, version
		));
		if (!result.Success()) {
			return 0;
		}

		if (!result.RowCount()) {
			return default_policy;
		}

		const auto policy = Unsigned(result.begin()[0]);
		return policy <= 2 ? static_cast<uint8>(policy) : 0;
	}

	static bool SaveDesign(Database& db, uint32 guild_id, const GuildBanner::Design& design, uint64 expected_revision)
	{
		if (expected_revision == 0 && !Ensure(db, guild_id)) {
			return false;
		}

		return Write(db, guild_id, expected_revision, fmt::format(
			"b.background = {}, b.emblem = {}, b.background_color = {}, b.emblem_color = {}, "
			"b.design_changes = LEAST(b.design_changes + 1, 6)",
			design.background, design.emblem, design.background_color, design.emblem_color
		));
	}

	static bool Plant(Database& db, const GuildBanner::State& banner, uint64 expected_revision, uint32 now)
	{
		if (!GuildBanner::AllowsPlacement(banner.zone_id)) {
			return false;
		}
		if (expected_revision == 0 && !Ensure(db, banner.guild_id)) {
			return false;
		}

		return Write(db, banner.guild_id, expected_revision, fmt::format(
			"b.kit_id = {}, b.zone_id = {}, b.instance_id = {}, b.x = {}, b.y = {}, b.z = {}, b.heading = {}, "
			"b.expires_at = {}, b.rapid_decay_at = 0, b.enhancement_kit_id = {}, b.enhancement_expires_at = {}, "
			"b.plant_generation = {}",
			banner.kit_id, banner.zone_id, banner.instance_id, banner.x, banner.y, banner.z, banner.heading,
			banner.expires_at, banner.enhancement_kit_id, banner.enhancement_expires_at, expected_revision + 1
		), fmt::format(
			" AND (b.zone_id IN (0, {}) OR b.expires_at <= {} OR (b.rapid_decay_at <> 0 AND b.rapid_decay_at <= {}))",
			Zones::POKNOWLEDGE, now, now
		));
	}

	static bool Remove(Database& db, uint32 guild_id, uint64 expected_revision)
	{
		return Write(db, guild_id, expected_revision, fmt::format(
			"b.kit_id = {}, b.zone_id = 0, b.instance_id = 0, b.x = 0, b.y = 0, b.z = 0, b.heading = 0, "
			"b.expires_at = 0, b.rapid_decay_at = 0, b.plant_generation = 0",
			GuildBanner::InvalidKitID
		), " AND b.zone_id <> 0");
	}

	static bool SetRapidDecay(Database& db, uint32 guild_id, uint64 expected_revision, uint32 rapid_decay_at)
	{
		return Write(db, guild_id, expected_revision, fmt::format("b.rapid_decay_at = {}", rapid_decay_at),
			" AND b.zone_id <> 0");
	}

	static bool DeleteGuild(Database& db, uint32 guild_id)
	{
		// Guild IDs can be reused after disband. Remove the state and owner together.
		return db.QueryDatabase(fmt::format(
			"DELETE g, b FROM guilds g LEFT JOIN guild_banners b ON b.guild_id = g.id WHERE g.id = {}",
			guild_id
		)).Success();
	}

private:
	static constexpr const char* Select =
		"SELECT b.guild_id, b.kit_id, b.zone_id, b.instance_id, b.x, b.y, b.z, b.heading, "
		"b.expires_at, b.rapid_decay_at, b.enhancement_kit_id, b.enhancement_expires_at, "
		"b.revision, b.plant_generation, b.design_changes, b.background, b.emblem, b.background_color, b.emblem_color "
		"FROM guild_banners b INNER JOIN guilds g ON g.id = b.guild_id";

	static uint32 Unsigned(const char* value)
	{
		return static_cast<uint32>(std::strtoul(value, nullptr, 10));
	}

	static GuildBanner::State ReadState(MySQLRequestRow& row)
	{
		return {
			.guild_id = Unsigned(row[0]),
			.kit_id = Unsigned(row[1]),
			.zone_id = Unsigned(row[2]),
			.instance_id = static_cast<uint16>(Unsigned(row[3])),
			.x = std::strtof(row[4], nullptr),
			.y = std::strtof(row[5], nullptr),
			.z = std::strtof(row[6], nullptr),
			.heading = std::strtof(row[7], nullptr),
			.expires_at = Unsigned(row[8]),
			.rapid_decay_at = Unsigned(row[9]),
			.enhancement_kit_id = Unsigned(row[10]),
			.enhancement_expires_at = Unsigned(row[11]),
			.revision = std::strtoull(row[12], nullptr, 10),
			.plant_generation = std::strtoull(row[13], nullptr, 10),
			.design_changes = Unsigned(row[14]),
			.design = {Unsigned(row[15]), Unsigned(row[16]), Unsigned(row[17]), Unsigned(row[18])}
		};
	}

	static bool Ensure(Database& db, uint32 guild_id)
	{
		return db.QueryDatabase(fmt::format(
			"INSERT INTO guild_banners (guild_id) SELECT id FROM guilds WHERE id = {} "
			"ON DUPLICATE KEY UPDATE guild_id = VALUES(guild_id)",
			guild_id
		)).Success();
	}

	static bool Write(Database& db, uint32 guild_id, uint64 expected_revision,
		const std::string& assignments, std::string_view restriction = {})
	{
		auto result = db.QueryDatabase(fmt::format(
			"UPDATE guild_banners b INNER JOIN guilds g ON g.id = b.guild_id "
			"SET {}, b.revision = b.revision + 1 WHERE b.guild_id = {} AND b.revision = {}{}",
			assignments, guild_id, expected_revision, restriction
		));
		return result.Success() && result.RowsAffected() == 1;
	}
};

#endif
