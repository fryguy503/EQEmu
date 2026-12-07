/*	EQEmu: EQEmulator

	Copyright (C) 2001-2026 EQEmu Development Team

	This program is free software; you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation; either version 3 of the License, or
	(at your option) any later version.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program. If not, see <http://www.gnu.org/licenses/>.
*/
#pragma once

#include "common/database/database_update.h"
#include "common/database/fellowship_camp_catalog.h"
#include "common/database/fellowship_component_vendors.h"
#include "common/database/fellowship_insignia_vendor.h"
#include "common/database/guild_banner_catalog.h"
#include "common/database/guild_banner_vendors.h"

#include <vector>

std::vector<ManifestEntry> manifest_entries_custom = {
	ManifestEntry{
		.version = 1,
		.description = "Fellowship membership, join history, and active camps",
		.check = "SELECT 1",
		.condition = "not_empty",
		.sql = R"SQL(
CREATE TABLE IF NOT EXISTS `fellowships` (
	`id` int(10) unsigned NOT NULL AUTO_INCREMENT,
	`leader_character_id` int(10) unsigned NOT NULL DEFAULT 0,
	`name` varchar(64) NOT NULL DEFAULT '',
	`motd` varchar(255) NOT NULL DEFAULT '',
	`created_at` int(10) unsigned NOT NULL DEFAULT 0,
	`updated_at` int(10) unsigned NOT NULL DEFAULT 0,
	PRIMARY KEY (`id`),
	KEY `leader_character_id` (`leader_character_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;

CREATE TABLE IF NOT EXISTS `fellowship_members` (
	`fellowship_id` int(10) unsigned NOT NULL,
	`character_id` int(10) unsigned NOT NULL,
	`name` varchar(64) NOT NULL DEFAULT '',
	`level` tinyint(3) unsigned NOT NULL DEFAULT 0,
	`class_id` tinyint(3) unsigned NOT NULL DEFAULT 0,
	`zone_id` int(10) unsigned NOT NULL DEFAULT 0,
	`instance_id` smallint(5) unsigned NOT NULL DEFAULT 0,
	`rank` tinyint(3) unsigned NOT NULL DEFAULT 0,
	`joined_at` int(10) unsigned NOT NULL DEFAULT 0,
	`last_seen` int(10) unsigned NOT NULL DEFAULT 0,
	`last_join_time` int(10) unsigned NOT NULL DEFAULT 0,
	PRIMARY KEY (`character_id`),
	KEY `fellowship_id` (`fellowship_id`),
	KEY `name` (`name`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;

CREATE TABLE IF NOT EXISTS `fellowship_join_history` (
	`character_id` int(10) unsigned NOT NULL,
	`last_join_time` int(10) unsigned NOT NULL DEFAULT 0,
	PRIMARY KEY (`character_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;

CREATE TABLE IF NOT EXISTS `fellowship_camps` (
	`fellowship_id` int(10) unsigned NOT NULL,
	`camp_type_id` int(10) unsigned NOT NULL DEFAULT 0,
	`zone_id` int(10) unsigned NOT NULL DEFAULT 0,
	`instance_id` smallint(5) unsigned NOT NULL DEFAULT 0,
	`x` float NOT NULL DEFAULT 0,
	`y` float NOT NULL DEFAULT 0,
	`z` float NOT NULL DEFAULT 0,
	`heading` float NOT NULL DEFAULT 0,
	`created_at` int(10) unsigned NOT NULL DEFAULT 0,
	`expires_at` int(10) unsigned NOT NULL DEFAULT 0,
	`rapid_decay_started_at` int(10) unsigned NOT NULL DEFAULT 0,
	`rapid_decay_expires_at` int(10) unsigned NOT NULL DEFAULT 0,
	`placed_by_character_id` int(10) unsigned NOT NULL DEFAULT 0,
	`aura_spawn_id` int(10) unsigned NOT NULL DEFAULT 0,
	`location_label` varchar(128) NOT NULL DEFAULT '',
	PRIMARY KEY (`fellowship_id`),
	KEY `zone_instance` (`zone_id`, `instance_id`),
	KEY `expires_at` (`expires_at`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
)SQL",
		.content_schema_update = false
	},
	ManifestEntry{
		.version = 2,
		.description = "Fellowship experience-sharing preference",
		.check = "SHOW COLUMNS FROM fellowship_members LIKE 'exp_sharing_enabled'",
		.condition = "empty",
		.sql = "ALTER TABLE fellowship_members ADD COLUMN exp_sharing_enabled TINYINT UNSIGNED NOT NULL DEFAULT 0;",
		.content_schema_update = false
	},
	ManifestEntry{
		.version = 3,
		.description = "Fellowship normal vitality",
		.check = "SHOW COLUMNS FROM character_data LIKE 'fellowship_vitality_normal'",
		.condition = "empty",
		.sql = "ALTER TABLE character_data ADD COLUMN fellowship_vitality_normal BIGINT UNSIGNED NOT NULL DEFAULT 0;",
		.content_schema_update = false
	},
	ManifestEntry{
		.version = 4,
		.description = "Fellowship AA vitality",
		.check = "SHOW COLUMNS FROM character_data LIKE 'fellowship_vitality_aa'",
		.condition = "empty",
		.sql = "ALTER TABLE character_data ADD COLUMN fellowship_vitality_aa BIGINT UNSIGNED NOT NULL DEFAULT 0;",
		.content_schema_update = false
	},
	ManifestEntry{
		.version = 5,
		.description = "Fellowship camp catalog and component tables",
		.check = "SELECT 1",
		.condition = "not_empty",
		.sql = R"SQL(
CREATE TABLE IF NOT EXISTS `fellowship_camp_types` (
	`id` int(10) unsigned NOT NULL AUTO_INCREMENT,
	`name` varchar(128) NOT NULL DEFAULT '',
	`category` int(10) unsigned NOT NULL DEFAULT 0,
	`create_item_id` int(10) unsigned NOT NULL DEFAULT 0,
	`description_dbstr_id` int(10) unsigned NOT NULL DEFAULT 0,
	`description` text NULL,
	`is_empowered` tinyint(1) unsigned NOT NULL DEFAULT 0,
	`aura_spell_id` int(11) NOT NULL DEFAULT 0,
	`aura_npc_type_id` int(10) unsigned NOT NULL DEFAULT 0,
	`min_level` tinyint(3) unsigned NOT NULL DEFAULT 0,
	`max_level` tinyint(3) unsigned NOT NULL DEFAULT 0,
	`min_average_level` tinyint(3) unsigned NOT NULL DEFAULT 0,
	`max_average_level` tinyint(3) unsigned NOT NULL DEFAULT 0,
	`duration_seconds` int(10) unsigned NOT NULL DEFAULT 0,
	`display_order` int(10) unsigned NOT NULL DEFAULT 0,
	`enabled` tinyint(1) unsigned NOT NULL DEFAULT 1,
	PRIMARY KEY (`id`),
	KEY `category` (`category`),
	KEY `enabled_display_order` (`enabled`, `display_order`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;

CREATE TABLE IF NOT EXISTS `fellowship_camp_type_requirements` (
	`camp_type_id` int(10) unsigned NOT NULL,
	`item_id` int(10) unsigned NOT NULL,
	`item_count` int(10) unsigned NOT NULL DEFAULT 1,
	`consume` tinyint(1) unsigned NOT NULL DEFAULT 1,
	PRIMARY KEY (`camp_type_id`, `item_id`),
	KEY `item_id` (`item_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;

INSERT IGNORE INTO fellowship_camp_types
  (id, name, category, create_item_id, description_dbstr_id, description, duration_seconds, display_order)
VALUES (1, 'Fellowship of Honor', 1, 1, 41678, 'A basic fellowship camp that requires no components.', 0, 1);
)SQL",
		.content_schema_update = true
	},
	ManifestEntry{
		.version = 6,
		.description = "Fellowship camp recipes, placement actor, and level gates",
		.check = "SELECT 1",
		.condition = "not_empty",
		.sql = FellowshipCampCatalogSql,
		.content_schema_update = true
	},
	ManifestEntry{
		.version = 8,
		.description = "Guild Banner state",
		.check = "SELECT 1",
		.condition = "not_empty",
		.sql = R"SQL(
CREATE TABLE IF NOT EXISTS guild_banners (
	guild_id INT UNSIGNED NOT NULL,
	kit_id INT UNSIGNED NOT NULL DEFAULT 4294967295,
	zone_id INT UNSIGNED NOT NULL DEFAULT 0,
	instance_id SMALLINT UNSIGNED NOT NULL DEFAULT 0,
	x FLOAT NOT NULL DEFAULT 0,
	y FLOAT NOT NULL DEFAULT 0,
	z FLOAT NOT NULL DEFAULT 0,
	heading FLOAT NOT NULL DEFAULT 0,
	expires_at INT UNSIGNED NOT NULL DEFAULT 0,
	rapid_decay_at INT UNSIGNED NOT NULL DEFAULT 0,
	enhancement_kit_id INT UNSIGNED NOT NULL DEFAULT 4294967295,
	enhancement_expires_at INT UNSIGNED NOT NULL DEFAULT 0,
	revision BIGINT UNSIGNED NOT NULL DEFAULT 0,
	plant_generation BIGINT UNSIGNED NOT NULL DEFAULT 0,
	design_changes TINYINT UNSIGNED NOT NULL DEFAULT 0,
	background INT UNSIGNED NOT NULL DEFAULT 0,
	emblem INT UNSIGNED NOT NULL DEFAULT 0,
	background_color INT UNSIGNED NOT NULL DEFAULT 16777215,
	emblem_color INT UNSIGNED NOT NULL DEFAULT 16777215,
	PRIMARY KEY (guild_id),
	KEY zone_instance (zone_id, instance_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
)SQL",
		.content_schema_update = false
	},
	ManifestEntry{
		.version = 9,
		.description = "Guild Banner catalog, placement policy, and actor",
		.check = "SELECT 1",
		.condition = "not_empty",
		.sql = R"SQL(
CREATE TABLE IF NOT EXISTS guild_banner_types (
	id INT UNSIGNED NOT NULL,
	name VARCHAR(127) NOT NULL,
	description_id INT UNSIGNED NOT NULL,
	category TINYINT UNSIGNED NOT NULL,
	material_item_id INT UNSIGNED NOT NULL DEFAULT 0,
	material_count INT UNSIGNED NOT NULL DEFAULT 0,
	dye_item_id INT UNSIGNED NOT NULL DEFAULT 0,
	dye_count INT UNSIGNED NOT NULL DEFAULT 0,
	aura_spell_id INT UNSIGNED NOT NULL DEFAULT 0,
	duration_seconds INT UNSIGNED NOT NULL DEFAULT 3600,
	display_order INT UNSIGNED NOT NULL DEFAULT 0,
	enabled TINYINT UNSIGNED NOT NULL DEFAULT 1,
	PRIMARY KEY (id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS guild_banner_zone_policy (
	zone_id INT UNSIGNED NOT NULL,
	version INT NOT NULL DEFAULT -1,
	policy TINYINT UNSIGNED NOT NULL COMMENT '0 blocked, 1 plant only, 2 plant and travel',
	PRIMARY KEY (zone_id, version)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

START TRANSACTION;
)SQL" + GuildBannerCatalog + R"SQL(
-- Stop on custom content occupying the reserved actor or aura IDs.
DROP TEMPORARY TABLE IF EXISTS tmp_guild_banner_content_guard;
CREATE TEMPORARY TABLE tmp_guild_banner_content_guard (id INT NOT NULL PRIMARY KEY) ENGINE=MEMORY;
INSERT INTO tmp_guild_banner_content_guard VALUES (1);
INSERT INTO tmp_guild_banner_content_guard (id)
SELECT 1
WHERE EXISTS (SELECT 1 FROM npc_types WHERE id = 990002 AND (name <> 'Guild_Banner' OR race <> 553))
	OR EXISTS (
		SELECT 1 FROM spells_new s
		INNER JOIN guild_banner_types b ON b.aura_spell_id = s.id
		WHERE s.id BETWEEN 44300 AND 44917 AND BINARY s.name <> BINARY b.name
	);
DROP TEMPORARY TABLE tmp_guild_banner_content_guard;

INSERT IGNORE INTO npc_types
	(id, name, lastname, level, race, class, bodytype, hp, gender, texture, helmtexture, size, runspeed,
	 aggroradius, assistradius, npc_faction_id, special_abilities, attack_delay, findable,
	 trackable, show_name, untargetable, no_target_hotkey, loottable_id, emoteid)
VALUES (990002, 'Guild_Banner', '', 1, 553, 1, 11, 1000000, 2, 0, 0, 20.0, 0,
	0, 0, 0, '19,1^20,1^24,1^35,1', 30, 0, 0, 1, 1, 1, 0, 0);
INSERT IGNORE INTO guild_banner_types (id, name, description_id, category)
VALUES (40778, 'Standard of Honor', 40778, 1);
COMMIT;
)SQL",
		.content_schema_update = true
	},
	ManifestEntry{
		.version = 10,
		.description = "Guild Banner vendor inventory",
		.check = "SELECT 1",
		.condition = "not_empty",
		.sql = GuildBannerVendorSql,
		.content_schema_update = true
	},
	ManifestEntry{
		.version = 11,
		.description = "Fellowship Insignia registrar in Plane of Knowledge",
		.check = "SELECT 1",
		.condition = "not_empty",
		.sql = FellowshipInsigniaVendorSql,
		.content_schema_update = true
	},
	ManifestEntry{
		.version = 12,
		.description = "Preserve legacy Fellowship normal vitality",
		.check = "SHOW COLUMNS FROM fellowship_members WHERE Field = 'vitality_normal'",
		.condition = "not_empty",
		.sql = R"SQL(
-- The old member column is optional. Keep this batch safe when run directly.
SET @fellowship_legacy_vitality_sql = IF(
    EXISTS (
        SELECT 1 FROM information_schema.columns
        WHERE table_schema = DATABASE()
          AND table_name = 'fellowship_members'
          AND column_name = 'vitality_normal'
    ),
    'UPDATE character_data AS character_row
     JOIN fellowship_members AS legacy_member ON legacy_member.character_id = character_row.id
     SET character_row.fellowship_vitality_normal = legacy_member.vitality_normal
     WHERE legacy_member.vitality_normal > character_row.fellowship_vitality_normal',
    'DO 0'
);
PREPARE copy_fellowship_legacy_vitality FROM @fellowship_legacy_vitality_sql;
EXECUTE copy_fellowship_legacy_vitality;
DEALLOCATE PREPARE copy_fellowship_legacy_vitality;
)SQL",
		.content_schema_update = false
	},
	ManifestEntry{
		.version = 13,
		.description = "Preserve legacy Fellowship AA vitality",
		.check = "SHOW COLUMNS FROM fellowship_members WHERE Field = 'vitality_aa'",
		.condition = "not_empty",
		.sql = R"SQL(
-- The old member column is optional. Keep this batch safe when run directly.
SET @fellowship_legacy_vitality_sql = IF(
    EXISTS (
        SELECT 1 FROM information_schema.columns
        WHERE table_schema = DATABASE()
          AND table_name = 'fellowship_members'
          AND column_name = 'vitality_aa'
    ),
    'UPDATE character_data AS character_row
     JOIN fellowship_members AS legacy_member ON legacy_member.character_id = character_row.id
     SET character_row.fellowship_vitality_aa = legacy_member.vitality_aa
     WHERE legacy_member.vitality_aa > character_row.fellowship_vitality_aa',
    'DO 0'
);
PREPARE copy_fellowship_legacy_vitality FROM @fellowship_legacy_vitality_sql;
EXECUTE copy_fellowship_legacy_vitality;
DEALLOCATE PREPARE copy_fellowship_legacy_vitality;
)SQL",
		.content_schema_update = false
	},
	ManifestEntry{
		.version = 14,
		.description = "Fellowship kit and lumber merchant stock",
		.check = "SELECT 1",
		.condition = "not_empty",
		.sql = FellowshipComponentVendorSql,
		.content_schema_update = true
	},
	ManifestEntry{
		.version = 15,
		.description = "Fellowship camp auras from stock spell templates",
		.check = "SELECT 1",
		.condition = "not_empty",
		.sql = FellowshipCampAuraSpellsSql,
		.content_schema_update = true
	},
	ManifestEntry{
		.version = 16,
		.description = "Guild Banner auras from stock spell templates",
		.check = "SELECT 1",
		.condition = "not_empty",
		.sql = GuildBannerAuraSpells,
		.content_schema_update = true
	},
};
