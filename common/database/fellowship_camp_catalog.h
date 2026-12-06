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

#include <string>

inline const std::string FellowshipCampCatalogSql = std::string{R"SQL(
-- Fellowship production seed data.
-- Consolidates the final camp catalog, component requirements, descriptions, runtime NPC, and level gates.
-- This replaces the earlier exploratory Fellowship optional SQL snippets.



-- Fellowship camp catalog generated from RoF2 camp option data.
-- Aura spell IDs and aura NPC type IDs are intentionally left at 0 until exact spell/NPC mappings are confirmed.
-- Camp type ids: 1=Fellowship of Honor / standard camp; generated empowered camp options start at 2.
-- Category ids: 1=General, 2=Spell Focus, 3=Melee Focus, 4=Statistics, 5=Resistances, 6=Illusions, 7=Buffs.

START TRANSACTION;

-- Preflight: fail before replacing the Fellowship camp seed if this DB is using the reserved IDs for custom data.
DROP TEMPORARY TABLE IF EXISTS `tmp_fellowship_seed_conflict_guard`;
CREATE TEMPORARY TABLE `tmp_fellowship_seed_conflict_guard` (`id` int NOT NULL PRIMARY KEY) ENGINE=Memory;

INSERT INTO `tmp_fellowship_seed_conflict_guard` (`id`)
SELECT 1
FROM `fellowship_camp_types`
WHERE `id` BETWEEN 2 AND 471
	AND `name` NOT LIKE '%Fellowship%'
LIMIT 1;
INSERT INTO `tmp_fellowship_seed_conflict_guard` (`id`)
SELECT 1
FROM `fellowship_camp_types`
WHERE `id` BETWEEN 2 AND 471
	AND `name` NOT LIKE '%Fellowship%'
LIMIT 1;

DELETE FROM `tmp_fellowship_seed_conflict_guard`;
INSERT INTO `tmp_fellowship_seed_conflict_guard` (`id`)
SELECT 1
FROM `npc_types`
WHERE `id` = 990001
	AND `name` <> 'Fellowship_Camp_Aura'
LIMIT 1;
INSERT INTO `tmp_fellowship_seed_conflict_guard` (`id`)
SELECT 1
FROM `npc_types`
WHERE `id` = 990001
	AND `name` <> 'Fellowship_Camp_Aura'
LIMIT 1;

DROP TEMPORARY TABLE IF EXISTS `tmp_fellowship_seed_conflict_guard`;


INSERT INTO `fellowship_camp_types`
	(`id`, `name`, `category`, `create_item_id`, `description_dbstr_id`, `description`, `is_empowered`, `aura_spell_id`, `aura_npc_type_id`, `min_level`, `max_level`, `min_average_level`, `max_average_level`, `duration_seconds`, `display_order`, `enabled`)
VALUES
	(2, 'Initiate''s Fellowship of Anger I', 2, 2, 41200, '+5% Spell Damage (Effect level 20; kit: Aura of Anger; bundle: Red Elm; source price/use: 27.036)', 1, 0, 0, 0, 0, 0, 0, 0, 30001, 1),
	(3, 'Initiate''s Fellowship of Anger II', 2, 3, 41201, '+10% Spell Damage (Effect level 20; kit: Aura of Anger; bundle: Dark Brown Elm; source price/use: 27.823)', 1, 0, 0, 0, 0, 0, 0, 0, 30002, 1),
	(4, 'Initiate''s Fellowship of Anger III', 2, 4, 41202, '+15% Spell Damage (Effect level 20; kit: Aura of Anger; bundle: Light Brown Elm; source price/use: 28.611)', 1, 0, 0, 0, 0, 0, 0, 0, 30003, 1),
	(5, 'Initiate''s Fellowship of Anger IV', 2, 5, 41203, '+20% Spell Damage (Effect level 20; kit: Aura of Anger; bundle: Yellow Elm; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 30004, 1),
	(6, 'Apprentice''s Fellowship of Anger I', 2, 6, 41204, '+5% Spell Damage (Effect level 40; kit: Aura of Anger; bundle: Red Alder; source price/use: 27.823)', 1, 0, 0, 0, 0, 0, 0, 0, 30005, 1),
	(7, 'Apprentice''s Fellowship of Anger II', 2, 7, 41205, '+10% Spell Damage (Effect level 40; kit: Aura of Anger; bundle: Dark Brown Alder; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 30006, 1),
	(8, 'Apprentice''s Fellowship of Anger III', 2, 8, 41206, '+15% Spell Damage (Effect level 40; kit: Aura of Anger; bundle: Light Brown Alder; source price/use: 30.973)', 1, 0, 0, 0, 0, 0, 0, 0, 30007, 1),
	(9, 'Apprentice''s Fellowship of Anger IV', 2, 9, 41207, '+20% Spell Damage (Effect level 40; kit: Aura of Anger; bundle: Yellow Alder; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30008, 1),
	(10, 'Neophyte''s Fellowship of Anger I', 2, 10, 41208, '+5% Spell Damage (Effect level 60; kit: Aura of Anger; bundle: Red Maple; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 30009, 1),
	(11, 'Neophyte''s Fellowship of Anger II', 2, 11, 41209, '+10% Spell Damage (Effect level 60; kit: Aura of Anger; bundle: Dark Brown Maple; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30010, 1),
	(12, 'Neophyte''s Fellowship of Anger III', 2, 12, 41210, '+15% Spell Damage (Effect level 60; kit: Aura of Anger; bundle: Light Brown Maple; source price/use: 35.698)', 1, 0, 0, 0, 0, 0, 0, 0, 30011, 1),
	(13, 'Neophyte''s Fellowship of Anger IV', 2, 13, 41211, '+20% Spell Damage (Effect level 60; kit: Aura of Anger; bundle: Yellow Maple; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30012, 1),
	(14, 'Journeyman''s Fellowship of Anger I', 2, 14, 41212, '+5% Spell Damage (Effect level 65; kit: Aura of Anger; bundle: Red Ash; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30013, 1),
	(15, 'Journeyman''s Fellowship of Anger II', 2, 15, 41213, '+10% Spell Damage (Effect level 65; kit: Aura of Anger; bundle: Dark Brown Ash; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30014, 1),
	(16, 'Journeyman''s Fellowship of Anger III', 2, 16, 41214, '+15% Spell Damage (Effect level 65; kit: Aura of Anger; bundle: Light Brown Ash; source price/use: 45.148)', 1, 0, 0, 0, 0, 0, 0, 0, 30015, 1),
	(17, 'Journeyman''s Fellowship of Anger IV', 2, 17, 41215, '+20% Spell Damage (Effect level 65; kit: Aura of Anger; bundle: Yellow Ash; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 30016, 1),
	(18, 'Adept''s Fellowship of Anger I', 2, 18, 41216, '+5% Spell Damage (Effect level 70; kit: Aura of Anger; bundle: Red Fir; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30017, 1),
	(19, 'Adept''s Fellowship of Anger II', 2, 19, 41217, '+10% Spell Damage (Effect level 70; kit: Aura of Anger; bundle: Dark Brown Fir; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 30018, 1),
	(20, 'Adept''s Fellowship of Anger III', 2, 20, 41218, '+15% Spell Damage (Effect level 70; kit: Aura of Anger; bundle: Light Brown Fir; source price/use: 64.048)', 1, 0, 0, 0, 0, 0, 0, 0, 30019, 1),
	(21, 'Adept''s Fellowship of Anger IV', 2, 21, 41219, '+20% Spell Damage (Effect level 70; kit: Aura of Anger; bundle: Yellow Fir; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 30020, 1),
	(22, 'Expert''s Fellowship of Anger I', 2, 22, 41220, '+5% Spell Damage (Effect level 75; kit: Aura of Anger; bundle: Red Briarwood; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 30021, 1),
	(23, 'Expert''s Fellowship of Anger II', 2, 23, 41221, '+10% Spell Damage (Effect level 75; kit: Aura of Anger; bundle: Dark Brown Briarwood; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 30022, 1),
	(24, 'Expert''s Fellowship of Anger III', 2, 24, 41222, '+15% Spell Damage (Effect level 75; kit: Aura of Anger; bundle: Light Brown Briarwood; source price/use: 101.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30023, 1),
	(25, 'Expert''s Fellowship of Anger IV', 2, 25, 41223, '+20% Spell Damage (Effect level 75; kit: Aura of Anger; bundle: Yellow Briarwood; source price/use: 127.048)', 1, 0, 0, 0, 0, 0, 0, 0, 30024, 1),
	(26, 'Initiate''s Fellowship of Recovery I', 2, 26, 41224, '+5% Healing (Effect level 20; kit: Aura of Recovery; bundle: Red Elm; source price/use: 27.036)', 1, 0, 0, 0, 0, 0, 0, 0, 30025, 1),
	(27, 'Initiate''s Fellowship of Recovery II', 2, 27, 41225, '+10% Healing (Effect level 20; kit: Aura of Recovery; bundle: Dark Brown Elm; source price/use: 27.823)', 1, 0, 0, 0, 0, 0, 0, 0, 30026, 1),
	(28, 'Initiate''s Fellowship of Recovery III', 2, 28, 41226, '+15% Healing (Effect level 20; kit: Aura of Recovery; bundle: Light Brown Elm; source price/use: 28.611)', 1, 0, 0, 0, 0, 0, 0, 0, 30027, 1),
	(29, 'Initiate''s Fellowship of Recovery IV', 2, 29, 41227, '+20% Healing (Effect level 20; kit: Aura of Recovery; bundle: Yellow Elm; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 30028, 1),
	(30, 'Apprentice''s Fellowship of Recovery I', 2, 30, 41228, '+5% Healing (Effect level 40; kit: Aura of Recovery; bundle: Red Alder; source price/use: 27.823)', 1, 0, 0, 0, 0, 0, 0, 0, 30029, 1),
	(31, 'Apprentice''s Fellowship of Recovery II', 2, 31, 41229, '+10% Healing (Effect level 40; kit: Aura of Recovery; bundle: Dark Brown Alder; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 30030, 1),
	(32, 'Apprentice''s Fellowship of Recovery III', 2, 32, 41230, '+15% Healing (Effect level 40; kit: Aura of Recovery; bundle: Light Brown Alder; source price/use: 30.973)', 1, 0, 0, 0, 0, 0, 0, 0, 30031, 1),
	(33, 'Apprentice''s Fellowship of Recovery IV', 2, 33, 41231, '+20% Healing (Effect level 40; kit: Aura of Recovery; bundle: Yellow Alder; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30032, 1),
	(34, 'Neophyte''s Fellowship of Recovery I', 2, 34, 41232, '+5% Healing (Effect level 60; kit: Aura of Recovery; bundle: Red Maple; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 30033, 1),
	(35, 'Neophyte''s Fellowship of Recovery II', 2, 35, 41233, '+10% Healing (Effect level 60; kit: Aura of Recovery; bundle: Dark Brown Maple; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30034, 1),
	(36, 'Neophyte''s Fellowship of Recovery III', 2, 36, 41234, '+15% Healing (Effect level 60; kit: Aura of Recovery; bundle: Light Brown Maple; source price/use: 35.698)', 1, 0, 0, 0, 0, 0, 0, 0, 30035, 1),
	(37, 'Neophyte''s Fellowship of Recovery IV', 2, 37, 41235, '+20% Healing (Effect level 60; kit: Aura of Recovery; bundle: Yellow Maple; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30036, 1),
	(38, 'Journeyman''s Fellowship of Recovery I', 2, 38, 41236, '+5% Healing (Effect level 65; kit: Aura of Recovery; bundle: Red Ash; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30037, 1),
	(39, 'Journeyman''s Fellowship of Recovery II', 2, 39, 41237, '+10% Healing (Effect level 65; kit: Aura of Recovery; bundle: Dark Brown Ash; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30038, 1),
	(40, 'Journeyman''s Fellowship of Recovery III', 2, 40, 41238, '+15% Healing (Effect level 65; kit: Aura of Recovery; bundle: Light Brown Ash; source price/use: 45.148)', 1, 0, 0, 0, 0, 0, 0, 0, 30039, 1),
	(41, 'Journeyman''s Fellowship of Recovery IV', 2, 41, 41239, '+20% Healing (Effect level 65; kit: Aura of Recovery; bundle: Yellow Ash; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 30040, 1),
	(42, 'Adept''s Fellowship of Recovery I', 2, 42, 41240, '+5% Healing (Effect level 70; kit: Aura of Recovery; bundle: Red Fir; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30041, 1),
	(43, 'Adept''s Fellowship of Recovery II', 2, 43, 41241, '+10% Healing (Effect level 70; kit: Aura of Recovery; bundle: Dark Brown Fir; source price/use: 27.823)', 1, 0, 0, 0, 0, 0, 0, 0, 30042, 1),
	(44, 'Adept''s Fellowship of Recovery III', 2, 44, 41242, '+15% Healing (Effect level 70; kit: Aura of Recovery; bundle: Light Brown Fir; source price/use: 64.048)', 1, 0, 0, 0, 0, 0, 0, 0, 30043, 1),
	(45, 'Adept''s Fellowship of Recovery IV', 2, 45, 41243, '+20% Healing (Effect level 70; kit: Aura of Recovery; bundle: Yellow Fir; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 30044, 1),
	(46, 'Expert''s Fellowship of Recovery I', 2, 46, 41244, '+5% Healing (Effect level 75; kit: Aura of Recovery; bundle: Red Briarwood; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 30045, 1),
	(47, 'Expert''s Fellowship of Recovery II', 2, 47, 41245, '+10% Healing (Effect level 75; kit: Aura of Recovery; bundle: Dark Brown Briarwood; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 30046, 1),
	(48, 'Expert''s Fellowship of Recovery III', 2, 48, 41246, '+15% Healing (Effect level 75; kit: Aura of Recovery; bundle: Light Brown Briarwood; source price/use: 101.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30047, 1),
	(49, 'Expert''s Fellowship of Recovery IV', 2, 49, 41247, '+20% Healing (Effect level 75; kit: Aura of Recovery; bundle: Yellow Briarwood; source price/use: 127.048)', 1, 0, 0, 0, 0, 0, 0, 0, 30048, 1),
	(50, 'Initiate''s Fellowship of Conservation I', 2, 50, 41248, '+2% Mana Preservation (Effect level 20; kit: Aura of Conservation; bundle: Red Elm; source price/use: 27.036)', 1, 0, 0, 0, 0, 0, 0, 0, 30049, 1),
	(51, 'Initiate''s Fellowship of Conservation II', 2, 51, 41249, '+4% Mana Preservation (Effect level 20; kit: Aura of Conservation; bundle: Dark Brown Elm; source price/use: 27.823)', 1, 0, 0, 0, 0, 0, 0, 0, 30050, 1),
	(52, 'Initiate''s Fellowship of Conservation III', 2, 52, 41250, '+6% Mana Preservation (Effect level 20; kit: Aura of Conservation; bundle: Light Brown Elm; source price/use: 28.611)', 1, 0, 0, 0, 0, 0, 0, 0, 30051, 1),
	(53, 'Initiate''s Fellowship of Conservation IV', 2, 53, 41251, '+8% Mana Preservation (Effect level 20; kit: Aura of Conservation; bundle: Yellow Elm; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 30052, 1),
	(54, 'Apprentice''s Fellowship of Conservation I', 2, 54, 41252, '+2% Mana Preservation (Effect level 40; kit: Aura of Conservation; bundle: Red Alder; source price/use: 27.823)', 1, 0, 0, 0, 0, 0, 0, 0, 30053, 1),
	(55, 'Apprentice''s Fellowship of Conservation II', 2, 55, 41253, '+4% Mana Preservation (Effect level 40; kit: Aura of Conservation; bundle: Dark Brown Alder; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 30054, 1),
	(56, 'Apprentice''s Fellowship of Conservation III', 2, 56, 41254, '+6% Mana Preservation (Effect level 40; kit: Aura of Conservation; bundle: Light Brown Alder; source price/use: 30.973)', 1, 0, 0, 0, 0, 0, 0, 0, 30055, 1),
	(57, 'Apprentice''s Fellowship of Conservation IV', 2, 57, 41255, '+8% Mana Preservation (Effect level 40; kit: Aura of Conservation; bundle: Yellow Alder; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30056, 1),
	(58, 'Neophyte''s Fellowship of Conservation I', 2, 58, 41256, '+2% Mana Preservation (Effect level 60; kit: Aura of Conservation; bundle: Red Maple; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 30057, 1),
)SQL"}
			+ R"SQL(	(59, 'Neophyte''s Fellowship of Conservation II', 2, 59, 41257, '+4% Mana Preservation (Effect level 60; kit: Aura of Conservation; bundle: Dark Brown Maple; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30058, 1),
	(60, 'Neophyte''s Fellowship of Conservation III', 2, 60, 41258, '+6% Mana Preservation (Effect level 60; kit: Aura of Conservation; bundle: Light Brown Maple; source price/use: 35.698)', 1, 0, 0, 0, 0, 0, 0, 0, 30059, 1),
	(61, 'Neophyte''s Fellowship of Conservation IV', 2, 61, 41259, '+8% Mana Preservation (Effect level 60; kit: Aura of Conservation; bundle: Yellow Maple; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30060, 1),
	(62, 'Journeyman''s Fellowship of Conservation I', 2, 62, 41260, '+2% Mana Preservation (Effect level 65; kit: Aura of Conservation; bundle: Red Ash; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30061, 1),
	(63, 'Journeyman''s Fellowship of Conservation II', 2, 63, 41261, '+4% Mana Preservation (Effect level 65; kit: Aura of Conservation; bundle: Dark Brown Ash; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30062, 1),
	(64, 'Journeyman''s Fellowship of Conservation III', 2, 64, 41262, '+6% Mana Preservation (Effect level 65; kit: Aura of Conservation; bundle: Light Brown Ash; source price/use: 45.148)', 1, 0, 0, 0, 0, 0, 0, 0, 30063, 1),
	(65, 'Journeyman''s Fellowship of Conservation IV', 2, 65, 41263, '+8% Mana Preservation (Effect level 65; kit: Aura of Conservation; bundle: Yellow Ash; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 30064, 1),
	(66, 'Adept''s Fellowship of Conservation I', 2, 66, 41264, '+2% Mana Preservation (Effect level 70; kit: Aura of Conservation; bundle: Red Fir; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30065, 1),
	(67, 'Adept''s Fellowship of Conservation II', 2, 67, 41265, '+4% Mana Preservation (Effect level 70; kit: Aura of Conservation; bundle: Dark Brown Fir; source price/use: 27.823)', 1, 0, 0, 0, 0, 0, 0, 0, 30066, 1),
	(68, 'Adept''s Fellowship of Conservation III', 2, 68, 41266, '+6% Mana Preservation (Effect level 70; kit: Aura of Conservation; bundle: Light Brown Fir; source price/use: 64.048)', 1, 0, 0, 0, 0, 0, 0, 0, 30067, 1),
	(69, 'Adept''s Fellowship of Conservation IV', 2, 69, 41267, '+8% Mana Preservation (Effect level 70; kit: Aura of Conservation; bundle: Yellow Fir; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 30068, 1),
	(70, 'Expert''s Fellowship of Conservation I', 2, 70, 41268, '+2% Mana Preservation (Effect level 75; kit: Aura of Conservation; bundle: Red Briarwood; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 30069, 1),
	(71, 'Expert''s Fellowship of Conservation II', 2, 71, 41269, '+4% Mana Preservation (Effect level 75; kit: Aura of Conservation; bundle: Dark Brown Briarwood; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 30070, 1),
	(72, 'Expert''s Fellowship of Conservation III', 2, 72, 41270, '+6% Mana Preservation (Effect level 75; kit: Aura of Conservation; bundle: Light Brown Briarwood; source price/use: 101.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30071, 1),
	(73, 'Expert''s Fellowship of Conservation IV', 2, 73, 41271, '+8% Mana Preservation (Effect level 75; kit: Aura of Conservation; bundle: Yellow Briarwood; source price/use: 127.048)', 1, 0, 0, 0, 0, 0, 0, 0, 30072, 1),
	(74, 'Initiate''s Fellowship of Benefit Conservation I', 2, 74, 41272, '+5% Beneficial Mana Preseveration (Effect level 20; kit: Aura of Benefit Conservation; bundle: Red Elm; source price/use: 27.036)', 1, 0, 0, 0, 0, 0, 0, 0, 30073, 1),
	(75, 'Initiate''s Fellowship of Benefit Conservation II', 2, 75, 41273, '+10% Beneficial Mana Preseveration (Effect level 20; kit: Aura of Benefit Conservation; bundle: Dark Brown Elm; source price/use: 27.823)', 1, 0, 0, 0, 0, 0, 0, 0, 30074, 1),
	(76, 'Initiate''s Fellowship of Benefit Conservation III', 2, 76, 41274, '+15% Beneficial Mana Preseveration (Effect level 20; kit: Aura of Benefit Conservation; bundle: Light Brown Elm; source price/use: 28.611)', 1, 0, 0, 0, 0, 0, 0, 0, 30075, 1),
	(77, 'Initiate''s Fellowship of Benefit Conservation IV', 2, 77, 41275, '+20% Beneficial Mana Preseveration (Effect level 20; kit: Aura of Benefit Conservation; bundle: Yellow Elm; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 30076, 1),
	(78, 'Apprentice''s Fellowship of Benefit Conservation I', 2, 78, 41276, '+5% Beneficial Mana Preseveration (Effect level 40; kit: Aura of Benefit Conservation; bundle: Red Alder; source price/use: 27.823)', 1, 0, 0, 0, 0, 0, 0, 0, 30077, 1),
	(79, 'Apprentice''s Fellowship of Benefit Conservation II', 2, 79, 41277, '+10% Beneficial Mana Preseveration (Effect level 40; kit: Aura of Benefit Conservation; bundle: Dark Brown Alder; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 30078, 1),
	(80, 'Apprentice''s Fellowship of Benefit Conservation III', 2, 80, 41278, '+15% Beneficial Mana Preseveration (Effect level 40; kit: Aura of Benefit Conservation; bundle: Light Brown Alder; source price/use: 30.973)', 1, 0, 0, 0, 0, 0, 0, 0, 30079, 1),
	(81, 'Apprentice''s Fellowship of Benefit Conservation IV', 2, 81, 41279, '+20% Beneficial Mana Preseveration (Effect level 40; kit: Aura of Benefit Conservation; bundle: Yellow Alder; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30080, 1),
	(82, 'Neophyte''s Fellowship of Benefit Conservation I', 2, 82, 41280, '+5% Beneficial Mana Preseveration (Effect level 60; kit: Aura of Benefit Conservation; bundle: Red Maple; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 30081, 1),
	(83, 'Neophyte''s Fellowship of Benefit Conservation II', 2, 83, 41281, '+10% Beneficial Mana Preseveration (Effect level 60; kit: Aura of Benefit Conservation; bundle: Dark Brown Maple; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30082, 1),
	(84, 'Neophyte''s Fellowship of Benefit Conservation III', 2, 84, 41282, '+15% Beneficial Mana Preseveration (Effect level 60; kit: Aura of Benefit Conservation; bundle: Light Brown Maple; source price/use: 35.698)', 1, 0, 0, 0, 0, 0, 0, 0, 30083, 1),
	(85, 'Neophyte''s Fellowship of Benefit Conservation IV', 2, 85, 41283, '+20% Beneficial Mana Preseveration (Effect level 60; kit: Aura of Benefit Conservation; bundle: Yellow Maple; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30084, 1),
	(86, 'Journeyman''s Fellowship of Benefit Conservation I', 2, 86, 41284, '+5% Beneficial Mana Preseveration (Effect level 65; kit: Aura of Benefit Conservation; bundle: Red Ash; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30085, 1),
	(87, 'Journeyman''s Fellowship of Benefit Conservation II', 2, 87, 41285, '+10% Beneficial Mana Preseveration (Effect level 65; kit: Aura of Benefit Conservation; bundle: Dark Brown Ash; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30086, 1),
	(88, 'Journeyman''s Fellowship of Benefit Conservation III', 2, 88, 41286, '+15% Beneficial Mana Preseveration (Effect level 65; kit: Aura of Benefit Conservation; bundle: Light Brown Ash; source price/use: 45.148)', 1, 0, 0, 0, 0, 0, 0, 0, 30087, 1),
	(89, 'Journeyman''s Fellowship of Benefit Conservation IV', 2, 89, 41287, '+20% Beneficial Mana Preseveration (Effect level 65; kit: Aura of Benefit Conservation; bundle: Yellow Ash; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 30088, 1),
	(90, 'Adept''s Fellowship of Benefit Conservation I', 2, 90, 41288, '+5% Beneficial Mana Preseveration (Effect level 70; kit: Aura of Benefit Conservation; bundle: Red Fir; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30089, 1),
	(91, 'Adept''s Fellowship of Benefit Conservation II', 2, 91, 41289, '+10% Beneficial Mana Preseveration (Effect level 70; kit: Aura of Benefit Conservation; bundle: Dark Brown Fir; source price/use: 27.823)', 1, 0, 0, 0, 0, 0, 0, 0, 30090, 1),
	(92, 'Adept''s Fellowship of Benefit Conservation III', 2, 92, 41290, '+15% Beneficial Mana Preseveration (Effect level 70; kit: Aura of Benefit Conservation; bundle: Light Brown Fir; source price/use: 64.048)', 1, 0, 0, 0, 0, 0, 0, 0, 30091, 1),
	(93, 'Adept''s Fellowship of Benefit Conservation IV', 2, 93, 41291, '+20% Beneficial Mana Preseveration (Effect level 70; kit: Aura of Benefit Conservation; bundle: Yellow Fir; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 30092, 1),
	(94, 'Expert''s Fellowship of Benefit Conservation I', 2, 94, 41292, '+5% Beneficial Mana Preseveration (Effect level 75; kit: Aura of Benefit Conservation; bundle: Red Briarwood; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 30093, 1),
	(95, 'Expert''s Fellowship of Benefit Conservation II', 2, 95, 41293, '+10% Beneficial Mana Preseveration (Effect level 75; kit: Aura of Benefit Conservation; bundle: Dark Brown Briarwood; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 30094, 1),
	(96, 'Expert''s Fellowship of Benefit Conservation III', 2, 96, 41294, '+15% Beneficial Mana Preseveration (Effect level 75; kit: Aura of Benefit Conservation; bundle: Light Brown Briarwood; source price/use: 101.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30095, 1),
	(97, 'Expert''s Fellowship of Benefit Conservation IV', 2, 97, 41295, '+20% Beneficial Mana Preseveration (Effect level 75; kit: Aura of Benefit Conservation; bundle: Yellow Briarwood; source price/use: 127.048)', 1, 0, 0, 0, 0, 0, 0, 0, 30096, 1),
	(98, 'Initiate''s Fellowship of Alacrity I', 2, 98, 41296, '+3% Spell Haste (Effect level 20; kit: Aura of Alacrity; bundle: Red Elm; source price/use: 27.036)', 1, 0, 0, 0, 0, 0, 0, 0, 30097, 1),
	(99, 'Initiate''s Fellowship of Alacrity II', 2, 99, 41297, '+6% Spell Haste (Effect level 20; kit: Aura of Alacrity; bundle: Dark Brown Elm; source price/use: 27.823)', 1, 0, 0, 0, 0, 0, 0, 0, 30098, 1),
	(100, 'Initiate''s Fellowship of Alacrity III', 2, 100, 41298, '+9% Spell Haste (Effect level 20; kit: Aura of Alacrity; bundle: Light Brown Elm; source price/use: 28.611)', 1, 0, 0, 0, 0, 0, 0, 0, 30099, 1),
	(101, 'Initiate''s Fellowship of Alacrity IV', 2, 101, 41299, '+12% Spell Haste (Effect level 20; kit: Aura of Alacrity; bundle: Yellow Elm; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 30100, 1),
	(102, 'Apprentice''s Fellowship of Alacrity I', 2, 102, 41300, '+3% Spell Haste (Effect level 40; kit: Aura of Alacrity; bundle: Red Alder; source price/use: 27.823)', 1, 0, 0, 0, 0, 0, 0, 0, 30101, 1),
	(103, 'Apprentice''s Fellowship of Alacrity II', 2, 103, 41301, '+6% Spell Haste (Effect level 40; kit: Aura of Alacrity; bundle: Dark Brown Alder; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 30102, 1),
	(104, 'Apprentice''s Fellowship of Alacrity III', 2, 104, 41302, '+9% Spell Haste (Effect level 40; kit: Aura of Alacrity; bundle: Light Brown Alder; source price/use: 30.973)', 1, 0, 0, 0, 0, 0, 0, 0, 30103, 1),
	(105, 'Apprentice''s Fellowship of Alacrity IV', 2, 105, 41303, '+12% Spell Haste (Effect level 40; kit: Aura of Alacrity; bundle: Yellow Alder; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30104, 1),
	(106, 'Neophyte''s Fellowship of Alacrity I', 2, 106, 41304, '+3% Spell Haste (Effect level 60; kit: Aura of Alacrity; bundle: Red Maple; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 30105, 1),
	(107, 'Neophyte''s Fellowship of Alacrity II', 2, 107, 41305, '+6% Spell Haste (Effect level 60; kit: Aura of Alacrity; bundle: Dark Brown Maple; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30106, 1),
	(108, 'Neophyte''s Fellowship of Alacrity III', 2, 108, 41306, '+9% Spell Haste (Effect level 60; kit: Aura of Alacrity; bundle: Light Brown Maple; source price/use: 35.698)', 1, 0, 0, 0, 0, 0, 0, 0, 30107, 1),
	(109, 'Neophyte''s Fellowship of Alacrity IV', 2, 109, 41307, '+12% Spell Haste (Effect level 60; kit: Aura of Alacrity; bundle: Yellow Maple; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30108, 1),
	(110, 'Journeyman''s Fellowship of Alacrity I', 2, 110, 41308, '+3% Spell Haste (Effect level 65; kit: Aura of Alacrity; bundle: Red Ash; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30109, 1),
	(111, 'Journeyman''s Fellowship of Alacrity II', 2, 111, 41309, '+6% Spell Haste (Effect level 65; kit: Aura of Alacrity; bundle: Dark Brown Ash; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30110, 1),
	(112, 'Journeyman''s Fellowship of Alacrity III', 2, 112, 41310, '+9% Spell Haste (Effect level 65; kit: Aura of Alacrity; bundle: Light Brown Ash; source price/use: 45.148)', 1, 0, 0, 0, 0, 0, 0, 0, 30111, 1),
	(113, 'Journeyman''s Fellowship of Alacrity IV', 2, 113, 41311, '+12% Spell Haste (Effect level 65; kit: Aura of Alacrity; bundle: Yellow Ash; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 30112, 1),
	(114, 'Adept''s Fellowship of Alacrity I', 2, 114, 41312, '+3% Spell Haste (Effect level 70; kit: Aura of Alacrity; bundle: Red Fir; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30113, 1),
	(115, 'Adept''s Fellowship of Alacrity II', 2, 115, 41313, '+6% Spell Haste (Effect level 70; kit: Aura of Alacrity; bundle: Dark Brown Fir; source price/use: 27.823)', 1, 0, 0, 0, 0, 0, 0, 0, 30114, 1),
	(116, 'Adept''s Fellowship of Alacrity III', 2, 116, 41314, '+9% Spell Haste (Effect level 70; kit: Aura of Alacrity; bundle: Light Brown Fir; source price/use: 64.048)', 1, 0, 0, 0, 0, 0, 0, 0, 30115, 1),
	(117, 'Adept''s Fellowship of Alacrity IV', 2, 117, 41315, '+12% Spell Haste (Effect level 70; kit: Aura of Alacrity; bundle: Yellow Fir; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 30116, 1),
	(118, 'Expert''s Fellowship of Alacrity I', 2, 118, 41316, '+3% Spell Haste (Effect level 75; kit: Aura of Alacrity; bundle: Red Briarwood; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 30117, 1),
	(119, 'Expert''s Fellowship of Alacrity II', 2, 119, 41317, '+6% Spell Haste (Effect level 75; kit: Aura of Alacrity; bundle: Dark Brown Briarwood; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 30118, 1),
)SQL"
			+ R"SQL(	(120, 'Expert''s Fellowship of Alacrity III', 2, 120, 41318, '+9% Spell Haste (Effect level 75; kit: Aura of Alacrity; bundle: Light Brown Briarwood; source price/use: 101.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30119, 1),
	(121, 'Expert''s Fellowship of Alacrity IV', 2, 121, 41319, '+12% Spell Haste (Effect level 75; kit: Aura of Alacrity; bundle: Yellow Briarwood; source price/use: 127.048)', 1, 0, 0, 0, 0, 0, 0, 0, 30120, 1),
	(122, 'Initiate''s Fellowship of Benefit Alacrity I', 2, 122, 41320, '+5% Beneficial Spell Haste (Effect level 20; kit: Aura of Benefit Alacrity; bundle: Red Elm; source price/use: 27.036)', 1, 0, 0, 0, 0, 0, 0, 0, 30121, 1),
	(123, 'Initiate''s Fellowship of Benefit Alacrity II', 2, 123, 41321, '+10% Beneficial Spell Haste (Effect level 20; kit: Aura of Benefit Alacrity; bundle: Dark Brown Elm; source price/use: 27.823)', 1, 0, 0, 0, 0, 0, 0, 0, 30122, 1),
	(124, 'Initiate''s Fellowship of Benefit Alacrity III', 2, 124, 41322, '+15% Beneficial Spell Haste (Effect level 20; kit: Aura of Benefit Alacrity; bundle: Light Brown Elm; source price/use: 28.611)', 1, 0, 0, 0, 0, 0, 0, 0, 30123, 1),
	(125, 'Initiate''s Fellowship of Benefit Alacrity IV', 2, 125, 41323, '+20% Beneficial Spell Haste (Effect level 20; kit: Aura of Benefit Alacrity; bundle: Yellow Elm; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 30124, 1),
	(126, 'Apprentice''s Fellowship of Benefit Alacrity I', 2, 126, 41324, '+5% Beneficial Spell Haste (Effect level 40; kit: Aura of Benefit Alacrity; bundle: Red Alder; source price/use: 27.823)', 1, 0, 0, 0, 0, 0, 0, 0, 30125, 1),
	(127, 'Apprentice''s Fellowship of Benefit Alacrity II', 2, 127, 41325, '+10% Beneficial Spell Haste (Effect level 40; kit: Aura of Benefit Alacrity; bundle: Dark Brown Alder; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 30126, 1),
	(128, 'Apprentice''s Fellowship of Benefit Alacrity III', 2, 128, 41326, '+15% Beneficial Spell Haste (Effect level 40; kit: Aura of Benefit Alacrity; bundle: Light Brown Alder; source price/use: 30.973)', 1, 0, 0, 0, 0, 0, 0, 0, 30127, 1),
	(129, 'Apprentice''s Fellowship of Benefit Alacrity IV', 2, 129, 41327, '+20% Beneficial Spell Haste (Effect level 40; kit: Aura of Benefit Alacrity; bundle: Yellow Alder; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30128, 1),
	(130, 'Neophyte''s Fellowship of Benefit Alacrity I', 2, 130, 41328, '+5% Beneficial Spell Haste (Effect level 60; kit: Aura of Benefit Alacrity; bundle: Red Maple; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 30129, 1),
	(131, 'Neophyte''s Fellowship of Benefit Alacrity II', 2, 131, 41329, '+10% Beneficial Spell Haste (Effect level 60; kit: Aura of Benefit Alacrity; bundle: Dark Brown Maple; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30130, 1),
	(132, 'Neophyte''s Fellowship of Benefit Alacrity III', 2, 132, 41330, '+15% Beneficial Spell Haste (Effect level 60; kit: Aura of Benefit Alacrity; bundle: Light Brown Maple; source price/use: 35.698)', 1, 0, 0, 0, 0, 0, 0, 0, 30131, 1),
	(133, 'Neophyte''s Fellowship of Benefit Alacrity IV', 2, 133, 41331, '+20% Beneficial Spell Haste (Effect level 60; kit: Aura of Benefit Alacrity; bundle: Yellow Maple; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30132, 1),
	(134, 'Journeyman''s Fellowship of Benefit Alacrity I', 2, 134, 41332, '+5% Beneficial Spell Haste (Effect level 65; kit: Aura of Benefit Alacrity; bundle: Red Ash; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30133, 1),
	(135, 'Journeyman''s Fellowship of Benefit Alacrity II', 2, 135, 41333, '+10% Beneficial Spell Haste (Effect level 65; kit: Aura of Benefit Alacrity; bundle: Dark Brown Ash; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30134, 1),
	(136, 'Journeyman''s Fellowship of Benefit Alacrity III', 2, 136, 41334, '+15% Beneficial Spell Haste (Effect level 65; kit: Aura of Benefit Alacrity; bundle: Light Brown Ash; source price/use: 45.148)', 1, 0, 0, 0, 0, 0, 0, 0, 30135, 1),
	(137, 'Journeyman''s Fellowship of Benefit Alacrity IV', 2, 137, 41335, '+20% Beneficial Spell Haste (Effect level 65; kit: Aura of Benefit Alacrity; bundle: Yellow Ash; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 30136, 1),
	(138, 'Adept''s Fellowship of Benefit Alacrity I', 2, 138, 41336, '+5% Beneficial Spell Haste (Effect level 70; kit: Aura of Benefit Alacrity; bundle: Red Fir; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30137, 1),
	(139, 'Adept''s Fellowship of Benefit Alacrity II', 2, 139, 41337, '+10% Beneficial Spell Haste (Effect level 70; kit: Aura of Benefit Alacrity; bundle: Dark Brown Fir; source price/use: 27.823)', 1, 0, 0, 0, 0, 0, 0, 0, 30138, 1),
	(140, 'Adept''s Fellowship of Benefit Alacrity III', 2, 140, 41338, '+15% Beneficial Spell Haste (Effect level 70; kit: Aura of Benefit Alacrity; bundle: Light Brown Fir; source price/use: 64.048)', 1, 0, 0, 0, 0, 0, 0, 0, 30139, 1),
	(141, 'Adept''s Fellowship of Benefit Alacrity IV', 2, 141, 41339, '+20% Beneficial Spell Haste (Effect level 70; kit: Aura of Benefit Alacrity; bundle: Yellow Fir; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 30140, 1),
	(142, 'Expert''s Fellowship of Benefit Alacrity I', 2, 142, 41340, '+5% Beneficial Spell Haste (Effect level 75; kit: Aura of Benefit Alacrity; bundle: Red Briarwood; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 30141, 1),
	(143, 'Expert''s Fellowship of Benefit Alacrity II', 2, 143, 41341, '+10% Beneficial Spell Haste (Effect level 75; kit: Aura of Benefit Alacrity; bundle: Dark Brown Briarwood; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 30142, 1),
	(144, 'Expert''s Fellowship of Benefit Alacrity III', 2, 144, 41342, '+15% Beneficial Spell Haste (Effect level 75; kit: Aura of Benefit Alacrity; bundle: Light Brown Briarwood; source price/use: 101.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30143, 1),
	(145, 'Expert''s Fellowship of Benefit Alacrity IV', 2, 145, 41343, '+20% Beneficial Spell Haste (Effect level 75; kit: Aura of Benefit Alacrity; bundle: Yellow Briarwood; source price/use: 127.048)', 1, 0, 0, 0, 0, 0, 0, 0, 30144, 1),
	(146, 'Initiate''s Fellowship of Extension I', 2, 146, 41344, '+3% Spell Extension (Effect level 20; kit: Aura of Extension; bundle: Red Elm; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 30145, 1),
	(147, 'Initiate''s Fellowship of Extension II', 2, 147, 41345, '+6% Spell Extension (Effect level 20; kit: Aura of Extension; bundle: Dark Brown Elm; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 30146, 1),
	(148, 'Initiate''s Fellowship of Extension III', 2, 148, 41346, '+9% Spell Extension (Effect level 20; kit: Aura of Extension; bundle: Light Brown Elm; source price/use: 101.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30147, 1),
	(149, 'Initiate''s Fellowship of Extension IV', 2, 149, 41347, '+12% Spell Extension (Effect level 20; kit: Aura of Extension; bundle: Yellow Elm; source price/use: 127.048)', 1, 0, 0, 0, 0, 0, 0, 0, 30148, 1),
	(150, 'Neophyte''s Fellowship of Extension I', 2, 150, 41352, '+3% Spell Extension (Effect level 60; kit: Aura of Extension; bundle: Red Maple; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 30149, 1),
	(151, 'Neophyte''s Fellowship of Extension II', 2, 151, 41353, '+6% Spell Extension (Effect level 60; kit: Aura of Extension; bundle: Dark Brown Maple; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30150, 1),
	(152, 'Neophyte''s Fellowship of Extension III', 2, 152, 41354, '+9% Spell Extension (Effect level 60; kit: Aura of Extension; bundle: Light Brown Maple; source price/use: 35.698)', 1, 0, 0, 0, 0, 0, 0, 0, 30151, 1),
	(153, 'Neophyte''s Fellowship of Extension IV', 2, 153, 41355, '+12% Spell Extension (Effect level 60; kit: Aura of Extension; bundle: Yellow Maple; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30152, 1),
	(154, 'Journeyman''s Fellowship of Extension I', 2, 154, 41356, '+3% Spell Extension (Effect level 65; kit: Aura of Extension; bundle: Red Ash; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30153, 1),
	(155, 'Journeyman''s Fellowship of Extension II', 2, 155, 41357, '+6% Spell Extension (Effect level 65; kit: Aura of Extension; bundle: Dark Brown Ash; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30154, 1),
	(156, 'Journeyman''s Fellowship of Extension III', 2, 156, 41358, '+9% Spell Extension (Effect level 65; kit: Aura of Extension; bundle: Light Brown Ash; source price/use: 45.148)', 1, 0, 0, 0, 0, 0, 0, 0, 30155, 1),
	(157, 'Journeyman''s Fellowship of Extension IV', 2, 157, 41359, '+12% Spell Extension (Effect level 65; kit: Aura of Extension; bundle: Yellow Ash; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 30156, 1),
	(158, 'Adept''s Fellowship of Extension I', 2, 158, 41360, '+3% Spell Extension (Effect level 70; kit: Aura of Extension; bundle: Red Fir; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30157, 1),
	(159, 'Adept''s Fellowship of Extension II', 2, 159, 41361, '+6% Spell Extension (Effect level 70; kit: Aura of Extension; bundle: Dark Brown Fir; source price/use: 27.823)', 1, 0, 0, 0, 0, 0, 0, 0, 30158, 1),
	(160, 'Adept''s Fellowship of Extension III', 2, 160, 41362, '+9% Spell Extension (Effect level 70; kit: Aura of Extension; bundle: Light Brown Fir; source price/use: 64.048)', 1, 0, 0, 0, 0, 0, 0, 0, 30159, 1),
	(161, 'Adept''s Fellowship of Extension IV', 2, 161, 41363, '+12% Spell Extension (Effect level 70; kit: Aura of Extension; bundle: Yellow Fir; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 30160, 1),
	(162, 'Expert''s Fellowship of Extension I', 2, 162, 41364, '+3% Spell Extension (Effect level 75; kit: Aura of Extension; bundle: Red Briarwood; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 30161, 1),
	(163, 'Expert''s Fellowship of Extension II', 2, 163, 41365, '+6% Spell Extension (Effect level 75; kit: Aura of Extension; bundle: Dark Brown Briarwood; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 30162, 1),
	(164, 'Expert''s Fellowship of Extension III', 2, 164, 41366, '+9% Spell Extension (Effect level 75; kit: Aura of Extension; bundle: Light Brown Briarwood; source price/use: 101.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30163, 1),
	(165, 'Expert''s Fellowship of Extension IV', 2, 165, 41367, '+12% Spell Extension (Effect level 75; kit: Aura of Extension; bundle: Yellow Briarwood; source price/use: 127.048)', 1, 0, 0, 0, 0, 0, 0, 0, 30164, 1),
	(166, 'Initiate''s Fellowship of Benefit Extension I', 2, 166, 41368, '+5% Beneficial Spell Extension (Effect level 20; kit: Aura of Benefit Extension; bundle: Red Elm; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 30165, 1),
	(167, 'Initiate''s Fellowship of Benefit Extension II', 2, 167, 41369, '+10% Beneficial Spell Extension (Effect level 20; kit: Aura of Benefit Extension; bundle: Dark Brown Elm; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 30166, 1),
	(168, 'Initiate''s Fellowship of Benefit Extension III', 2, 168, 41370, '+15% Beneficial Spell Extension (Effect level 20; kit: Aura of Benefit Extension; bundle: Light Brown Elm; source price/use: 101.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30167, 1),
	(169, 'Initiate''s Fellowship of Benefit Extension IV', 2, 169, 41371, '+20% Beneficial Spell Extension (Effect level 20; kit: Aura of Benefit Extension; bundle: Yellow Elm; source price/use: 127.048)', 1, 0, 0, 0, 0, 0, 0, 0, 30168, 1),
	(170, 'Neophyte''s Fellowship of Benefit Extension I', 2, 170, 41376, '+5% Beneficial Spell Extension (Effect level 60; kit: Aura of Benefit Extension; bundle: Red Maple; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 30169, 1),
	(171, 'Neophyte''s Fellowship of Benefit Extension II', 2, 171, 41377, '+10% Beneficial Spell Extension (Effect level 60; kit: Aura of Benefit Extension; bundle: Dark Brown Maple; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30170, 1),
	(172, 'Neophyte''s Fellowship of Benefit Extension III', 2, 172, 41378, '+15% Beneficial Spell Extension (Effect level 60; kit: Aura of Benefit Extension; bundle: Light Brown Maple; source price/use: 35.698)', 1, 0, 0, 0, 0, 0, 0, 0, 30171, 1),
	(173, 'Neophyte''s Fellowship of Benefit Extension IV', 2, 173, 41379, '+20% Beneficial Spell Extension (Effect level 60; kit: Aura of Benefit Extension; bundle: Yellow Maple; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30172, 1),
	(174, 'Journeyman''s Fellowship of Benefit Extension I', 2, 174, 41380, '+5% Beneficial Spell Extension (Effect level 65; kit: Aura of Benefit Extension; bundle: Red Ash; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 30173, 1),
	(175, 'Journeyman''s Fellowship of Benefit Extension II', 2, 175, 41381, '+10% Beneficial Spell Extension (Effect level 65; kit: Aura of Benefit Extension; bundle: Dark Brown Ash; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30174, 1),
	(176, 'Journeyman''s Fellowship of Benefit Extension III', 2, 176, 41382, '+15% Beneficial Spell Extension (Effect level 65; kit: Aura of Benefit Extension; bundle: Light Brown Ash; source price/use: 45.148)', 1, 0, 0, 0, 0, 0, 0, 0, 30175, 1),
	(177, 'Journeyman''s Fellowship of Benefit Extension IV', 2, 177, 41383, '+20% Beneficial Spell Extension (Effect level 65; kit: Aura of Benefit Extension; bundle: Yellow Ash; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 30176, 1),
	(178, 'Adept''s Fellowship of Benefit Extension I', 2, 178, 41384, '+5% Beneficial Spell Extension (Effect level 70; kit: Aura of Benefit Extension; bundle: Red Fir; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30177, 1),
	(179, 'Adept''s Fellowship of Benefit Extension II', 2, 179, 41385, '+10% Beneficial Spell Extension (Effect level 70; kit: Aura of Benefit Extension; bundle: Dark Brown Fir; source price/use: 27.823)', 1, 0, 0, 0, 0, 0, 0, 0, 30178, 1),
	(180, 'Adept''s Fellowship of Benefit Extension III', 2, 180, 41386, '+15% Beneficial Spell Extension (Effect level 70; kit: Aura of Benefit Extension; bundle: Light Brown Fir; source price/use: 64.048)', 1, 0, 0, 0, 0, 0, 0, 0, 30179, 1),
)SQL"
			+ R"SQL(	(181, 'Adept''s Fellowship of Benefit Extension IV', 2, 181, 41387, '+20% Beneficial Spell Extension (Effect level 70; kit: Aura of Benefit Extension; bundle: Yellow Fir; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 30180, 1),
	(182, 'Expert''s Fellowship of Benefit Extension I', 2, 182, 41388, '+5% Beneficial Spell Extension (Effect level 75; kit: Aura of Benefit Extension; bundle: Red Briarwood; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 30181, 1),
	(183, 'Expert''s Fellowship of Benefit Extension II', 2, 183, 41389, '+10% Beneficial Spell Extension (Effect level 75; kit: Aura of Benefit Extension; bundle: Dark Brown Briarwood; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 30182, 1),
	(184, 'Expert''s Fellowship of Benefit Extension III', 2, 184, 41390, '+15% Beneficial Spell Extension (Effect level 75; kit: Aura of Benefit Extension; bundle: Light Brown Briarwood; source price/use: 101.848)', 1, 0, 0, 0, 0, 0, 0, 0, 30183, 1),
	(185, 'Expert''s Fellowship of Benefit Extension IV', 2, 185, 41391, '+20% Beneficial Spell Extension (Effect level 75; kit: Aura of Benefit Extension; bundle: Yellow Briarwood; source price/use: 127.048)', 1, 0, 0, 0, 0, 0, 0, 0, 30184, 1),
	(186, 'Initiate''s Fellowship of Cleave', 3, 186, 41392, '+6% Critical Hits (Effect level -; kit: Aura of Cleave; bundle: Yellow Elm; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 40185, 1),
	(187, 'Apprentice''s Fellowship of Cleave', 3, 187, 41393, '+12% Critical Hits (Effect level -; kit: Aura of Cleave; bundle: Yellow Alder; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 40186, 1),
	(188, 'Neophyte''s Fellowship of Cleave', 3, 188, 41394, '+18% Critical Hits (Effect level -; kit: Aura of Cleave; bundle: Yellow Maple; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 40187, 1),
	(189, 'Journeyman''s Fellowship of Cleave', 3, 189, 41395, '+24% Critical Hits (Effect level -; kit: Aura of Cleave; bundle: Yellow Ash; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 40188, 1),
	(190, 'Adept''s Fellowship of Cleave', 3, 190, 41396, '+30% Critical Hits (Effect level -; kit: Aura of Cleave; bundle: Yellow Fir; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 40189, 1),
	(191, 'Expert''s Fellowship of Cleave', 3, 191, 41397, '+36% Critical Hits (Effect level -; kit: Aura of Cleave; bundle: Yellow Briarwood; source price/use: 127.048)', 1, 0, 0, 0, 0, 0, 0, 0, 40190, 1),
	(192, 'Initiate''s Fellowship of Ferocity', 3, 192, 41398, '+1% Double Attack? (Effect level -; kit: Aura of Ferocity; bundle: Yellow Elm; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 40191, 1),
	(193, 'Apprentice''s Fellowship of Ferocity', 3, 193, 41399, '+2% Double Attack? (Effect level -; kit: Aura of Ferocity; bundle: Yellow Alder; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 40192, 1),
	(194, 'Neophyte''s Fellowship of Ferocity', 3, 194, 41400, '+3% Double Attack? (Effect level -; kit: Aura of Ferocity; bundle: Yellow Maple; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 40193, 1),
	(195, 'Journeyman''s Fellowship of Ferocity', 3, 195, 41401, '+4% Double Attack? (Effect level -; kit: Aura of Ferocity; bundle: Yellow Ash; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 40194, 1),
	(196, 'Adept''s Fellowship of Ferocity', 3, 196, 41402, '+5% Double Attack? (Effect level -; kit: Aura of Ferocity; bundle: Yellow Fir; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 40195, 1),
	(197, 'Expert''s Fellowship of Ferocity', 3, 197, 41403, '+6% Double Attack? (Effect level -; kit: Aura of Ferocity; bundle: Yellow Briarwood; source price/use: 127.048)', 1, 0, 0, 0, 0, 0, 0, 0, 40196, 1),
	(198, 'Initiate''s Fellowship of Sharpshooting', 3, 198, 41404, '+1% To Hit Achery/Throwing? (Effect level -; kit: Aura of Sharpshooting; bundle: Yellow Elm; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 40197, 1),
	(199, 'Apprentice''s Fellowship of Sharpshooting', 3, 199, 41405, '+2% To Hit Achery/Throwing? (Effect level -; kit: Aura of Sharpshooting; bundle: Yellow Alder; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 40198, 1),
	(200, 'Neophyte''s Fellowship of Sharpshooting', 3, 200, 41406, '+3% To Hit Achery/Throwing? (Effect level -; kit: Aura of Sharpshooting; bundle: Yellow Maple; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 40199, 1),
	(201, 'Journeyman''s Fellowship of Sharpshooting', 3, 201, 41407, '+4% To Hit Achery/Throwing? (Effect level -; kit: Aura of Sharpshooting; bundle: Yellow Ash; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 40200, 1),
	(202, 'Adept''s Fellowship of Sharpshooting', 3, 202, 41408, '+5% To Hit Achery/Throwing? (Effect level -; kit: Aura of Sharpshooting; bundle: Yellow Fir; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 40201, 1),
	(203, 'Expert''s Fellowship of Sharpshooting', 3, 203, 41409, '+6% To Hit Achery/Throwing? (Effect level -; kit: Aura of Sharpshooting; bundle: Yellow Briarwood; source price/use: 127.048)', 1, 0, 0, 0, 0, 0, 0, 0, 40202, 1),
	(204, 'Initiate''s Fellowship of Evasion', 3, 204, 41410, '+3% Dodge (Effect level -; kit: Aura of Evasion; bundle: Yellow Elm; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 40203, 1),
	(205, 'Apprentice''s Fellowship of Evasion', 3, 205, 41411, '+6% Dodge (Effect level -; kit: Aura of Evasion; bundle: Yellow Alder; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 40204, 1),
	(206, 'Neophyte''s Fellowship of Evasion', 3, 206, 41412, '+9% Dodge (Effect level -; kit: Aura of Evasion; bundle: Yellow Maple; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 40205, 1),
	(207, 'Journeyman''s Fellowship of Evasion', 3, 207, 41413, '+12% Dodge (Effect level -; kit: Aura of Evasion; bundle: Yellow Ash; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 40206, 1),
	(208, 'Adept''s Fellowship of Evasion', 3, 208, 41414, '+15% Dodge (Effect level -; kit: Aura of Evasion; bundle: Yellow Fir; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 40207, 1),
	(209, 'Expert''s Fellowship of Evasion', 3, 209, 41415, '+18% Dodge (Effect level -; kit: Aura of Evasion; bundle: Yellow Briarwood; source price/use: 127.048)', 1, 0, 0, 0, 0, 0, 0, 0, 40208, 1),
	(210, 'Initiate''s Fellowship of Prevention', 3, 210, 41416, '+2% Parry/Block (Effect level -; kit: Aura of Prevention; bundle: Yellow Elm; source price/use: 29.398)', 1, 0, 0, 0, 0, 0, 0, 0, 40209, 1),
	(211, 'Apprentice''s Fellowship of Prevention', 3, 211, 41417, '+4% Parry/Block (Effect level -; kit: Aura of Prevention; bundle: Yellow Alder; source price/use: 32.548)', 1, 0, 0, 0, 0, 0, 0, 0, 40210, 1),
	(212, 'Neophyte''s Fellowship of Prevention', 3, 212, 41418, '+6% Parry/Block (Effect level -; kit: Aura of Prevention; bundle: Yellow Maple; source price/use: 38.848)', 1, 0, 0, 0, 0, 0, 0, 0, 40211, 1),
	(213, 'Journeyman''s Fellowship of Prevention', 3, 213, 41419, '+8% Parry/Block (Effect level -; kit: Aura of Prevention; bundle: Yellow Ash; source price/use: 51.448)', 1, 0, 0, 0, 0, 0, 0, 0, 40212, 1),
	(214, 'Adept''s Fellowship of Prevention', 3, 214, 41420, '+10% Parry/Block (Effect level -; kit: Aura of Prevention; bundle: Yellow Fir; source price/use: 76.648)', 1, 0, 0, 0, 0, 0, 0, 0, 40213, 1),
	(215, 'Expert''s Fellowship of Prevention', 3, 215, 41421, '+12% Parry/Block (Effect level -; kit: Aura of Prevention; bundle: Yellow Briarwood; source price/use: 127.048)', 1, 0, 0, 0, 0, 0, 0, 0, 40214, 1),
	(216, 'Initiate''s Fellowship of the Beast', 4, 216, 41422, '+15/+3 Strength/Cap (Effect level -; kit: Aura of Strength; bundle: Red Elm; source price/use: 6.036)', 1, 0, 0, 0, 0, 0, 0, 0, 50215, 1),
	(217, 'Apprentice''s Fellowship of the Beast', 4, 217, 41423, '+30/+6 Strength/Cap (Effect level -; kit: Aura of Strength; bundle: Red Alder; source price/use: 6.823)', 1, 0, 0, 0, 0, 0, 0, 0, 50216, 1),
	(218, 'Neophyte''s Fellowship of the Beast', 4, 218, 41424, '+45/+9 Strength/Cap (Effect level -; kit: Aura of Strength; bundle: Red Maple; source price/use: 8.398)', 1, 0, 0, 0, 0, 0, 0, 0, 50217, 1),
	(219, 'Journeyman''s Fellowship of the Beast', 4, 219, 41425, '+60/+12 Strength/Cap (Effect level -; kit: Aura of Strength; bundle: Red Ash; source price/use: 11.548)', 1, 0, 0, 0, 0, 0, 0, 0, 50218, 1),
	(220, 'Adept''s Fellowship of the Beast', 4, 220, 41426, '+75/+15 Strength/Cap (Effect level -; kit: Aura of Strength; bundle: Red Fir; source price/use: 17.848)', 1, 0, 0, 0, 0, 0, 0, 0, 50219, 1),
	(221, 'Expert''s Fellowship of the Beast', 4, 221, 41427, '+90/+18 Strength/Cap (Effect level -; kit: Aura of Strength; bundle: Red Briarwood; source price/use: 30.448)', 1, 0, 0, 0, 0, 0, 0, 0, 50220, 1),
	(222, 'Specialist''s Fellowship of the Beast', 4, 222, 41428, '+105/+21 Strength/Cap (Effect level -; kit: Aura of Strength; bundle: Red Oak; source price/use: 36.648)', 1, 0, 0, 0, 0, 0, 0, 0, 50221, 1),
	(223, 'Disciple''s Fellowship of the Beast', 4, 223, 41429, '+120/+24 Strength/Cap (Effect level -; kit: Aura of Strength; bundle: Red Teak; source price/use: 42.948)', 1, 0, 0, 0, 0, 0, 0, 0, 50222, 1),
	(224, 'Master''s Fellowship of the Beast', 4, 224, 41430, '+135/+27 Strength/Cap (Effect level -; kit: Aura of Strength; bundle: Red Sandalwood; source price/use: 49.248)', 1, 0, 0, 0, 0, 0, 0, 0, 50223, 1),
	(225, 'Grandmaster''s Fellowship of the Beast', 4, 225, 41431, '+150/+30 Strength/Cap (Effect level -; kit: Aura of Strength; bundle: Red Ironwood; source price/use: 55.548)', 1, 0, 0, 0, 0, 0, 0, 0, 50224, 1),
	(226, 'Initiate''s Fellowship of the Ursine', 4, 226, 41432, '+15/+3 Stamina/Cap (Effect level -; kit: Aura of Stamina; bundle: Red Elm; source price/use: 6.036)', 1, 0, 0, 0, 0, 0, 0, 0, 50225, 1),
	(227, 'Apprentice''s Fellowship of the Ursine', 4, 227, 41433, '+30/+6 Stamina/Cap (Effect level -; kit: Aura of Stamina; bundle: Red Alder; source price/use: 6.823)', 1, 0, 0, 0, 0, 0, 0, 0, 50226, 1),
	(228, 'Neophyte''s Fellowship of the Ursine', 4, 228, 41434, '+45/+9 Stamina/Cap (Effect level -; kit: Aura of Stamina; bundle: Red Maple; source price/use: 8.398)', 1, 0, 0, 0, 0, 0, 0, 0, 50227, 1),
	(229, 'Journeyman''s Fellowship of the Ursine', 4, 229, 41435, '+60/+12 Stamina/Cap (Effect level -; kit: Aura of Stamina; bundle: Red Ash; source price/use: 11.548)', 1, 0, 0, 0, 0, 0, 0, 0, 50228, 1),
	(230, 'Adept''s Fellowship of the Ursine', 4, 230, 41436, '+75/+15 Stamina/Cap (Effect level -; kit: Aura of Stamina; bundle: Red Fir; source price/use: 17.848)', 1, 0, 0, 0, 0, 0, 0, 0, 50229, 1),
	(231, 'Expert''s Fellowship of the Ursine', 4, 231, 41437, '+90/+18 Stamina/Cap (Effect level -; kit: Aura of Stamina; bundle: Red Briarwood; source price/use: 30.448)', 1, 0, 0, 0, 0, 0, 0, 0, 50230, 1),
	(232, 'Specialist''s Fellowship of the Ursine', 4, 232, 41438, '+105/+21 Stamina/Cap (Effect level -; kit: Aura of Stamina; bundle: Red Oak; source price/use: 36.648)', 1, 0, 0, 0, 0, 0, 0, 0, 50231, 1),
	(233, 'Disciple''s Fellowship of the Ursine', 4, 233, 41439, '+120/+24 Stamina/Cap (Effect level -; kit: Aura of Stamina; bundle: Red Teak; source price/use: 42.948)', 1, 0, 0, 0, 0, 0, 0, 0, 50232, 1),
	(234, 'Master''s Fellowship of the Ursine', 4, 234, 41440, '+135/+27 Stamina/Cap (Effect level -; kit: Aura of Stamina; bundle: Red Sandalwood; source price/use: 49.248)', 1, 0, 0, 0, 0, 0, 0, 0, 50233, 1),
	(235, 'Grandmaster''s Fellowship of the Ursine', 4, 235, 41441, '+150/+30 Stamina/Cap (Effect level -; kit: Aura of Stamina; bundle: Red Ironwood; source price/use: 55.548)', 1, 0, 0, 0, 0, 0, 0, 0, 50234, 1),
	(236, 'Initiate''s Fellowship of the Simian', 4, 236, 41442, '+15/+3 Dexterity/Cap (Effect level -; kit: Aura of Dexterity; bundle: Red Elm; source price/use: 6.036)', 1, 0, 0, 0, 0, 0, 0, 0, 50235, 1),
	(237, 'Apprentice''s Fellowship of the Simian', 4, 237, 41443, '+30/+6 Dexterity/Cap (Effect level -; kit: Aura of Dexterity; bundle: Red Alder; source price/use: 6.823)', 1, 0, 0, 0, 0, 0, 0, 0, 50236, 1),
	(238, 'Neophyte''s Fellowship of the Simian', 4, 238, 41444, '+45/+9 Dexterity/Cap (Effect level -; kit: Aura of Dexterity; bundle: Red Maple; source price/use: 8.398)', 1, 0, 0, 0, 0, 0, 0, 0, 50237, 1),
	(239, 'Journeyman''s Fellowship of the Simian', 4, 239, 41445, '+60/+12 Dexterity/Cap (Effect level -; kit: Aura of Dexterity; bundle: Red Ash; source price/use: 11.548)', 1, 0, 0, 0, 0, 0, 0, 0, 50238, 1),
	(240, 'Adept''s Fellowship of the Simian', 4, 240, 41446, '+75/+15 Dexterity/Cap (Effect level -; kit: Aura of Dexterity; bundle: Red Fir; source price/use: 17.848)', 1, 0, 0, 0, 0, 0, 0, 0, 50239, 1),
	(241, 'Expert''s Fellowship of the Simian', 4, 241, 41447, '+90/+18 Dexterity/Cap (Effect level -; kit: Aura of Dexterity; bundle: Red Briarwood; source price/use: 30.448)', 1, 0, 0, 0, 0, 0, 0, 0, 50240, 1),
	(242, 'Specialist''s Fellowship of the Simian', 4, 242, 41448, '+105/+21 Dexterity/Cap (Effect level -; kit: Aura of Dexterity; bundle: Red Oak; source price/use: 36.648)', 1, 0, 0, 0, 0, 0, 0, 0, 50241, 1),
	(243, 'Disciple''s Fellowship of the Simian', 4, 243, 41449, '+120/+24 Dexterity/Cap (Effect level -; kit: Aura of Dexterity; bundle: Red Teak; source price/use: 42.948)', 1, 0, 0, 0, 0, 0, 0, 0, 50242, 1),
	(244, 'Master''s Fellowship of the Simian', 4, 244, 41450, '+135/+27 Dexterity/Cap (Effect level -; kit: Aura of Dexterity; bundle: Red Sandalwood; source price/use: 49.248)', 1, 0, 0, 0, 0, 0, 0, 0, 50243, 1),
	(245, 'Grandmaster''s Fellowship of the Simian', 4, 245, 41451, '+150/+30 Dexterity/Cap (Effect level -; kit: Aura of Dexterity; bundle: Red Ironwood; source price/use: 55.548)', 1, 0, 0, 0, 0, 0, 0, 0, 50244, 1),
	(246, 'Initiate''s Fellowship of the Feline', 4, 246, 41452, '+15/+3 Agility/Cap (Effect level -; kit: Aura of Agility; bundle: Red Elm; source price/use: 6.036)', 1, 0, 0, 0, 0, 0, 0, 0, 50245, 1),
)SQL"
			+ R"SQL(	(247, 'Apprentice''s Fellowship of the Feline', 4, 247, 41453, '+30/+6 Agility/Cap (Effect level -; kit: Aura of Agility; bundle: Red Alder; source price/use: 6.823)', 1, 0, 0, 0, 0, 0, 0, 0, 50246, 1),
	(248, 'Neophyte''s Fellowship of the Feline', 4, 248, 41454, '+45/+9 Agility/Cap (Effect level -; kit: Aura of Agility; bundle: Red Maple; source price/use: 8.398)', 1, 0, 0, 0, 0, 0, 0, 0, 50247, 1),
	(249, 'Journeyman''s Fellowship of the Feline', 4, 249, 41455, '+60/+12 Agility/Cap (Effect level -; kit: Aura of Agility; bundle: Red Ash; source price/use: 11.548)', 1, 0, 0, 0, 0, 0, 0, 0, 50248, 1),
	(250, 'Adept''s Fellowship of the Feline', 4, 250, 41456, '+75/+15 Agility/Cap (Effect level -; kit: Aura of Agility; bundle: Red Fir; source price/use: 17.848)', 1, 0, 0, 0, 0, 0, 0, 0, 50249, 1),
	(251, 'Expert''s Fellowship of the Feline', 4, 251, 41457, '+90/+18 Agility/Cap (Effect level -; kit: Aura of Agility; bundle: Red Briarwood; source price/use: 30.448)', 1, 0, 0, 0, 0, 0, 0, 0, 50250, 1),
	(252, 'Specialist''s Fellowship of the Feline', 4, 252, 41458, '+105/+21 Agility/Cap (Effect level -; kit: Aura of Agility; bundle: Red Oak; source price/use: 36.648)', 1, 0, 0, 0, 0, 0, 0, 0, 50251, 1),
	(253, 'Disciple''s Fellowship of the Feline', 4, 253, 41459, '+120/+24 Agility/Cap (Effect level -; kit: Aura of Agility; bundle: Red Teak; source price/use: 42.948)', 1, 0, 0, 0, 0, 0, 0, 0, 50252, 1),
	(254, 'Master''s Fellowship of the Feline', 4, 254, 41460, '+135/+27 Agility/Cap (Effect level -; kit: Aura of Agility; bundle: Red Sandalwood; source price/use: 49.248)', 1, 0, 0, 0, 0, 0, 0, 0, 50253, 1),
	(255, 'Grandmaster''s Fellowship of the Feline', 4, 255, 41461, '+150/+30 Agility/Cap (Effect level -; kit: Aura of Agility; bundle: Red Ironwood; source price/use: 55.548)', 1, 0, 0, 0, 0, 0, 0, 0, 50254, 1),
	(256, 'Initiate''s Fellowship of the Cetecean', 4, 256, 41462, '+15/+3 Intelligence/Cap (Effect level -; kit: Aura of Intelligence; bundle: Red Elm; source price/use: 6.036)', 1, 0, 0, 0, 0, 0, 0, 0, 50255, 1),
	(257, 'Apprentice''s Fellowship of the Cetecean', 4, 257, 41463, '+30/+6 Intelligence/Cap (Effect level -; kit: Aura of Intelligence; bundle: Red Alder; source price/use: 6.823)', 1, 0, 0, 0, 0, 0, 0, 0, 50256, 1),
	(258, 'Neophyte''s Fellowship of the Cetecean', 4, 258, 41464, '+45/+9 Intelligence/Cap (Effect level -; kit: Aura of Intelligence; bundle: Red Maple; source price/use: 8.398)', 1, 0, 0, 0, 0, 0, 0, 0, 50257, 1),
	(259, 'Journeyman''s Fellowship of the Cetecean', 4, 259, 41465, '+60/+12 Intelligence/Cap (Effect level -; kit: Aura of Intelligence; bundle: Red Ash; source price/use: 11.548)', 1, 0, 0, 0, 0, 0, 0, 0, 50258, 1),
	(260, 'Adept''s Fellowship of the Cetecean', 4, 260, 41466, '+75/+15 Intelligence/Cap (Effect level -; kit: Aura of Intelligence; bundle: Red Fir; source price/use: 17.848)', 1, 0, 0, 0, 0, 0, 0, 0, 50259, 1),
	(261, 'Expert''s Fellowship of the Cetecean', 4, 261, 41467, '+90/+18 Intelligence/Cap (Effect level -; kit: Aura of Intelligence; bundle: Red Briarwood; source price/use: 30.448)', 1, 0, 0, 0, 0, 0, 0, 0, 50260, 1),
	(262, 'Specialist''s Fellowship of the Cetecean', 4, 262, 41468, '+105/+21 Intelligence/Cap (Effect level -; kit: Aura of Intelligence; bundle: Red Oak; source price/use: 36.648)', 1, 0, 0, 0, 0, 0, 0, 0, 50261, 1),
	(263, 'Disciple''s Fellowship of the Cetecean', 4, 263, 41469, '+120/+24 Intelligence/Cap (Effect level -; kit: Aura of Intelligence; bundle: Red Teak; source price/use: 42.948)', 1, 0, 0, 0, 0, 0, 0, 0, 50262, 1),
	(264, 'Master''s Fellowship of the Cetecean', 4, 264, 41470, '+135/+27 Intelligence/Cap (Effect level -; kit: Aura of Intelligence; bundle: Red Sandalwood; source price/use: 49.248)', 1, 0, 0, 0, 0, 0, 0, 0, 50263, 1),
	(265, 'Grandmaster''s Fellowship of the Cetecean', 4, 265, 41471, '+150/+30 Intelligence/Cap (Effect level -; kit: Aura of Intelligence; bundle: Red Ironwood; source price/use: 55.548)', 1, 0, 0, 0, 0, 0, 0, 0, 50264, 1),
	(266, 'Initiate''s Fellowship of the Avian', 4, 266, 41472, '+15/+3 Wisdom/Cap (Effect level -; kit: Aura of Wisdom; bundle: Red Elm; source price/use: 6.036)', 1, 0, 0, 0, 0, 0, 0, 0, 50265, 1),
	(267, 'Apprentice''s Fellowship of the Avian', 4, 267, 41473, '+30/+6 Wisdom/Cap (Effect level -; kit: Aura of Wisdom; bundle: Red Alder; source price/use: 6.823)', 1, 0, 0, 0, 0, 0, 0, 0, 50266, 1),
	(268, 'Neophyte''s Fellowship of the Avian', 4, 268, 41474, '+45/+9 Wisdom/Cap (Effect level -; kit: Aura of Wisdom; bundle: Red Maple; source price/use: 8.398)', 1, 0, 0, 0, 0, 0, 0, 0, 50267, 1),
	(269, 'Journeyman''s Fellowship of the Avian', 4, 269, 41475, '+60/+12 Wisdom/Cap (Effect level -; kit: Aura of Wisdom; bundle: Red Ash; source price/use: 11.548)', 1, 0, 0, 0, 0, 0, 0, 0, 50268, 1),
	(270, 'Adept''s Fellowship of the Avian', 4, 270, 41476, '+75/+15 Wisdom/Cap (Effect level -; kit: Aura of Wisdom; bundle: Red Fir; source price/use: 17.848)', 1, 0, 0, 0, 0, 0, 0, 0, 50269, 1),
	(271, 'Expert''s Fellowship of the Avian', 4, 271, 41477, '+90/+18 Wisdom/Cap (Effect level -; kit: Aura of Wisdom; bundle: Red Briarwood; source price/use: 30.448)', 1, 0, 0, 0, 0, 0, 0, 0, 50270, 1),
	(272, 'Specialist''s Fellowship of the Avian', 4, 272, 41478, '+105/+21 Wisdom/Cap (Effect level -; kit: Aura of Wisdom; bundle: Red Oak; source price/use: 36.648)', 1, 0, 0, 0, 0, 0, 0, 0, 50271, 1),
	(273, 'Disciple''s Fellowship of the Avian', 4, 273, 41479, '+120/+24 Wisdom/Cap (Effect level -; kit: Aura of Wisdom; bundle: Red Teak; source price/use: 42.948)', 1, 0, 0, 0, 0, 0, 0, 0, 50272, 1),
	(274, 'Master''s Fellowship of the Avian', 4, 274, 41480, '+135/+27 Wisdom/Cap (Effect level -; kit: Aura of Wisdom; bundle: Red Sandalwood; source price/use: 49.248)', 1, 0, 0, 0, 0, 0, 0, 0, 50273, 1),
	(275, 'Grandmaster''s Fellowship of the Avian', 4, 275, 41481, '+150/+30 Wisdom/Cap (Effect level -; kit: Aura of Wisdom; bundle: Red Ironwood; source price/use: 55.548)', 1, 0, 0, 0, 0, 0, 0, 0, 50274, 1),
	(276, 'Initiate''s Fellowship of the Serpentine', 4, 276, 41482, '+15/+3 Charisma/Cap (Effect level -; kit: Aura of Charisma; bundle: Red Elm; source price/use: 6.036)', 1, 0, 0, 0, 0, 0, 0, 0, 50275, 1),
	(277, 'Apprentice''s Fellowship of the Serpentine', 4, 277, 41483, '+30/+6 Charisma/Cap (Effect level -; kit: Aura of Charisma; bundle: Red Alder; source price/use: 6.823)', 1, 0, 0, 0, 0, 0, 0, 0, 50276, 1),
	(278, 'Neophyte''s Fellowship of the Serpentine', 4, 278, 41484, '+45/+9 Charisma/Cap (Effect level -; kit: Aura of Charisma; bundle: Red Maple; source price/use: 8.398)', 1, 0, 0, 0, 0, 0, 0, 0, 50277, 1),
	(279, 'Journeyman''s Fellowship of the Serpentine', 4, 279, 41485, '+60/+12 Charisma/Cap (Effect level -; kit: Aura of Charisma; bundle: Red Ash; source price/use: 11.548)', 1, 0, 0, 0, 0, 0, 0, 0, 50278, 1),
	(280, 'Adept''s Fellowship of the Serpentine', 4, 280, 41486, '+75/+15 Charisma/Cap (Effect level -; kit: Aura of Charisma; bundle: Red Fir; source price/use: 17.848)', 1, 0, 0, 0, 0, 0, 0, 0, 50279, 1),
	(281, 'Expert''s Fellowship of the Serpentine', 4, 281, 41487, '+90/+18 Charisma/Cap (Effect level -; kit: Aura of Charisma; bundle: Red Briarwood; source price/use: 30.448)', 1, 0, 0, 0, 0, 0, 0, 0, 50280, 1),
	(282, 'Specialist''s Fellowship of the Serpentine', 4, 282, 41488, '+105/+21 Charisma/Cap (Effect level -; kit: Aura of Charisma; bundle: Red Oak; source price/use: 36.648)', 1, 0, 0, 0, 0, 0, 0, 0, 50281, 1),
	(283, 'Disciple''s Fellowship of the Serpentine', 4, 283, 41489, '+120/+24 Charisma/Cap (Effect level -; kit: Aura of Charisma; bundle: Red Teak; source price/use: 42.948)', 1, 0, 0, 0, 0, 0, 0, 0, 50282, 1),
	(284, 'Master''s Fellowship of the Serpentine', 4, 284, 41490, '+135/+27 Charisma/Cap (Effect level -; kit: Aura of Charisma; bundle: Red Sandalwood; source price/use: 49.248)', 1, 0, 0, 0, 0, 0, 0, 0, 50283, 1),
	(285, 'Grandmaster''s Fellowship of the Serpentine', 4, 285, 41491, '+150/+30 Charisma/Cap (Effect level -; kit: Aura of Charisma; bundle: Red Ironwood; source price/use: 55.548)', 1, 0, 0, 0, 0, 0, 0, 0, 50284, 1),
	(286, 'Initiate''s Fellowship of Druzzil', 5, 286, 41492, '+15/+3 Resist Magic/Cap (Effect level -; kit: Aura of Magic; bundle: Dark Brown Elm; source price/use: 12.073)', 1, 0, 0, 0, 0, 0, 0, 0, 60285, 1),
	(287, 'Apprentice''s Fellowship of Druzzil', 5, 287, 41493, '+30/+6 Resist Magic/Cap (Effect level -; kit: Aura of Magic; bundle: Dark Brown Alder; source price/use: 13.648)', 1, 0, 0, 0, 0, 0, 0, 0, 60286, 1),
	(288, 'Neophyte''s Fellowship of Druzzil', 5, 288, 41494, '+45/+9 Resist Magic/Cap (Effect level -; kit: Aura of Magic; bundle: Dark Brown Maple; source price/use: 16.798)', 1, 0, 0, 0, 0, 0, 0, 0, 60287, 1),
	(289, 'Journeyman''s Fellowship of Druzzil', 5, 289, 41495, '+60/+12 Resist Magic/Cap (Effect level -; kit: Aura of Magic; bundle: Dark Brown Ash; source price/use: 23.098)', 1, 0, 0, 0, 0, 0, 0, 0, 60288, 1),
	(290, 'Adept''s Fellowship of Druzzil', 5, 290, 41496, '+75/+15 Resist Magic/Cap (Effect level -; kit: Aura of Magic; bundle: Dark Brown Fir; source price/use: 35.698)', 1, 0, 0, 0, 0, 0, 0, 0, 60289, 1),
	(291, 'Expert''s Fellowship of Druzzil', 5, 291, 41497, '+90/+18 Resist Magic/Cap (Effect level -; kit: Aura of Magic; bundle: Dark Brown Briarwood; source price/use: 60.898)', 1, 0, 0, 0, 0, 0, 0, 0, 60290, 1),
	(292, 'Specialist''s Fellowship of Druzzil', 5, 292, 41498, '+105/+21 Resist Magic/Cap (Effect level -; kit: Aura of Magic; bundle: Dark Brown Oak; source price/use: 73.498)', 1, 0, 0, 0, 0, 0, 0, 0, 60291, 1),
	(293, 'Disciple''s Fellowship of Druzzil', 5, 293, 41499, '+120/+24 Resist Magic/Cap (Effect level -; kit: Aura of Magic; bundle: Dark Brown Teak; source price/use: 76.098)', 1, 0, 0, 0, 0, 0, 0, 0, 60292, 1),
	(294, 'Master''s Fellowship of Druzzil', 5, 294, 41500, '+135/+27 Resist Magic/Cap (Effect level -; kit: Aura of Magic; bundle: Dark Brown Sandalwood; source price/use: 98.698)', 1, 0, 0, 0, 0, 0, 0, 0, 60293, 1),
	(295, 'Grandmaster''s Fellowship of Druzzil', 5, 295, 41501, '+150/+30 Resist Magic/Cap (Effect level -; kit: Aura of Magic; bundle: Dark Brown Ironwood; source price/use: 111.298)', 1, 0, 0, 0, 0, 0, 0, 0, 60294, 1),
	(296, 'Initiate''s Fellowship of Fennin', 5, 296, 41502, '+15/+3 Resist Fire/Cap (Effect level -; kit: Aura of Flame; bundle: Dark Brown Elm; source price/use: 12.073)', 1, 0, 0, 0, 0, 0, 0, 0, 60295, 1),
	(297, 'Apprentice''s Fellowship of Fennin', 5, 297, 41503, '+30/+6 Resist Fire/Cap (Effect level -; kit: Aura of Flame; bundle: Dark Brown Alder; source price/use: 13.648)', 1, 0, 0, 0, 0, 0, 0, 0, 60296, 1),
	(298, 'Neophyte''s Fellowship of Fennin', 5, 298, 41504, '+45/+9 Resist Fire/Cap (Effect level -; kit: Aura of Flame; bundle: Dark Brown Maple; source price/use: 16.798)', 1, 0, 0, 0, 0, 0, 0, 0, 60297, 1),
	(299, 'Journeyman''s Fellowship of Fennin', 5, 299, 41505, '+60/+12 Resist Fire/Cap (Effect level -; kit: Aura of Flame; bundle: Dark Brown Ash; source price/use: 23.098)', 1, 0, 0, 0, 0, 0, 0, 0, 60298, 1),
	(300, 'Adept''s Fellowship of Fennin', 5, 300, 41506, '+75/+15 Resist Fire/Cap (Effect level -; kit: Aura of Flame; bundle: Dark Brown Fir; source price/use: 35.698)', 1, 0, 0, 0, 0, 0, 0, 0, 60299, 1),
	(301, 'Expert''s Fellowship of Fennin', 5, 301, 41507, '+90/+18 Resist Fire/Cap (Effect level -; kit: Aura of Flame; bundle: Dark Brown Briarwood; source price/use: 60.898)', 1, 0, 0, 0, 0, 0, 0, 0, 60300, 1),
	(302, 'Specialist''s Fellowship of Fennin', 5, 302, 41508, '+105/+21 Resist Fire/Cap (Effect level -; kit: Aura of Flame; bundle: Dark Brown Oak; source price/use: 73.498)', 1, 0, 0, 0, 0, 0, 0, 0, 60301, 1),
	(303, 'Disciple''s Fellowship of Fennin', 5, 303, 41509, '+120/+24 Resist Fire/Cap (Effect level -; kit: Aura of Flame; bundle: Dark Brown Teak; source price/use: 76.098)', 1, 0, 0, 0, 0, 0, 0, 0, 60302, 1),
	(304, 'Master''s Fellowship of Fennin', 5, 304, 41510, '+135/+27 Resist Fire/Cap (Effect level -; kit: Aura of Flame; bundle: Dark Brown Sandalwood; source price/use: 98.698)', 1, 0, 0, 0, 0, 0, 0, 0, 60303, 1),
	(305, 'Grandmaster''s Fellowship of Fennin', 5, 305, 41511, '+150/+30 Resist Fire/Cap (Effect level -; kit: Aura of Flame; bundle: Dark Brown Ironwood; source price/use: 111.298)', 1, 0, 0, 0, 0, 0, 0, 0, 60304, 1),
	(306, 'Initiate''s Fellowship of E''ci', 5, 306, 41512, '+15/+3 Resist Cold/Cap (Effect level -; kit: Aura of Frost; bundle: Dark Brown Elm; source price/use: 12.073)', 1, 0, 0, 0, 0, 0, 0, 0, 60305, 1),
	(307, 'Apprentice''s Fellowship of E''ci', 5, 307, 41513, '+30/+6 Resist Cold/Cap (Effect level -; kit: Aura of Frost; bundle: Dark Brown Alder; source price/use: 13.648)', 1, 0, 0, 0, 0, 0, 0, 0, 60306, 1),
	(308, 'Neophyte''s Fellowship of E''ci', 5, 308, 41514, '+45/+9 Resist Cold/Cap (Effect level -; kit: Aura of Frost; bundle: Dark Brown Maple; source price/use: 16.798)', 1, 0, 0, 0, 0, 0, 0, 0, 60307, 1),
	(309, 'Journeyman''s Fellowship of E''ci', 5, 309, 41515, '+60/+12 Resist Cold/Cap (Effect level -; kit: Aura of Frost; bundle: Dark Brown Ash; source price/use: 23.098)', 1, 0, 0, 0, 0, 0, 0, 0, 60308, 1),
	(310, 'Adept''s Fellowship of E''ci', 5, 310, 41516, '+75/+15 Resist Cold/Cap (Effect level -; kit: Aura of Frost; bundle: Dark Brown Fir; source price/use: 35.698)', 1, 0, 0, 0, 0, 0, 0, 0, 60309, 1),
	(311, 'Expert''s Fellowship of E''ci', 5, 311, 41517, '+90/+18 Resist Cold/Cap (Effect level -; kit: Aura of Frost; bundle: Dark Brown Briarwood; source price/use: 60.898)', 1, 0, 0, 0, 0, 0, 0, 0, 60310, 1),
	(312, 'Specialist''s Fellowship of E''ci', 5, 312, 41518, '+105/+21 Resist Cold/Cap (Effect level -; kit: Aura of Frost; bundle: Dark Brown Oak; source price/use: 73.498)', 1, 0, 0, 0, 0, 0, 0, 0, 60311, 1),
)SQL"
			+ R"SQL(	(313, 'Disciple''s Fellowship of E''ci', 5, 313, 41519, '+120/+24 Resist Cold/Cap (Effect level -; kit: Aura of Frost; bundle: Dark Brown Teak; source price/use: 76.098)', 1, 0, 0, 0, 0, 0, 0, 0, 60312, 1),
	(314, 'Master''s Fellowship of E''ci', 5, 314, 41520, '+135/+27 Resist Cold/Cap (Effect level -; kit: Aura of Frost; bundle: Dark Brown Sandalwood; source price/use: 98.698)', 1, 0, 0, 0, 0, 0, 0, 0, 60313, 1),
	(315, 'Grandmaster''s Fellowship of E''ci', 5, 315, 41521, '+150/+30 Resist Cold/Cap (Effect level -; kit: Aura of Frost; bundle: Dark Brown Ironwood; source price/use: 111.298)', 1, 0, 0, 0, 0, 0, 0, 0, 60314, 1),
	(316, 'Initiate''s Fellowship of Saryn', 5, 316, 41522, '+15/+3 Resist Poison/Cap (Effect level -; kit: Aura of Poison; bundle: Dark Brown Elm; source price/use: 12.073)', 1, 0, 0, 0, 0, 0, 0, 0, 60315, 1),
	(317, 'Apprentice''s Fellowship of Saryn', 5, 317, 41523, '+30/+6 Resist Poison/Cap (Effect level -; kit: Aura of Poison; bundle: Dark Brown Alder; source price/use: 13.648)', 1, 0, 0, 0, 0, 0, 0, 0, 60316, 1),
	(318, 'Neophyte''s Fellowship of Saryn', 5, 318, 41524, '+45/+9 Resist Poison/Cap (Effect level -; kit: Aura of Poison; bundle: Dark Brown Maple; source price/use: 16.798)', 1, 0, 0, 0, 0, 0, 0, 0, 60317, 1),
	(319, 'Journeyman''s Fellowship of Saryn', 5, 319, 41525, '+60/+12 Resist Poison/Cap (Effect level -; kit: Aura of Poison; bundle: Dark Brown Ash; source price/use: 23.098)', 1, 0, 0, 0, 0, 0, 0, 0, 60318, 1),
	(320, 'Adept''s Fellowship of Saryn', 5, 320, 41526, '+75/+15 Resist Poison/Cap (Effect level -; kit: Aura of Poison; bundle: Dark Brown Fir; source price/use: 35.698)', 1, 0, 0, 0, 0, 0, 0, 0, 60319, 1),
	(321, 'Expert''s Fellowship of Saryn', 5, 321, 41527, '+90/+18 Resist Poison/Cap (Effect level -; kit: Aura of Poison; bundle: Dark Brown Briarwood; source price/use: 60.898)', 1, 0, 0, 0, 0, 0, 0, 0, 60320, 1),
	(322, 'Specialist''s Fellowship of Saryn', 5, 322, 41528, '+105/+21 Resist Poison/Cap (Effect level -; kit: Aura of Poison; bundle: Dark Brown Oak; source price/use: 73.498)', 1, 0, 0, 0, 0, 0, 0, 0, 60321, 1),
	(323, 'Disciple''s Fellowship of Saryn', 5, 323, 41529, '+120/+24 Resist Poison/Cap (Effect level -; kit: Aura of Poison; bundle: Dark Brown Teak; source price/use: 76.098)', 1, 0, 0, 0, 0, 0, 0, 0, 60322, 1),
	(324, 'Master''s Fellowship of Saryn', 5, 324, 41530, '+135/+27 Resist Poison/Cap (Effect level -; kit: Aura of Poison; bundle: Dark Brown Sandalwood; source price/use: 98.698)', 1, 0, 0, 0, 0, 0, 0, 0, 60323, 1),
	(325, 'Grandmaster''s Fellowship of Saryn', 5, 325, 41531, '+150/+30 Resist Poison/Cap (Effect level -; kit: Aura of Poison; bundle: Dark Brown Ironwood; source price/use: 111.298)', 1, 0, 0, 0, 0, 0, 0, 0, 60324, 1),
	(326, 'Initiate''s Fellowship of Bertoxxulous', 5, 326, 41532, '+15/+3 Resist Disease/Cap (Effect level -; kit: Aura of Disease; bundle: Dark Brown Elm; source price/use: 12.073)', 1, 0, 0, 0, 0, 0, 0, 0, 60325, 1),
	(327, 'Apprentice''s Fellowship of Bertoxxulous', 5, 327, 41533, '+30/+6 Resist Disease/Cap (Effect level -; kit: Aura of Disease; bundle: Dark Brown Alder; source price/use: 13.648)', 1, 0, 0, 0, 0, 0, 0, 0, 60326, 1),
	(328, 'Neophyte''s Fellowship of Bertoxxulous', 5, 328, 41534, '+45/+9 Resist Disease/Cap (Effect level -; kit: Aura of Disease; bundle: Dark Brown Maple; source price/use: 16.798)', 1, 0, 0, 0, 0, 0, 0, 0, 60327, 1),
	(329, 'Journeyman''s Fellowship of Bertoxxulous', 5, 329, 41535, '+60/+12 Resist Disease/Cap (Effect level -; kit: Aura of Disease; bundle: Dark Brown Ash; source price/use: 23.098)', 1, 0, 0, 0, 0, 0, 0, 0, 60328, 1),
	(330, 'Adept''s Fellowship of Bertoxxulous', 5, 330, 41536, '+75/+15 Resist Disease/Cap (Effect level -; kit: Aura of Disease; bundle: Dark Brown Fir; source price/use: 35.698)', 1, 0, 0, 0, 0, 0, 0, 0, 60329, 1),
	(331, 'Expert''s Fellowship of Bertoxxulous', 5, 331, 41537, '+90/+18 Resist Disease/Cap (Effect level -; kit: Aura of Disease; bundle: Dark Brown Briarwood; source price/use: 60.898)', 1, 0, 0, 0, 0, 0, 0, 0, 60330, 1),
	(332, 'Specialist''s Fellowship of Bertoxxulous', 5, 332, 41538, '+105/+21 Resist Disease/Cap (Effect level -; kit: Aura of Disease; bundle: Dark Brown Oak; source price/use: 73.498)', 1, 0, 0, 0, 0, 0, 0, 0, 60331, 1),
	(333, 'Disciple''s Fellowship of Bertoxxulous', 5, 333, 41539, '+120/+24 Resist Disease/Cap (Effect level -; kit: Aura of Disease; bundle: Dark Brown Teak; source price/use: 76.098)', 1, 0, 0, 0, 0, 0, 0, 0, 60332, 1),
	(334, 'Master''s Fellowship of Bertoxxulous', 5, 334, 41540, '+135/+27 Resist Disease/Cap (Effect level -; kit: Aura of Disease; bundle: Dark Brown Sandalwood; source price/use: 98.698)', 1, 0, 0, 0, 0, 0, 0, 0, 60333, 1),
	(335, 'Grandmaster''s Fellowship of Bertoxxulous', 5, 335, 41541, '+150/+30 Resist Disease/Cap (Effect level -; kit: Aura of Disease; bundle: Dark Brown Ironwood; source price/use: 111.298)', 1, 0, 0, 0, 0, 0, 0, 0, 60334, 1),
	(336, 'Initiate''s Fellowship of Mistmoore', 5, 336, 41542, '+3 Resist Corruption (Effect level -; kit: Aura of Corruption; bundle: Dark Brown Elm; source price/use: 12.073)', 1, 0, 0, 0, 0, 0, 0, 0, 60335, 1),
	(337, 'Apprentice''s Fellowship of Mistmoore', 5, 337, 41543, '+6 Resist Corruption (Effect level -; kit: Aura of Corruption; bundle: Dark Brown Alder; source price/use: 13.648)', 1, 0, 0, 0, 0, 0, 0, 0, 60336, 1),
	(338, 'Neophyte''s Fellowship of Mistmoore', 5, 338, 41544, '+9 Resist Corruption (Effect level -; kit: Aura of Corruption; bundle: Dark Brown Maple; source price/use: 16.798)', 1, 0, 0, 0, 0, 0, 0, 0, 60337, 1),
	(339, 'Journeyman''s Fellowship of Mistmoore', 5, 339, 41545, '+12 Resist Corruption (Effect level -; kit: Aura of Corruption; bundle: Dark Brown Ash; source price/use: 23.098)', 1, 0, 0, 0, 0, 0, 0, 0, 60338, 1),
	(340, 'Adept''s Fellowship of Mistmoore', 5, 340, 41546, '+15 Resist Corruption (Effect level -; kit: Aura of Corruption; bundle: Dark Brown Fir; source price/use: 35.698)', 1, 0, 0, 0, 0, 0, 0, 0, 60339, 1),
	(341, 'Expert''s Fellowship of Mistmoore', 5, 341, 41547, '+18 Resist Corruption (Effect level -; kit: Aura of Corruption; bundle: Dark Brown Briarwood; source price/use: 60.898)', 1, 0, 0, 0, 0, 0, 0, 0, 60340, 1),
	(342, 'Specialist''s Fellowship of Mistmoore', 5, 342, 41548, '+21 Resist Corruption (Effect level -; kit: Aura of Corruption; bundle: Dark Brown Oak; source price/use: 73.498)', 1, 0, 0, 0, 0, 0, 0, 0, 60341, 1),
	(343, 'Disciple''s Fellowship of Mistmoore', 5, 343, 41549, '+24 Resist Corruption (Effect level -; kit: Aura of Corruption; bundle: Dark Brown Teak; source price/use: 76.098)', 1, 0, 0, 0, 0, 0, 0, 0, 60342, 1),
	(344, 'Master''s Fellowship of Mistmoore', 5, 344, 41550, '+27 Resist Corruption (Effect level -; kit: Aura of Corruption; bundle: Dark Brown Sandalwood; source price/use: 98.698)', 1, 0, 0, 0, 0, 0, 0, 0, 60343, 1),
	(345, 'Grandmaster''s Fellowship of Mistmoore', 5, 345, 41551, '+30 Resist Corruption (Effect level -; kit: Aura of Corruption; bundle: Dark Brown Ironwood; source price/use: 111.298)', 1, 0, 0, 0, 0, 0, 0, 0, 60344, 1),
	(346, 'Fellowship of the Barbarian', 6, 346, 41552, 'Barbarian Illusion (Effect level -; kit: Barbarian Essence; bundle: Light Brown Elm; source price/use: 18.111)', 1, 0, 0, 0, 0, 0, 0, 0, 70345, 1),
	(347, 'Fellowship of the Dark Elf', 6, 347, 41553, 'Dark Elf Illusion (Effect level -; kit: Teir''Dal Essence; bundle: Light Brown Elm; source price/use: 18.111)', 1, 0, 0, 0, 0, 0, 0, 0, 70346, 1),
	(348, 'Fellowship of the Dwarf', 6, 348, 41554, 'Dwarf Illusion (Effect level -; kit: Dwarven Essence; bundle: Light Brown Elm; source price/use: 18.111)', 1, 0, 0, 0, 0, 0, 0, 0, 70347, 1),
	(349, 'Fellowship of the Erudite', 6, 349, 41555, 'Erudite Illusion (Effect level -; kit: Erudite Essence; bundle: Light Brown Elm; source price/use: 18.111)', 1, 0, 0, 0, 0, 0, 0, 0, 70348, 1),
	(350, 'Fellowship of the Gnome', 6, 350, 41556, 'Gnome Illusion (Effect level -; kit: Gnome Essence; bundle: Light Brown Elm; source price/use: 18.111)', 1, 0, 0, 0, 0, 0, 0, 0, 70349, 1),
	(351, 'Fellowship of the Half-Elf', 6, 351, 41557, 'Half-Elf Illusion (Effect level -; kit: Half Elf Essence; bundle: Light Brown Elm; source price/use: 18.111)', 1, 0, 0, 0, 0, 0, 0, 0, 70350, 1),
	(352, 'Fellowship of the Halfling', 6, 352, 41558, 'Halfling Illusion (Effect level -; kit: Halfling Essence; bundle: Light Brown Elm; source price/use: 18.111)', 1, 0, 0, 0, 0, 0, 0, 0, 70351, 1),
	(353, 'Fellowship of the High Elf', 6, 353, 41559, 'High Elf Illusion (Effect level -; kit: High Elf Essence; bundle: Light Brown Elm; source price/use: 18.111)', 1, 0, 0, 0, 0, 0, 0, 0, 70352, 1),
	(354, 'Fellowship of the Human', 6, 354, 41560, 'Human Illusion (Effect level -; kit: Human Essence; bundle: Light Brown Elm; source price/use: 18.111)', 1, 0, 0, 0, 0, 0, 0, 0, 70353, 1),
	(355, 'Fellowship of the Iksar', 6, 355, 41561, 'Iksar Illusion (Effect level -; kit: Iksar Essence; bundle: Light Brown Elm; source price/use: 18.111)', 1, 0, 0, 0, 0, 0, 0, 0, 70354, 1),
	(356, 'Fellowship of the Ogre', 6, 356, 41562, 'Ogre Illusion (Effect level -; kit: Ogre Essence; bundle: Light Brown Elm; source price/use: 18.111)', 1, 0, 0, 0, 0, 0, 0, 0, 70355, 1),
	(357, 'Fellowship of the Troll', 6, 357, 41563, 'Troll Illusion (Effect level -; kit: Troll Essence; bundle: Light Brown Elm; source price/use: 18.111)', 1, 0, 0, 0, 0, 0, 0, 0, 70356, 1),
	(358, 'Fellowship of the Vah Shir', 6, 358, 41564, 'Vah Shir Illusion (Effect level -; kit: Vah Shir Essence; bundle: Light Brown Elm; source price/use: 18.111)', 1, 0, 0, 0, 0, 0, 0, 0, 70357, 1),
	(359, 'Fellowship of the Wood Elf', 6, 359, 41565, 'Wood Elf Illusion (Effect level -; kit: Wood Elf Essence; bundle: Light Brown Elm; source price/use: 18.111)', 1, 0, 0, 0, 0, 0, 0, 0, 70358, 1),
	(360, 'Fellowship of the Guktan', 6, 360, 41566, 'Guktan Illusion (Effect level -; kit: Guktan Essence; bundle: Light Brown Elm; source price/use: 18.111)', 1, 0, 0, 0, 0, 0, 0, 0, 70359, 1),
	(361, 'Fellowship of the Drakkin', 6, 361, 41567, 'Drakkin Illusion (Effect level -; kit: Drakkin Essence; bundle: Light Brown Elm; source price/use: 18.111)', 1, 0, 0, 0, 0, 0, 0, 0, 70360, 1),
	(362, 'Fellowship of the Earthern Elemental', 6, 362, 41568, 'Earth Elemental Illusion (Effect level -; kit: Earthen Essence; bundle: Light Brown Alder; source price/use: 23.361)', 1, 0, 0, 0, 0, 0, 0, 0, 70361, 1),
	(363, 'Fellowship of the Aery Elemental', 6, 363, 41569, 'Air Elemental Illusion (Effect level -; kit: Aery Essence; bundle: Light Brown Alder; source price/use: 23.361)', 1, 0, 0, 0, 0, 0, 0, 0, 70362, 1),
	(364, 'Fellowship of the Fiery Elemental', 6, 364, 41570, 'Fire Elemental Illusion (Effect level -; kit: Fiery Essence; bundle: Light Brown Alder; source price/use: 23.361)', 1, 0, 0, 0, 0, 0, 0, 0, 70363, 1),
	(365, 'Fellowship of the Aqueous Elemental', 6, 365, 41571, 'Water Elemental Illusion (Effect level -; kit: Aqueous Essence; bundle: Light Brown Alder; source price/use: 23.361)', 1, 0, 0, 0, 0, 0, 0, 0, 70364, 1),
	(366, 'Fellowship of the Spirtwolf', 6, 366, 41572, 'Spirit Wolf Illusion (Effect level -; kit: Spirits Essence; bundle: Light Brown Maple; source price/use: 23.361)', 1, 0, 0, 0, 0, 0, 0, 0, 70365, 1),
	(367, 'Fellowship of the Werewolf', 6, 367, 41573, 'Werewolf Illusion (Effect level -; kit: Werewolf Essence; bundle: Light Brown Maple; source price/use: 23.361)', 1, 0, 0, 0, 0, 0, 0, 0, 70366, 1),
	(368, 'Fellowship of the Evil Eye', 6, 368, 41574, 'Evil Eye Illusion (Effect level -; kit: Beholder Essence; bundle: Light Brown Ash; source price/use: 23.361)', 1, 0, 0, 0, 0, 0, 0, 0, 70367, 1),
	(369, 'Fellowship of the Imp', 6, 369, 41575, 'Imp Illusion (Effect level -; kit: Imp Essence; bundle: Light Brown Ash; source price/use: 23.361)', 1, 0, 0, 0, 0, 0, 0, 0, 70368, 1),
	(370, 'Fellowship of the Froglok', 6, 370, 41576, 'Frogluk Illusion (Effect level -; kit: Krup Essence; bundle: Light Brown Fir; source price/use: 23.361)', 1, 0, 0, 0, 0, 0, 0, 0, 70369, 1),
	(371, 'Fellowship of the Scarecrow', 6, 371, 41577, 'Scarecrow Illusion (Effect level -; kit: Scarecrow Essence; bundle: Light Brown Fir; source price/use: 23.361)', 1, 0, 0, 0, 0, 0, 0, 0, 70370, 1),
	(372, 'Fellowship of the Skeleton', 6, 372, 41578, 'Skeleton Illusion (Effect level -; kit: Skeleton Essence; bundle: Light Brown Alder; source price/use: 23.361)', 1, 0, 0, 0, 0, 0, 0, 0, 70371, 1),
	(373, 'Fellowship of the Drybone Skeleton', 6, 373, 41579, 'Drybone Skeleton Illusion (Effect level -; kit: Drybone Essence; bundle: Light Brown Briarwood; source price/use: 23.361)', 1, 0, 0, 0, 0, 0, 0, 0, 70372, 1),
	(374, 'Fellowship of the Frostbone Skeleton', 6, 374, 41580, 'Frostbone Skeleton Illusion (Effect level -; kit: Frostbone Essence; bundle: Light Brown Briarwood; source price/use: 23.361)', 1, 0, 0, 0, 0, 0, 0, 0, 70373, 1),
	(375, 'Fellowship of the Orc', 6, 375, 41581, 'Orc Illusion (Effect level -; kit: Orc Essence; bundle: Light Brown Oak; source price/use: 23.361)', 1, 0, 0, 0, 0, 0, 0, 0, 70374, 1),
	(376, 'Fellowship of the Goblin', 6, 376, 41582, 'Goblin Illusion (Effect level -; kit: Goblin Essence; bundle: Light Brown Teak; source price/use: 23.361)', 1, 0, 0, 0, 0, 0, 0, 0, 70375, 1),
	(377, 'Fellowship of the Sporali', 6, 377, 41583, 'Sporali Illusion (Effect level -; kit: Sporali Essence; bundle: Light Brown Ironwood; source price/use: 23.361)', 1, 0, 0, 0, 0, 0, 0, 0, 70376, 1),
	(378, 'Fellowship of the Fairy', 6, 378, 41584, 'Fairy Illusion (Effect level -; kit: Fae Essence; bundle: Light Brown Sandalwood; source price/use: 23.361)', 1, 0, 0, 0, 0, 0, 0, 0, 70377, 1),
	(379, 'Fellowship of the Scaled Wolf', 6, 379, 41585, 'Scaled Wolf Illusion (Effect level -; kit: Scaled Essence; bundle: Light Brown Maple; source price/use: 23.361)', 1, 0, 0, 0, 0, 0, 0, 0, 70378, 1),
)SQL"
			+ R"SQL(	(380, 'Initiate''s Fellowship of Health', 1, 380, 41586, '+150 HP (Effect level -; kit: Aura of Health; bundle: Light Brown Elm; source price/use: 54.861)', 1, 0, 0, 0, 0, 0, 0, 0, 20379, 1),
	(381, 'Apprentice''s Fellowship of Health', 1, 381, 41587, '+300 HP (Effect level -; kit: Aura of Health; bundle: Light Brown Alder; source price/use: 57.223)', 1, 0, 0, 0, 0, 0, 0, 0, 20380, 1),
	(382, 'Neophyte''s Fellowship of Health', 1, 382, 41588, '+450 HP (Effect level -; kit: Aura of Health; bundle: Light Brown Maple; source price/use: 61.948)', 1, 0, 0, 0, 0, 0, 0, 0, 20381, 1),
	(383, 'Journeyman''s Fellowship of Health', 1, 383, 41589, '+600 HP (Effect level -; kit: Aura of Health; bundle: Light Brown Ash; source price/use: 71.398)', 1, 0, 0, 0, 0, 0, 0, 0, 20382, 1),
	(384, 'Adept''s Fellowship of Health', 1, 384, 41590, '+750 HP (Effect level -; kit: Aura of Health; bundle: Light Brown Fir; source price/use: 90.298)', 1, 0, 0, 0, 0, 0, 0, 0, 20383, 1),
	(385, 'Expert''s Fellowship of Health', 1, 385, 41591, '+900 HP (Effect level -; kit: Aura of Health; bundle: Light Brown Briarwood; source price/use: 128.098)', 1, 0, 0, 0, 0, 0, 0, 0, 20384, 1),
	(386, 'Specialist''s Fellowship of Health', 1, 386, 41592, '+1050 HP (Effect level -; kit: Aura of Health; bundle: Light Brown Oak; source price/use: 146.998)', 1, 0, 0, 0, 0, 0, 0, 0, 20385, 1),
	(387, 'Disciple''s Fellowship of Health', 1, 387, 41593, '+1200 HP (Effect level -; kit: Aura of Health; bundle: Light Brown Teak; source price/use: 165.898)', 1, 0, 0, 0, 0, 0, 0, 0, 20386, 1),
	(388, 'Master''s Fellowship of Health', 1, 388, 41594, '+1350 HP (Effect level -; kit: Aura of Health; bundle: Light Brown Sandalwood; source price/use: 184.798)', 1, 0, 0, 0, 0, 0, 0, 0, 20387, 1),
	(389, 'Grandmaster''s Fellowship of Health', 1, 389, 41595, '+1500 HP (Effect level -; kit: Aura of Health; bundle: Light Brown Ironwood; source price/use: 203.698)', 1, 0, 0, 0, 0, 0, 0, 0, 20388, 1),
	(390, 'Initiate''s Fellowship of Replenishment', 1, 390, 41596, '+6 Regen (Effect level -; kit: Aura of Replenishment; bundle: Light Brown Elm; source price/use: 54.861)', 1, 0, 0, 0, 0, 0, 0, 0, 20389, 1),
	(391, 'Apprentice''s Fellowship of Replenishment', 1, 391, 41597, '+12 Regen (Effect level -; kit: Aura of Replenishment; bundle: Light Brown Alder; source price/use: 57.223)', 1, 0, 0, 0, 0, 0, 0, 0, 20390, 1),
	(392, 'Neophyte''s Fellowship of Replenishment', 1, 392, 41598, '+18 Regen (Effect level -; kit: Aura of Replenishment; bundle: Light Brown Maple; source price/use: 61.948)', 1, 0, 0, 0, 0, 0, 0, 0, 20391, 1),
	(393, 'Journeyman''s Fellowship of Replenishment', 1, 393, 41599, '+24 Regen (Effect level -; kit: Aura of Replenishment; bundle: Light Brown Ash; source price/use: 71.398)', 1, 0, 0, 0, 0, 0, 0, 0, 20392, 1),
	(394, 'Adept''s Fellowship of Replenishment', 1, 394, 41600, '+30 Regen (Effect level -; kit: Aura of Replenishment; bundle: Light Brown Fir; source price/use: 90.298)', 1, 0, 0, 0, 0, 0, 0, 0, 20393, 1),
	(395, 'Expert''s Fellowship of Replenishment', 1, 395, 41601, '+36 Regen (Effect level -; kit: Aura of Replenishment; bundle: Light Brown Briarwood; source price/use: 128.098)', 1, 0, 0, 0, 0, 0, 0, 0, 20394, 1),
	(396, 'Specialist''s Fellowship of Replenishment', 1, 396, 41602, '+42 Regen (Effect level -; kit: Aura of Replenishment; bundle: Light Brown Oak; source price/use: 146.998)', 1, 0, 0, 0, 0, 0, 0, 0, 20395, 1),
	(397, 'Disciple''s Fellowship of Replenishment', 1, 397, 41603, '+48 Regen (Effect level -; kit: Aura of Replenishment; bundle: Light Brown Teak; source price/use: 165.898)', 1, 0, 0, 0, 0, 0, 0, 0, 20396, 1),
	(398, 'Master''s Fellowship of Replenishment', 1, 398, 41604, '+54 Regen (Effect level -; kit: Aura of Replenishment; bundle: Light Brown Sandalwood; source price/use: 184.798)', 1, 0, 0, 0, 0, 0, 0, 0, 20397, 1),
	(399, 'Grandmaster''s Fellowship of Replenishment', 1, 399, 41605, '+60 Regen (Effect level -; kit: Aura of Replenishment; bundle: Light Brown Ironwood; source price/use: 203.698)', 1, 0, 0, 0, 0, 0, 0, 0, 20398, 1),
	(400, 'Initiate''s Fellowship of Mana', 1, 400, 41606, '+150 Mana (Effect level -; kit: Aura of Mana; bundle: Light Brown Elm; source price/use: 54.861)', 1, 0, 0, 0, 0, 0, 0, 0, 20399, 1),
	(401, 'Apprentice''s Fellowship of Mana', 1, 401, 41607, '+300 Mana (Effect level -; kit: Aura of Mana; bundle: Light Brown Alder; source price/use: 57.223)', 1, 0, 0, 0, 0, 0, 0, 0, 20400, 1),
	(402, 'Neophyte''s Fellowship of Mana', 1, 402, 41608, '+450 Mana (Effect level -; kit: Aura of Mana; bundle: Light Brown Maple; source price/use: 61.948)', 1, 0, 0, 0, 0, 0, 0, 0, 20401, 1),
	(403, 'Journeyman''s Fellowship of Mana', 1, 403, 41609, '+600 Mana (Effect level -; kit: Aura of Mana; bundle: Light Brown Ash; source price/use: 71.398)', 1, 0, 0, 0, 0, 0, 0, 0, 20402, 1),
	(404, 'Adept''s Fellowship of Mana', 1, 404, 41610, '+750 Mana (Effect level -; kit: Aura of Mana; bundle: Light Brown Fir; source price/use: 90.298)', 1, 0, 0, 0, 0, 0, 0, 0, 20403, 1),
	(405, 'Expert''s Fellowship of Mana', 1, 405, 41611, '+900 Mana (Effect level -; kit: Aura of Mana; bundle: Light Brown Briarwood; source price/use: 128.098)', 1, 0, 0, 0, 0, 0, 0, 0, 20404, 1),
	(406, 'Specialist''s Fellowship of Mana', 1, 406, 41612, '+1050 Mana (Effect level -; kit: Aura of Mana; bundle: Light Brown Oak; source price/use: 146.998)', 1, 0, 0, 0, 0, 0, 0, 0, 20405, 1),
	(407, 'Disciple''s Fellowship of Mana', 1, 407, 41613, '+1200 Mana (Effect level -; kit: Aura of Mana; bundle: Light Brown Teak; source price/use: 165.898)', 1, 0, 0, 0, 0, 0, 0, 0, 20406, 1),
	(408, 'Master''s Fellowship of Mana', 1, 408, 41614, '+1350 Mana (Effect level -; kit: Aura of Mana; bundle: Light Brown Sandalwood; source price/use: 184.798)', 1, 0, 0, 0, 0, 0, 0, 0, 20407, 1),
	(409, 'Grandmaster''s Fellowship of Mana', 1, 409, 41615, '+1500 Mana (Effect level -; kit: Aura of Mana; bundle: Light Brown Ironwood; source price/use: 203.698)', 1, 0, 0, 0, 0, 0, 0, 0, 20408, 1),
	(410, 'Initiate''s Fellowship of Clarity', 1, 410, 41616, '+2 Mana Regen (Effect level -; kit: Aura of Clarity; bundle: Light Brown Elm; source price/use: 54.861)', 1, 0, 0, 0, 0, 0, 0, 0, 20409, 1),
	(411, 'Apprentice''s Fellowship of Clarity', 1, 411, 41617, '+4 Mana Regen (Effect level -; kit: Aura of Clarity; bundle: Light Brown Alder; source price/use: 57.223)', 1, 0, 0, 0, 0, 0, 0, 0, 20410, 1),
	(412, 'Neophyte''s Fellowship of Clarity', 1, 412, 41618, '+6 Mana Regen (Effect level -; kit: Aura of Clarity; bundle: Light Brown Maple; source price/use: 61.948)', 1, 0, 0, 0, 0, 0, 0, 0, 20411, 1),
	(413, 'Journeyman''s Fellowship of Clarity', 1, 413, 41619, '+8 Mana Regen (Effect level -; kit: Aura of Clarity; bundle: Light Brown Ash; source price/use: 71.398)', 1, 0, 0, 0, 0, 0, 0, 0, 20412, 1),
	(414, 'Adept''s Fellowship of Clarity', 1, 414, 41620, '+10 Mana Regen (Effect level -; kit: Aura of Clarity; bundle: Light Brown Fir; source price/use: 90.298)', 1, 0, 0, 0, 0, 0, 0, 0, 20413, 1),
	(415, 'Expert''s Fellowship of Clarity', 1, 415, 41621, '+12 Mana Regen (Effect level -; kit: Aura of Clarity; bundle: Light Brown Briarwood; source price/use: 128.098)', 1, 0, 0, 0, 0, 0, 0, 0, 20414, 1),
	(416, 'Specialist''s Fellowship of Clarity', 1, 416, 41622, '+14 Mana Regen (Effect level -; kit: Aura of Clarity; bundle: Light Brown Oak; source price/use: 146.998)', 1, 0, 0, 0, 0, 0, 0, 0, 20415, 1),
	(417, 'Disciple''s Fellowship of Clarity', 1, 417, 41623, '+16 Mana Regen (Effect level -; kit: Aura of Clarity; bundle: Light Brown Teak; source price/use: 165.898)', 1, 0, 0, 0, 0, 0, 0, 0, 20416, 1),
	(418, 'Master''s Fellowship of Clarity', 1, 418, 41624, '+18 Mana Regen (Effect level -; kit: Aura of Clarity; bundle: Light Brown Sandalwood; source price/use: 184.798)', 1, 0, 0, 0, 0, 0, 0, 0, 20417, 1),
	(419, 'Grandmaster''s Fellowship of Clarity', 1, 419, 41625, '+20 Mana Regen (Effect level -; kit: Aura of Clarity; bundle: Light Brown Ironwood; source price/use: 203.698)', 1, 0, 0, 0, 0, 0, 0, 0, 20418, 1),
	(420, 'Initiate''s Fellowship of Endurance', 1, 420, 41626, '+150 End (Effect level -; kit: Aura of Endurance; bundle: Light Brown Elm; source price/use: 54.861)', 1, 0, 0, 0, 0, 0, 0, 0, 20419, 1),
	(421, 'Apprentice''s Fellowship of Endurance', 1, 421, 41627, '+300 End (Effect level -; kit: Aura of Endurance; bundle: Light Brown Alder; source price/use: 57.223)', 1, 0, 0, 0, 0, 0, 0, 0, 20420, 1),
	(422, 'Neophyte''s Fellowship of Endurance', 1, 422, 41628, '+450 End (Effect level -; kit: Aura of Endurance; bundle: Light Brown Maple; source price/use: 61.948)', 1, 0, 0, 0, 0, 0, 0, 0, 20421, 1),
	(423, 'Journeyman''s Fellowship of Endurance', 1, 423, 41629, '+600 End (Effect level -; kit: Aura of Endurance; bundle: Light Brown Ash; source price/use: 71.398)', 1, 0, 0, 0, 0, 0, 0, 0, 20422, 1),
	(424, 'Adept''s Fellowship of Endurance', 1, 424, 41630, '+750 End (Effect level -; kit: Aura of Endurance; bundle: Light Brown Fir; source price/use: 90.298)', 1, 0, 0, 0, 0, 0, 0, 0, 20423, 1),
	(425, 'Expert''s Fellowship of Endurance', 1, 425, 41631, '+900 End (Effect level -; kit: Aura of Endurance; bundle: Light Brown Briarwood; source price/use: 128.098)', 1, 0, 0, 0, 0, 0, 0, 0, 20424, 1),
	(426, 'Specialist''s Fellowship of Endurance', 1, 426, 41632, '+1050 End (Effect level -; kit: Aura of Endurance; bundle: Light Brown Oak; source price/use: 146.998)', 1, 0, 0, 0, 0, 0, 0, 0, 20425, 1),
	(427, 'Disciple''s Fellowship of Endurance', 1, 427, 41633, '+1200 End (Effect level -; kit: Aura of Endurance; bundle: Light Brown Teak; source price/use: 165.898)', 1, 0, 0, 0, 0, 0, 0, 0, 20426, 1),
	(428, 'Master''s Fellowship of Endurance', 1, 428, 41634, '+1350 End (Effect level -; kit: Aura of Endurance; bundle: Light Brown Sandalwood; source price/use: 184.798)', 1, 0, 0, 0, 0, 0, 0, 0, 20427, 1),
	(429, 'Grandmaster''s Fellowship of Endurance', 1, 429, 41635, '+1500 End (Effect level -; kit: Aura of Endurance; bundle: Light Brown Ironwood; source price/use: )', 1, 0, 0, 0, 0, 0, 0, 0, 20428, 1),
	(430, 'Initiate''s Fellowship of Vigor', 1, 430, 41636, '+2 End Regen (Effect level -; kit: Aura of Vigor; bundle: Light Brown Elm; source price/use: 54.861)', 1, 0, 0, 0, 0, 0, 0, 0, 20429, 1),
	(431, 'Apprentice''s Fellowship of Vigor', 1, 431, 41637, '+4 End Regen (Effect level -; kit: Aura of Vigor; bundle: Light Brown Alder; source price/use: 57.223)', 1, 0, 0, 0, 0, 0, 0, 0, 20430, 1),
	(432, 'Neophyte''s Fellowship of Vigor', 1, 432, 41638, '+6 End Regen (Effect level -; kit: Aura of Vigor; bundle: Light Brown Maple; source price/use: 61.948)', 1, 0, 0, 0, 0, 0, 0, 0, 20431, 1),
	(433, 'Journeyman''s Fellowship of Vigor', 1, 433, 41639, '+8 End Regen (Effect level -; kit: Aura of Vigor; bundle: Light Brown Ash; source price/use: 71.398)', 1, 0, 0, 0, 0, 0, 0, 0, 20432, 1),
	(434, 'Adept''s Fellowship of Vigor', 1, 434, 41640, '+10 End Regen (Effect level -; kit: Aura of Vigor; bundle: Light Brown Fir; source price/use: 90.298)', 1, 0, 0, 0, 0, 0, 0, 0, 20433, 1),
	(435, 'Expert''s Fellowship of Vigor', 1, 435, 41641, '+12 End Regen (Effect level -; kit: Aura of Vigor; bundle: Light Brown Briarwood; source price/use: 128.098)', 1, 0, 0, 0, 0, 0, 0, 0, 20434, 1),
	(436, 'Specialist''s Fellowship of Vigor', 1, 436, 41642, '+14 End Regen (Effect level -; kit: Aura of Vigor; bundle: Light Brown Oak; source price/use: 146.998)', 1, 0, 0, 0, 0, 0, 0, 0, 20435, 1),
	(437, 'Disciple''s Fellowship of Vigor', 1, 437, 41643, '+16 End Regen (Effect level -; kit: Aura of Vigor; bundle: Light Brown Teak; source price/use: 165.898)', 1, 0, 0, 0, 0, 0, 0, 0, 20436, 1),
	(438, 'Master''s Fellowship of Vigor', 1, 438, 41644, '+18 End Regen (Effect level -; kit: Aura of Vigor; bundle: Light Brown Sandalwood; source price/use: 184.798)', 1, 0, 0, 0, 0, 0, 0, 0, 20437, 1),
	(439, 'Grandmaster''s Fellowship of Vigor', 1, 439, 41645, '+20 End Regen (Effect level -; kit: Aura of Vigor; bundle: Light Brown Ironwood; source price/use: 203.698)', 1, 0, 0, 0, 0, 0, 0, 0, 20438, 1),
	(440, 'Initiate''s Fellowship of Celerity', 1, 440, 41646, '+3% Haste (Effect level -; kit: Aura of Celerity; bundle: Light Brown Elm; source price/use: 54.861)', 1, 0, 0, 0, 0, 0, 0, 0, 20439, 1),
	(441, 'Apprentice''s Fellowship of Celerity', 1, 441, 41647, '+6% Haste (Effect level -; kit: Aura of Celerity; bundle: Light Brown Alder; source price/use: 57.223)', 1, 0, 0, 0, 0, 0, 0, 0, 20440, 1),
	(442, 'Neophyte''s Fellowship of Celerity', 1, 442, 41648, '+9% Haste (Effect level -; kit: Aura of Celerity; bundle: Light Brown Maple; source price/use: 61.948)', 1, 0, 0, 0, 0, 0, 0, 0, 20441, 1),
	(443, 'Journeyman''s Fellowship of Celerity', 1, 443, 41649, '+12% Haste (Effect level -; kit: Aura of Celerity; bundle: Light Brown Ash; source price/use: 71.398)', 1, 0, 0, 0, 0, 0, 0, 0, 20442, 1),
	(444, 'Adept''s Fellowship of Celerity', 1, 444, 41650, '+15% Haste (Effect level -; kit: Aura of Celerity; bundle: Light Brown Fir; source price/use: 90.298)', 1, 0, 0, 0, 0, 0, 0, 0, 20443, 1),
	(445, 'Expert''s Fellowship of Celerity', 1, 445, 41651, '+18% Haste (Effect level -; kit: Aura of Celerity; bundle: Light Brown Briarwood; source price/use: 128.098)', 1, 0, 0, 0, 0, 0, 0, 0, 20444, 1),
	(446, 'Specialist''s Fellowship of Celerity', 1, 446, 41652, '+21% Haste (Effect level -; kit: Aura of Celerity; bundle: Light Brown Oak; source price/use: 146.998)', 1, 0, 0, 0, 0, 0, 0, 0, 20445, 1),
	(447, 'Disciple''s Fellowship of Celerity', 1, 447, 41653, '+24% Haste (Effect level -; kit: Aura of Celerity; bundle: Light Brown Teak; source price/use: 165.898)', 1, 0, 0, 0, 0, 0, 0, 0, 20446, 1),
	(448, 'Master''s Fellowship of Celerity', 1, 448, 41654, '+27% Haste (Effect level -; kit: Aura of Celerity; bundle: Light Brown Sandalwood; source price/use: 184.798)', 1, 0, 0, 0, 0, 0, 0, 0, 20447, 1),
)SQL"
			+ R"SQL(	(449, 'Grandmaster''s Fellowship of Celerity', 1, 449, 41655, '+30% Haste (Effect level -; kit: Aura of Celerity; bundle: Light Brown Ironwood; source price/use: 203.698)', 1, 0, 0, 0, 0, 0, 0, 0, 20448, 1),
	(450, 'Initiate''s Fellowship of Vengeance', 1, 450, 41656, '+15 Attack (Effect level -; kit: Aura of Vengeance; bundle: Light Brown Elm; source price/use: 54.861)', 1, 0, 0, 0, 0, 0, 0, 0, 20449, 1),
	(451, 'Apprentice''s Fellowship of Vengeance', 1, 451, 41657, '+30 Attack (Effect level -; kit: Aura of Vengeance; bundle: Light Brown Alder; source price/use: 57.223)', 1, 0, 0, 0, 0, 0, 0, 0, 20450, 1),
	(452, 'Neophyte''s Fellowship of Vengeance', 1, 452, 41658, '+45 Attack (Effect level -; kit: Aura of Vengeance; bundle: Light Brown Maple; source price/use: 61.948)', 1, 0, 0, 0, 0, 0, 0, 0, 20451, 1),
	(453, 'Journeyman''s Fellowship of Vengeance', 1, 453, 41659, '+60 Attack (Effect level -; kit: Aura of Vengeance; bundle: Light Brown Ash; source price/use: 71.398)', 1, 0, 0, 0, 0, 0, 0, 0, 20452, 1),
	(454, 'Adept''s Fellowship of Vengeance', 1, 454, 41660, '+75 Attack (Effect level -; kit: Aura of Vengeance; bundle: Light Brown Fir; source price/use: 90.298)', 1, 0, 0, 0, 0, 0, 0, 0, 20453, 1),
	(455, 'Expert''s Fellowship of Vengeance', 1, 455, 41661, '+90 Attack (Effect level -; kit: Aura of Vengeance; bundle: Light Brown Briarwood; source price/use: 128.098)', 1, 0, 0, 0, 0, 0, 0, 0, 20454, 1),
	(456, 'Specialist''s Fellowship of Vengeance', 1, 456, 41662, '+105 Attack (Effect level -; kit: Aura of Vengeance; bundle: Light Brown Oak; source price/use: 146.998)', 1, 0, 0, 0, 0, 0, 0, 0, 20455, 1),
	(457, 'Disciple''s Fellowship of Vengeance', 1, 457, 41663, '+120 Attack (Effect level -; kit: Aura of Vengeance; bundle: Light Brown Teak; source price/use: 165.898)', 1, 0, 0, 0, 0, 0, 0, 0, 20456, 1),
	(458, 'Master''s Fellowship of Vengeance', 1, 458, 41664, '+135 Attack (Effect level -; kit: Aura of Vengeance; bundle: Light Brown Sandalwood; source price/use: 184.798)', 1, 0, 0, 0, 0, 0, 0, 0, 20457, 1),
	(459, 'Grandmaster''s Fellowship of Vengeance', 1, 459, 41665, '+150 Attack (Effect level -; kit: Aura of Vengeance; bundle: Light Brown Ironwood; source price/use: 203.698)', 1, 0, 0, 0, 0, 0, 0, 0, 20458, 1),
	(460, 'Initiate''s Fellowship of Skinspikes', 1, 460, 41666, '+10 Damage Shield (Effect level -; kit: Aura of Skinspikes; bundle: Light Brown Elm; source price/use: 54.861)', 1, 0, 0, 0, 0, 0, 0, 0, 20459, 1),
	(461, 'Apprentice''s Fellowship of Skinspikes', 1, 461, 41667, '+15 Damage Shield (Effect level -; kit: Aura of Skinspikes; bundle: Light Brown Alder; source price/use: 57.223)', 1, 0, 0, 0, 0, 0, 0, 0, 20460, 1),
	(462, 'Neophyte''s Fellowship of Skinspikes', 1, 462, 41668, '+20 Damage Shield (Effect level -; kit: Aura of Skinspikes; bundle: Light Brown Maple; source price/use: 61.948)', 1, 0, 0, 0, 0, 0, 0, 0, 20461, 1),
	(463, 'Journeyman''s Fellowship of Skinspikes', 1, 463, 41669, '+25 Damage Shield (Effect level -; kit: Aura of Skinspikes; bundle: Light Brown Ash; source price/use: 71.398)', 1, 0, 0, 0, 0, 0, 0, 0, 20462, 1),
	(464, 'Adept''s Fellowship of Skinspikes', 1, 464, 41670, '+30 Damage Shield (Effect level -; kit: Aura of Skinspikes; bundle: Light Brown Fir; source price/use: 90.298)', 1, 0, 0, 0, 0, 0, 0, 0, 20463, 1),
	(465, 'Expert''s Fellowship of Skinspikes', 1, 465, 41671, '+35 Damage Shield (Effect level -; kit: Aura of Skinspikes; bundle: Light Brown Briarwood; source price/use: 128.098)', 1, 0, 0, 0, 0, 0, 0, 0, 20464, 1),
	(466, 'Specialist''s Fellowship of Skinspikes', 1, 466, 41672, '+40 Damage Shield (Effect level -; kit: Aura of Skinspikes; bundle: Light Brown Oak; source price/use: 146.998)', 1, 0, 0, 0, 0, 0, 0, 0, 20465, 1),
	(467, 'Disciple''s Fellowship of Skinspikes', 1, 467, 41673, '+45 Damage Shield (Effect level -; kit: Aura of Skinspikes; bundle: Light Brown Teak; source price/use: 165.898)', 1, 0, 0, 0, 0, 0, 0, 0, 20466, 1),
	(468, 'Master''s Fellowship of Skinspikes', 1, 468, 41674, '+50 Damage Shield (Effect level -; kit: Aura of Skinspikes; bundle: Light Brown Sandalwood; source price/use: 184.798)', 1, 0, 0, 0, 0, 0, 0, 0, 20467, 1),
	(469, 'Grandmaster''s Fellowship of Skinspikes', 1, 469, 41675, '+55 Damage Shield (Effect level -; kit: Aura of Skinspikes; bundle: Light Brown Ironwood; source price/use: 203.698)', 1, 0, 0, 0, 0, 0, 0, 0, 20468, 1),
	(470, 'Fellowship of Faerune', 1, 470, 41676, 'Faerune (Effect level -; kit: Aura of Faerune; bundle: Light Brown Elm; source price/use: 203.698)', 1, 0, 0, 0, 0, 0, 0, 0, 20469, 1),
	(471, 'Fellowship of the Dead Man', 1, 471, 41677, 'Dead Man Floating (Effect level -; kit: Aura of the Dead; bundle: Light Brown Elm; source price/use: 203.698)', 1, 0, 0, 0, 0, 0, 0, 0, 20470, 1)
ON DUPLICATE KEY UPDATE
	`name` = VALUES(`name`),
	`category` = VALUES(`category`),
	`create_item_id` = VALUES(`create_item_id`),
	`description_dbstr_id` = VALUES(`description_dbstr_id`),
	`description` = VALUES(`description`),
	`is_empowered` = VALUES(`is_empowered`),
	`duration_seconds` = VALUES(`duration_seconds`),
	`display_order` = VALUES(`display_order`),
	`enabled` = VALUES(`enabled`);

INSERT INTO `fellowship_camp_type_requirements`
	(`camp_type_id`, `item_id`, `item_count`, `consume`)
VALUES
	(2, 32591, 1, 1),
	(2, 33090, 1, 1),
	(3, 32591, 1, 1),
	(3, 33091, 1, 1),
	(4, 32591, 1, 1),
	(4, 33092, 1, 1),
	(5, 32591, 1, 1),
	(5, 33093, 1, 1),
	(6, 32591, 1, 1),
	(6, 33096, 1, 1),
	(7, 32591, 1, 1),
	(7, 33097, 1, 1),
	(8, 32591, 1, 1),
	(8, 33098, 1, 1),
	(9, 32591, 1, 1),
	(9, 33099, 1, 1),
	(10, 32591, 1, 1),
	(10, 33133, 1, 1),
	(11, 32591, 1, 1),
	(11, 33134, 1, 1),
	(12, 32591, 1, 1),
	(12, 33135, 1, 1),
	(13, 32591, 1, 1),
	(13, 33136, 1, 1),
	(14, 32591, 1, 1),
	(14, 33139, 1, 1),
	(15, 32591, 1, 1),
	(15, 33140, 1, 1),
	(16, 32591, 1, 1),
	(16, 33141, 1, 1),
	(17, 32591, 1, 1),
	(17, 33142, 1, 1),
	(18, 32591, 1, 1),
	(18, 33145, 1, 1),
	(19, 32591, 1, 1),
	(19, 33146, 1, 1),
	(20, 32591, 1, 1),
	(20, 33147, 1, 1),
	(21, 32591, 1, 1),
	(21, 33148, 1, 1),
	(22, 32591, 1, 1),
	(22, 33151, 1, 1),
	(23, 32591, 1, 1),
	(23, 33152, 1, 1),
	(24, 32591, 1, 1),
	(24, 33153, 1, 1),
	(25, 32591, 1, 1),
	(25, 33154, 1, 1),
	(26, 32592, 1, 1),
	(26, 33090, 1, 1),
	(27, 32592, 1, 1),
	(27, 33091, 1, 1),
	(28, 32592, 1, 1),
	(28, 33092, 1, 1),
	(29, 32592, 1, 1),
	(29, 33093, 1, 1),
	(30, 32592, 1, 1),
	(30, 33096, 1, 1),
	(31, 32592, 1, 1),
	(31, 33097, 1, 1),
	(32, 32592, 1, 1),
	(32, 33098, 1, 1),
	(33, 32592, 1, 1),
	(33, 33099, 1, 1),
	(34, 32592, 1, 1),
	(34, 33133, 1, 1),
	(35, 32592, 1, 1),
	(35, 33134, 1, 1),
	(36, 32592, 1, 1),
	(36, 33135, 1, 1),
	(37, 32592, 1, 1),
	(37, 33136, 1, 1),
	(38, 32592, 1, 1),
	(38, 33139, 1, 1),
	(39, 32592, 1, 1),
	(39, 33140, 1, 1),
	(40, 32592, 1, 1),
	(40, 33141, 1, 1),
	(41, 32592, 1, 1),
	(41, 33142, 1, 1),
	(42, 32592, 1, 1),
	(42, 33145, 1, 1),
	(43, 32592, 1, 1),
	(43, 33146, 1, 1),
	(44, 32592, 1, 1),
	(44, 33147, 1, 1),
	(45, 32592, 1, 1),
	(45, 33148, 1, 1),
	(46, 32592, 1, 1),
	(46, 33151, 1, 1),
	(47, 32592, 1, 1),
	(47, 33152, 1, 1),
	(48, 32592, 1, 1),
	(48, 33153, 1, 1),
	(49, 32592, 1, 1),
	(49, 33154, 1, 1),
	(50, 32593, 1, 1),
	(50, 33090, 1, 1),
	(51, 32593, 1, 1),
	(51, 33091, 1, 1),
	(52, 32593, 1, 1),
	(52, 33092, 1, 1),
	(53, 32593, 1, 1),
	(53, 33093, 1, 1),
	(54, 32593, 1, 1),
	(54, 33096, 1, 1),
	(55, 32593, 1, 1),
	(55, 33097, 1, 1),
	(56, 32593, 1, 1),
	(56, 33098, 1, 1),
	(57, 32593, 1, 1),
	(57, 33099, 1, 1),
	(58, 32593, 1, 1),
	(58, 33133, 1, 1),
	(59, 32593, 1, 1),
	(59, 33134, 1, 1),
	(60, 32593, 1, 1),
	(60, 33135, 1, 1),
	(61, 32593, 1, 1),
	(61, 33136, 1, 1),
	(62, 32593, 1, 1),
	(62, 33139, 1, 1),
	(63, 32593, 1, 1),
	(63, 33140, 1, 1),
	(64, 32593, 1, 1),
	(64, 33141, 1, 1),
	(65, 32593, 1, 1),
	(65, 33142, 1, 1),
	(66, 32593, 1, 1),
	(66, 33145, 1, 1),
	(67, 32593, 1, 1),
	(67, 33146, 1, 1),
	(68, 32593, 1, 1),
	(68, 33147, 1, 1),
	(69, 32593, 1, 1),
	(69, 33148, 1, 1),
	(70, 32593, 1, 1),
	(70, 33151, 1, 1),
	(71, 32593, 1, 1),
	(71, 33152, 1, 1),
	(72, 32593, 1, 1),
	(72, 33153, 1, 1),
	(73, 32593, 1, 1),
	(73, 33154, 1, 1),
	(74, 32594, 1, 1),
	(74, 33090, 1, 1),
	(75, 32594, 1, 1),
	(75, 33091, 1, 1),
	(76, 32594, 1, 1),
	(76, 33092, 1, 1),
	(77, 32594, 1, 1),
	(77, 33093, 1, 1),
	(78, 32594, 1, 1),
	(78, 33096, 1, 1),
	(79, 32594, 1, 1),
	(79, 33097, 1, 1),
	(80, 32594, 1, 1),
	(80, 33098, 1, 1),
	(81, 32594, 1, 1),
	(81, 33099, 1, 1),
	(82, 32594, 1, 1),
	(82, 33133, 1, 1),
	(83, 32594, 1, 1),
	(83, 33134, 1, 1),
	(84, 32594, 1, 1),
	(84, 33135, 1, 1),
	(85, 32594, 1, 1),
	(85, 33136, 1, 1),
	(86, 32594, 1, 1),
	(86, 33139, 1, 1),
	(87, 32594, 1, 1),
	(87, 33140, 1, 1),
	(88, 32594, 1, 1),
	(88, 33141, 1, 1),
	(89, 32594, 1, 1),
	(89, 33142, 1, 1),
	(90, 32594, 1, 1),
	(90, 33145, 1, 1),
	(91, 32594, 1, 1),
	(91, 33146, 1, 1),
	(92, 32594, 1, 1),
	(92, 33147, 1, 1),
	(93, 32594, 1, 1),
	(93, 33148, 1, 1),
	(94, 32594, 1, 1),
	(94, 33151, 1, 1),
	(95, 32594, 1, 1),
	(95, 33152, 1, 1),
	(96, 32594, 1, 1),
	(96, 33153, 1, 1),
	(97, 32594, 1, 1),
	(97, 33154, 1, 1),
	(98, 32595, 1, 1),
	(98, 33090, 1, 1),
	(99, 32595, 1, 1),
	(99, 33091, 1, 1),
	(100, 32595, 1, 1),
	(100, 33092, 1, 1),
	(101, 32595, 1, 1),
	(101, 33093, 1, 1),
	(102, 32595, 1, 1),
	(102, 33096, 1, 1),
	(103, 32595, 1, 1),
	(103, 33097, 1, 1),
	(104, 32595, 1, 1),
	(104, 33098, 1, 1),
	(105, 32595, 1, 1),
	(105, 33099, 1, 1),
	(106, 32595, 1, 1),
	(106, 33133, 1, 1),
	(107, 32595, 1, 1),
	(107, 33134, 1, 1),
	(108, 32595, 1, 1),
	(108, 33135, 1, 1),
	(109, 32595, 1, 1),
	(109, 33136, 1, 1),
	(110, 32595, 1, 1),
	(110, 33139, 1, 1),
	(111, 32595, 1, 1),
	(111, 33140, 1, 1),
	(112, 32595, 1, 1),
	(112, 33141, 1, 1),
	(113, 32595, 1, 1),
	(113, 33142, 1, 1),
	(114, 32595, 1, 1),
	(114, 33145, 1, 1),
	(115, 32595, 1, 1),
	(115, 33146, 1, 1),
	(116, 32595, 1, 1),
	(116, 33147, 1, 1),
	(117, 32595, 1, 1),
	(117, 33148, 1, 1),
	(118, 32595, 1, 1),
	(118, 33151, 1, 1),
	(119, 32595, 1, 1),
	(119, 33152, 1, 1),
	(120, 32595, 1, 1),
	(120, 33153, 1, 1),
	(121, 32595, 1, 1),
	(121, 33154, 1, 1),
	(122, 32596, 1, 1),
	(122, 33090, 1, 1),
	(123, 32596, 1, 1),
	(123, 33091, 1, 1),
	(124, 32596, 1, 1),
	(124, 33092, 1, 1),
	(125, 32596, 1, 1),
	(125, 33093, 1, 1),
	(126, 32596, 1, 1),
	(126, 33096, 1, 1),
	(127, 32596, 1, 1),
	(127, 33097, 1, 1),
	(128, 32596, 1, 1),
	(128, 33098, 1, 1),
	(129, 32596, 1, 1),
	(129, 33099, 1, 1),
	(130, 32596, 1, 1),
	(130, 33133, 1, 1),
	(131, 32596, 1, 1),
	(131, 33134, 1, 1),
	(132, 32596, 1, 1),
	(132, 33135, 1, 1),
	(133, 32596, 1, 1),
	(133, 33136, 1, 1),
	(134, 32596, 1, 1),
	(134, 33139, 1, 1),
	(135, 32596, 1, 1),
	(135, 33140, 1, 1),
	(136, 32596, 1, 1),
	(136, 33141, 1, 1),
	(137, 32596, 1, 1),
	(137, 33142, 1, 1),
	(138, 32596, 1, 1),
	(138, 33145, 1, 1),
	(139, 32596, 1, 1),
	(139, 33146, 1, 1),
	(140, 32596, 1, 1),
	(140, 33147, 1, 1),
	(141, 32596, 1, 1),
	(141, 33148, 1, 1),
	(142, 32596, 1, 1),
	(142, 33151, 1, 1),
	(143, 32596, 1, 1),
	(143, 33152, 1, 1),
	(144, 32596, 1, 1),
	(144, 33153, 1, 1),
	(145, 32596, 1, 1),
	(145, 33154, 1, 1),
	(146, 32597, 1, 1),
	(146, 33090, 1, 1),
	(147, 32597, 1, 1),
	(147, 33091, 1, 1),
	(148, 32597, 1, 1),
	(148, 33092, 1, 1),
	(149, 32597, 1, 1),
	(149, 33093, 1, 1),
	(150, 32597, 1, 1),
	(150, 33133, 1, 1),
	(151, 32597, 1, 1),
	(151, 33134, 1, 1),
	(152, 32597, 1, 1),
	(152, 33135, 1, 1),
	(153, 32597, 1, 1),
	(153, 33136, 1, 1),
	(154, 32597, 1, 1),
	(154, 33139, 1, 1),
	(155, 32597, 1, 1),
	(155, 33140, 1, 1),
	(156, 32597, 1, 1),
	(156, 33141, 1, 1),
	(157, 32597, 1, 1),
	(157, 33142, 1, 1),
	(158, 32597, 1, 1),
	(158, 33145, 1, 1),
	(159, 32597, 1, 1),
	(159, 33146, 1, 1),
	(160, 32597, 1, 1),
	(160, 33147, 1, 1),
	(161, 32597, 1, 1),
	(161, 33148, 1, 1),
	(162, 32597, 1, 1),
	(162, 33151, 1, 1),
	(163, 32597, 1, 1),
	(163, 33152, 1, 1),
	(164, 32597, 1, 1),
	(164, 33153, 1, 1),
	(165, 32597, 1, 1),
	(165, 33154, 1, 1),
	(166, 32598, 1, 1),
	(166, 33090, 1, 1),
	(167, 32598, 1, 1),
	(167, 33091, 1, 1),
	(168, 32598, 1, 1),
	(168, 33092, 1, 1),
	(169, 32598, 1, 1),
	(169, 33093, 1, 1),
	(170, 32598, 1, 1),
	(170, 33133, 1, 1),
	(171, 32598, 1, 1),
	(171, 33134, 1, 1),
	(172, 32598, 1, 1),
	(172, 33135, 1, 1),
	(173, 32598, 1, 1),
	(173, 33136, 1, 1),
	(174, 32598, 1, 1),
	(174, 33139, 1, 1),
	(175, 32598, 1, 1),
	(175, 33140, 1, 1),
	(176, 32598, 1, 1),
	(176, 33141, 1, 1),
	(177, 32598, 1, 1),
	(177, 33142, 1, 1),
	(178, 32598, 1, 1),
	(178, 33145, 1, 1),
	(179, 32598, 1, 1),
	(179, 33146, 1, 1),
	(180, 32598, 1, 1),
	(180, 33147, 1, 1),
	(181, 32598, 1, 1),
	(181, 33148, 1, 1),
	(182, 32598, 1, 1),
	(182, 33151, 1, 1),
	(183, 32598, 1, 1),
	(183, 33152, 1, 1),
	(184, 32598, 1, 1),
	(184, 33153, 1, 1),
	(185, 32598, 1, 1),
	(185, 33154, 1, 1),
	(186, 32616, 1, 1),
	(186, 33093, 1, 1),
	(187, 32616, 1, 1),
	(187, 33099, 1, 1),
	(188, 32616, 1, 1),
	(188, 33136, 1, 1),
	(189, 32616, 1, 1),
	(189, 33142, 1, 1),
	(190, 32616, 1, 1),
	(190, 33148, 1, 1),
	(191, 32616, 1, 1),
	(191, 33154, 1, 1),
	(192, 32728, 1, 1),
	(192, 33093, 1, 1),
	(193, 32728, 1, 1),
	(193, 33099, 1, 1),
	(194, 32728, 1, 1),
	(194, 33136, 1, 1),
	(195, 32728, 1, 1),
	(195, 33142, 1, 1),
	(196, 32728, 1, 1),
	(196, 33148, 1, 1),
	(197, 32728, 1, 1),
	(197, 33154, 1, 1),
	(198, 32785, 1, 1),
	(198, 33093, 1, 1),
	(199, 32785, 1, 1),
	(199, 33099, 1, 1),
	(200, 32785, 1, 1),
	(200, 33136, 1, 1),
	(201, 32785, 1, 1),
	(201, 33142, 1, 1),
	(202, 32785, 1, 1),
	(202, 33148, 1, 1),
	(203, 32785, 1, 1),
)SQL"
			+ R"SQL(	(203, 33154, 1, 1),
	(204, 32786, 1, 1),
	(204, 33093, 1, 1),
	(205, 32786, 1, 1),
	(205, 33099, 1, 1),
	(206, 32786, 1, 1),
	(206, 33136, 1, 1),
	(207, 32786, 1, 1),
	(207, 33142, 1, 1),
	(208, 32786, 1, 1),
	(208, 33148, 1, 1),
	(209, 32786, 1, 1),
	(209, 33154, 1, 1),
	(210, 32787, 1, 1),
	(210, 33093, 1, 1),
	(211, 32787, 1, 1),
	(211, 33099, 1, 1),
	(212, 32787, 1, 1),
	(212, 33136, 1, 1),
	(213, 32787, 1, 1),
	(213, 33142, 1, 1),
	(214, 32787, 1, 1),
	(214, 33148, 1, 1),
	(215, 32787, 1, 1),
	(215, 33154, 1, 1),
	(216, 32788, 1, 1),
	(216, 33090, 1, 1),
	(217, 32788, 1, 1),
	(217, 33096, 1, 1),
	(218, 32788, 1, 1),
	(218, 33133, 1, 1),
	(219, 32788, 1, 1),
	(219, 33139, 1, 1),
	(220, 32788, 1, 1),
	(220, 33145, 1, 1),
	(221, 32788, 1, 1),
	(221, 33151, 1, 1),
	(222, 32788, 1, 1),
	(222, 33157, 1, 1),
	(223, 32788, 1, 1),
	(223, 33405, 1, 1),
	(224, 32788, 1, 1),
	(224, 33987, 1, 1),
	(225, 32788, 1, 1),
	(225, 33993, 1, 1),
	(226, 32789, 1, 1),
	(226, 33090, 1, 1),
	(227, 32789, 1, 1),
	(227, 33096, 1, 1),
	(228, 32789, 1, 1),
	(228, 33133, 1, 1),
	(229, 32789, 1, 1),
	(229, 33139, 1, 1),
	(230, 32789, 1, 1),
	(230, 33145, 1, 1),
	(231, 32789, 1, 1),
	(231, 33151, 1, 1),
	(232, 32789, 1, 1),
	(232, 33157, 1, 1),
	(233, 32789, 1, 1),
	(233, 33405, 1, 1),
	(234, 32789, 1, 1),
	(234, 33987, 1, 1),
	(235, 32789, 1, 1),
	(235, 33993, 1, 1),
	(236, 32791, 1, 1),
	(236, 33090, 1, 1),
	(237, 32791, 1, 1),
	(237, 33096, 1, 1),
	(238, 32791, 1, 1),
	(238, 33133, 1, 1),
	(239, 32791, 1, 1),
	(239, 33139, 1, 1),
	(240, 32791, 1, 1),
	(240, 33145, 1, 1),
	(241, 32791, 1, 1),
	(241, 33151, 1, 1),
	(242, 32791, 1, 1),
	(242, 33157, 1, 1),
	(243, 32791, 1, 1),
	(243, 33405, 1, 1),
	(244, 32791, 1, 1),
	(244, 33987, 1, 1),
	(245, 32791, 1, 1),
	(245, 33993, 1, 1),
	(246, 32790, 1, 1),
	(246, 33090, 1, 1),
	(247, 32790, 1, 1),
	(247, 33096, 1, 1),
	(248, 32790, 1, 1),
	(248, 33133, 1, 1),
	(249, 32790, 1, 1),
	(249, 33139, 1, 1),
	(250, 32790, 1, 1),
	(250, 33145, 1, 1),
	(251, 32790, 1, 1),
	(251, 33151, 1, 1),
	(252, 32790, 1, 1),
	(252, 33157, 1, 1),
	(253, 32790, 1, 1),
	(253, 33405, 1, 1),
	(254, 32790, 1, 1),
	(254, 33987, 1, 1),
	(255, 32790, 1, 1),
	(255, 33993, 1, 1),
	(256, 32792, 1, 1),
	(256, 33090, 1, 1),
	(257, 32792, 1, 1),
	(257, 33096, 1, 1),
	(258, 32792, 1, 1),
	(258, 33133, 1, 1),
	(259, 32792, 1, 1),
	(259, 33139, 1, 1),
	(260, 32792, 1, 1),
	(260, 33145, 1, 1),
	(261, 32792, 1, 1),
	(261, 33151, 1, 1),
	(262, 32792, 1, 1),
	(262, 33157, 1, 1),
	(263, 32792, 1, 1),
	(263, 33405, 1, 1),
	(264, 32792, 1, 1),
	(264, 33987, 1, 1),
	(265, 32792, 1, 1),
	(265, 33993, 1, 1),
	(266, 32793, 1, 1),
	(266, 33090, 1, 1),
	(267, 32793, 1, 1),
	(267, 33096, 1, 1),
	(268, 32793, 1, 1),
	(268, 33133, 1, 1),
	(269, 32793, 1, 1),
	(269, 33139, 1, 1),
	(270, 32793, 1, 1),
	(270, 33145, 1, 1),
	(271, 32793, 1, 1),
	(271, 33151, 1, 1),
	(272, 32793, 1, 1),
	(272, 33157, 1, 1),
	(273, 32793, 1, 1),
	(273, 33405, 1, 1),
	(274, 32793, 1, 1),
	(274, 33987, 1, 1),
	(275, 32793, 1, 1),
	(275, 33993, 1, 1),
	(276, 32794, 1, 1),
	(276, 33090, 1, 1),
	(277, 32794, 1, 1),
	(277, 33096, 1, 1),
	(278, 32794, 1, 1),
	(278, 33133, 1, 1),
	(279, 32794, 1, 1),
	(279, 33139, 1, 1),
	(280, 32794, 1, 1),
	(280, 33145, 1, 1),
	(281, 32794, 1, 1),
	(281, 33151, 1, 1),
	(282, 32794, 1, 1),
	(282, 33157, 1, 1),
	(283, 32794, 1, 1),
	(283, 33405, 1, 1),
	(284, 32794, 1, 1),
	(284, 33987, 1, 1),
	(285, 32794, 1, 1),
	(285, 33993, 1, 1),
	(286, 32795, 1, 1),
	(286, 33091, 1, 1),
	(287, 32795, 1, 1),
	(287, 33097, 1, 1),
	(288, 32795, 1, 1),
	(288, 33134, 1, 1),
	(289, 32795, 1, 1),
	(289, 33140, 1, 1),
	(290, 32795, 1, 1),
	(290, 33146, 1, 1),
	(291, 32795, 1, 1),
	(291, 33152, 1, 1),
	(292, 32795, 1, 1),
	(292, 33158, 1, 1),
	(293, 32795, 1, 1),
	(293, 33433, 1, 1),
	(294, 32795, 1, 1),
	(294, 33988, 1, 1),
	(295, 32795, 1, 1),
	(295, 33994, 1, 1),
	(296, 32796, 1, 1),
	(296, 33091, 1, 1),
	(297, 32796, 1, 1),
	(297, 33097, 1, 1),
	(298, 32796, 1, 1),
	(298, 33134, 1, 1),
	(299, 32796, 1, 1),
	(299, 33140, 1, 1),
	(300, 32796, 1, 1),
	(300, 33146, 1, 1),
	(301, 32796, 1, 1),
	(301, 33152, 1, 1),
	(302, 32796, 1, 1),
	(302, 33158, 1, 1),
	(303, 32796, 1, 1),
	(303, 33433, 1, 1),
	(304, 32796, 1, 1),
	(304, 33988, 1, 1),
	(305, 32796, 1, 1),
	(305, 33994, 1, 1),
	(306, 32797, 1, 1),
	(306, 33091, 1, 1),
	(307, 32797, 1, 1),
	(307, 33097, 1, 1),
	(308, 32797, 1, 1),
	(308, 33134, 1, 1),
	(309, 32797, 1, 1),
	(309, 33140, 1, 1),
	(310, 32797, 1, 1),
	(310, 33146, 1, 1),
	(311, 32797, 1, 1),
	(311, 33152, 1, 1),
	(312, 32797, 1, 1),
	(312, 33158, 1, 1),
	(313, 32797, 1, 1),
	(313, 33433, 1, 1),
	(314, 32797, 1, 1),
	(314, 33988, 1, 1),
	(315, 32797, 1, 1),
	(315, 33994, 1, 1),
	(316, 32798, 1, 1),
	(316, 33091, 1, 1),
	(317, 32798, 1, 1),
	(317, 33097, 1, 1),
	(318, 32798, 1, 1),
	(318, 33134, 1, 1),
	(319, 32798, 1, 1),
	(319, 33140, 1, 1),
	(320, 32798, 1, 1),
	(320, 33146, 1, 1),
	(321, 32798, 1, 1),
	(321, 33152, 1, 1),
	(322, 32798, 1, 1),
	(322, 33158, 1, 1),
	(323, 32798, 1, 1),
	(323, 33433, 1, 1),
	(324, 32798, 1, 1),
	(324, 33988, 1, 1),
	(325, 32798, 1, 1),
	(325, 33994, 1, 1),
	(326, 32799, 1, 1),
	(326, 33091, 1, 1),
	(327, 32799, 1, 1),
	(327, 33097, 1, 1),
	(328, 32799, 1, 1),
	(328, 33134, 1, 1),
	(329, 32799, 1, 1),
	(329, 33140, 1, 1),
	(330, 32799, 1, 1),
	(330, 33146, 1, 1),
	(331, 32799, 1, 1),
	(331, 33152, 1, 1),
	(332, 32799, 1, 1),
	(332, 33158, 1, 1),
	(333, 32799, 1, 1),
	(333, 33433, 1, 1),
	(334, 32799, 1, 1),
	(334, 33988, 1, 1),
	(335, 32799, 1, 1),
	(335, 33994, 1, 1),
	(336, 32896, 1, 1),
	(336, 33091, 1, 1),
	(337, 32896, 1, 1),
	(337, 33097, 1, 1),
	(338, 32896, 1, 1),
	(338, 33134, 1, 1),
	(339, 32896, 1, 1),
	(339, 33140, 1, 1),
	(340, 32896, 1, 1),
	(340, 33146, 1, 1),
	(341, 32896, 1, 1),
	(341, 33152, 1, 1),
	(342, 32896, 1, 1),
	(342, 33158, 1, 1),
	(343, 32896, 1, 1),
	(343, 33433, 1, 1),
	(344, 32896, 1, 1),
	(344, 33988, 1, 1),
	(345, 32896, 1, 1),
	(345, 33994, 1, 1),
	(346, 32897, 1, 1),
	(346, 33092, 1, 1),
	(347, 32898, 1, 1),
	(347, 33092, 1, 1),
	(348, 32899, 1, 1),
	(348, 33092, 1, 1),
	(349, 32990, 1, 1),
	(349, 33092, 1, 1),
	(350, 32991, 1, 1),
	(350, 33092, 1, 1),
	(351, 32992, 1, 1),
	(351, 33092, 1, 1),
	(352, 32993, 1, 1),
	(352, 33092, 1, 1),
	(353, 32994, 1, 1),
	(353, 33092, 1, 1),
	(354, 32995, 1, 1),
	(354, 33092, 1, 1),
	(355, 32996, 1, 1),
	(355, 33092, 1, 1),
	(356, 32997, 1, 1),
	(356, 33092, 1, 1),
	(357, 32998, 1, 1),
	(357, 33092, 1, 1),
	(358, 32999, 1, 1),
	(358, 33092, 1, 1),
	(359, 33058, 1, 1),
	(359, 33092, 1, 1),
	(360, 33059, 1, 1),
	(360, 33092, 1, 1),
	(361, 33060, 1, 1),
	(361, 33092, 1, 1),
	(362, 33061, 1, 1),
	(362, 33098, 1, 1),
	(363, 33062, 1, 1),
	(363, 33098, 1, 1),
	(364, 33063, 1, 1),
	(364, 33098, 1, 1),
	(365, 33064, 1, 1),
	(365, 33098, 1, 1),
	(366, 33065, 1, 1),
	(366, 33135, 1, 1),
	(367, 33066, 1, 1),
	(367, 33135, 1, 1),
	(368, 33067, 1, 1),
	(368, 33141, 1, 1),
	(369, 33068, 1, 1),
	(369, 33141, 1, 1),
	(370, 33069, 1, 1),
	(370, 33147, 1, 1),
	(371, 33070, 1, 1),
	(371, 33147, 1, 1),
	(372, 33071, 1, 1),
	(372, 33098, 1, 1),
	(373, 33072, 1, 1),
	(373, 33153, 1, 1),
	(374, 33073, 1, 1),
	(374, 33153, 1, 1),
	(375, 33074, 1, 1),
	(375, 33159, 1, 1),
	(376, 33075, 1, 1),
	(376, 33880, 1, 1),
	(377, 33076, 1, 1),
	(377, 33995, 1, 1),
	(378, 33077, 1, 1),
	(378, 33989, 1, 1),
	(379, 33078, 1, 1),
	(379, 33135, 1, 1),
	(380, 33079, 1, 1),
	(380, 33092, 1, 1),
	(381, 33079, 1, 1),
	(381, 33098, 1, 1),
	(382, 33079, 1, 1),
	(382, 33135, 1, 1),
	(383, 33079, 1, 1),
	(383, 33141, 1, 1),
	(384, 33079, 1, 1),
	(384, 33147, 1, 1),
	(385, 33079, 1, 1),
	(385, 33153, 1, 1),
	(386, 33079, 1, 1),
	(386, 33159, 1, 1),
	(387, 33079, 1, 1),
	(387, 33880, 1, 1),
	(388, 33079, 1, 1),
	(388, 33989, 1, 1),
	(389, 33079, 1, 1),
	(389, 33995, 1, 1),
	(390, 33080, 1, 1),
	(390, 33092, 1, 1),
	(391, 33080, 1, 1),
	(391, 33098, 1, 1),
	(392, 33080, 1, 1),
	(392, 33135, 1, 1),
	(393, 33080, 1, 1),
	(393, 33141, 1, 1),
	(394, 33080, 1, 1),
	(394, 33147, 1, 1),
	(395, 33080, 1, 1),
	(395, 33153, 1, 1),
	(396, 33080, 1, 1),
	(396, 33159, 1, 1),
	(397, 33080, 1, 1),
	(397, 33880, 1, 1),
	(398, 33080, 1, 1),
	(398, 33989, 1, 1),
	(399, 33080, 1, 1),
	(399, 33995, 1, 1),
	(400, 33081, 1, 1),
	(400, 33092, 1, 1),
	(401, 33081, 1, 1),
	(401, 33098, 1, 1),
	(402, 33081, 1, 1),
	(402, 33135, 1, 1),
	(403, 33081, 1, 1),
	(403, 33141, 1, 1),
	(404, 33081, 1, 1),
	(404, 33147, 1, 1),
	(405, 33081, 1, 1),
	(405, 33153, 1, 1),
	(406, 33081, 1, 1),
	(406, 33159, 1, 1),
	(407, 33081, 1, 1),
	(407, 33880, 1, 1),
	(408, 33081, 1, 1),
	(408, 33989, 1, 1),
	(409, 33081, 1, 1),
	(409, 33995, 1, 1),
	(410, 33082, 1, 1),
	(410, 33092, 1, 1),
	(411, 33082, 1, 1),
	(411, 33098, 1, 1),
	(412, 33082, 1, 1),
	(412, 33135, 1, 1),
	(413, 33082, 1, 1),
	(413, 33141, 1, 1),
	(414, 33082, 1, 1),
	(414, 33147, 1, 1),
	(415, 33082, 1, 1),
	(415, 33153, 1, 1),
	(416, 33082, 1, 1),
	(416, 33159, 1, 1),
	(417, 33082, 1, 1),
	(417, 33880, 1, 1),
	(418, 33082, 1, 1),
	(418, 33989, 1, 1),
	(419, 33082, 1, 1),
	(419, 33995, 1, 1),
	(420, 33083, 1, 1),
	(420, 33092, 1, 1),
	(421, 33083, 1, 1),
	(421, 33098, 1, 1),
	(422, 33083, 1, 1),
	(422, 33135, 1, 1),
	(423, 33083, 1, 1),
	(423, 33141, 1, 1),
	(424, 33083, 1, 1),
	(424, 33147, 1, 1),
	(425, 33083, 1, 1),
	(425, 33153, 1, 1),
	(426, 33083, 1, 1),
	(426, 33159, 1, 1),
	(427, 33083, 1, 1),
	(427, 33880, 1, 1),
	(428, 33083, 1, 1),
	(428, 33989, 1, 1),
	(429, 33083, 1, 1),
	(429, 33995, 1, 1),
	(430, 33084, 1, 1),
	(430, 33092, 1, 1),
	(431, 33084, 1, 1),
	(431, 33098, 1, 1),
	(432, 33084, 1, 1),
	(432, 33135, 1, 1),
	(433, 33084, 1, 1),
	(433, 33141, 1, 1),
	(434, 33084, 1, 1),
	(434, 33147, 1, 1),
	(435, 33084, 1, 1),
	(435, 33153, 1, 1),
	(436, 33084, 1, 1),
	(436, 33159, 1, 1),
	(437, 33084, 1, 1),
	(437, 33880, 1, 1),
	(438, 33084, 1, 1),
	(438, 33989, 1, 1),
	(439, 33084, 1, 1),
	(439, 33995, 1, 1),
	(440, 33085, 1, 1),
	(440, 33092, 1, 1),
	(441, 33085, 1, 1),
	(441, 33098, 1, 1),
	(442, 33085, 1, 1),
	(442, 33135, 1, 1),
	(443, 33085, 1, 1),
	(443, 33141, 1, 1),
	(444, 33085, 1, 1),
	(444, 33147, 1, 1),
	(445, 33085, 1, 1),
	(445, 33153, 1, 1),
	(446, 33085, 1, 1),
	(446, 33159, 1, 1),
	(447, 33085, 1, 1),
	(447, 33880, 1, 1),
	(448, 33085, 1, 1),
	(448, 33989, 1, 1),
	(449, 33085, 1, 1),
	(449, 33995, 1, 1),
	(450, 33086, 1, 1),
	(450, 33092, 1, 1),
	(451, 33086, 1, 1),
	(451, 33098, 1, 1),
	(452, 33086, 1, 1),
	(452, 33135, 1, 1),
	(453, 33086, 1, 1),
	(453, 33141, 1, 1),
	(454, 33086, 1, 1),
	(454, 33147, 1, 1),
	(455, 33086, 1, 1),
	(455, 33153, 1, 1),
	(456, 33086, 1, 1),
	(456, 33159, 1, 1),
	(457, 33086, 1, 1),
	(457, 33880, 1, 1),
	(458, 33086, 1, 1),
	(458, 33989, 1, 1),
	(459, 33086, 1, 1),
	(459, 33995, 1, 1),
	(460, 33087, 1, 1),
	(460, 33092, 1, 1),
	(461, 33087, 1, 1),
	(461, 33098, 1, 1),
	(462, 33087, 1, 1),
	(462, 33135, 1, 1),
	(463, 33087, 1, 1),
	(463, 33141, 1, 1),
	(464, 33087, 1, 1),
	(464, 33147, 1, 1),
	(465, 33087, 1, 1),
	(465, 33153, 1, 1),
	(466, 33087, 1, 1),
	(466, 33159, 1, 1),
	(467, 33087, 1, 1),
	(467, 33880, 1, 1),
	(468, 33087, 1, 1),
	(468, 33989, 1, 1),
	(469, 33087, 1, 1),
	(469, 33995, 1, 1),
	(470, 33088, 1, 1),
	(470, 33092, 1, 1),
	(471, 33089, 1, 1),
	(471, 33092, 1, 1)
ON DUPLICATE KEY UPDATE
	`item_count` = VALUES(`item_count`),
	`consume` = VALUES(`consume`);

-- Preflight: every required component item must exist, or empowered camp availability can never work correctly.
DROP TEMPORARY TABLE IF EXISTS `tmp_fellowship_item_seed_conflict_guard`;
CREATE TEMPORARY TABLE `tmp_fellowship_item_seed_conflict_guard` (`id` int NOT NULL PRIMARY KEY) ENGINE=Memory;

INSERT INTO `tmp_fellowship_item_seed_conflict_guard` (`id`)
SELECT 1
FROM `fellowship_camp_type_requirements` req
LEFT JOIN `items` item
	ON item.`id` = req.`item_id`
WHERE req.`camp_type_id` BETWEEN 2 AND 471
	AND item.`id` IS NULL
LIMIT 1;
INSERT INTO `tmp_fellowship_item_seed_conflict_guard` (`id`)
SELECT 1
FROM `fellowship_camp_type_requirements` req
LEFT JOIN `items` item
	ON item.`id` = req.`item_id`
WHERE req.`camp_type_id` BETWEEN 2 AND 471
	AND item.`id` IS NULL
LIMIT 1;

DROP TEMPORARY TABLE IF EXISTS `tmp_fellowship_item_seed_conflict_guard`;

COMMIT;



-- Fellowship camp dbstr description id backfill.
-- Run this if the full fellowship camp catalog was already applied before description_dbstr_id values were added.

START TRANSACTION;

UPDATE `fellowship_camp_types`
SET `description_dbstr_id` = CASE `id`
    WHEN 1 THEN 41678
    WHEN 2 THEN 41200
    WHEN 3 THEN 41201
    WHEN 4 THEN 41202
    WHEN 5 THEN 41203
    WHEN 6 THEN 41204
    WHEN 7 THEN 41205
    WHEN 8 THEN 41206
    WHEN 9 THEN 41207
    WHEN 10 THEN 41208
    WHEN 11 THEN 41209
    WHEN 12 THEN 41210
    WHEN 13 THEN 41211
    WHEN 14 THEN 41212
    WHEN 15 THEN 41213
    WHEN 16 THEN 41214
    WHEN 17 THEN 41215
    WHEN 18 THEN 41216
    WHEN 19 THEN 41217
    WHEN 20 THEN 41218
    WHEN 21 THEN 41219
    WHEN 22 THEN 41220
    WHEN 23 THEN 41221
    WHEN 24 THEN 41222
    WHEN 25 THEN 41223
    WHEN 26 THEN 41224
    WHEN 27 THEN 41225
    WHEN 28 THEN 41226
    WHEN 29 THEN 41227
    WHEN 30 THEN 41228
    WHEN 31 THEN 41229
    WHEN 32 THEN 41230
    WHEN 33 THEN 41231
    WHEN 34 THEN 41232
    WHEN 35 THEN 41233
)SQL"
			+ R"SQL(    WHEN 36 THEN 41234
    WHEN 37 THEN 41235
    WHEN 38 THEN 41236
    WHEN 39 THEN 41237
    WHEN 40 THEN 41238
    WHEN 41 THEN 41239
    WHEN 42 THEN 41240
    WHEN 43 THEN 41241
    WHEN 44 THEN 41242
    WHEN 45 THEN 41243
    WHEN 46 THEN 41244
    WHEN 47 THEN 41245
    WHEN 48 THEN 41246
    WHEN 49 THEN 41247
    WHEN 50 THEN 41248
    WHEN 51 THEN 41249
    WHEN 52 THEN 41250
    WHEN 53 THEN 41251
    WHEN 54 THEN 41252
    WHEN 55 THEN 41253
    WHEN 56 THEN 41254
    WHEN 57 THEN 41255
    WHEN 58 THEN 41256
    WHEN 59 THEN 41257
    WHEN 60 THEN 41258
    WHEN 61 THEN 41259
    WHEN 62 THEN 41260
    WHEN 63 THEN 41261
    WHEN 64 THEN 41262
    WHEN 65 THEN 41263
    WHEN 66 THEN 41264
    WHEN 67 THEN 41265
    WHEN 68 THEN 41266
    WHEN 69 THEN 41267
    WHEN 70 THEN 41268
    WHEN 71 THEN 41269
    WHEN 72 THEN 41270
    WHEN 73 THEN 41271
    WHEN 74 THEN 41272
    WHEN 75 THEN 41273
    WHEN 76 THEN 41274
    WHEN 77 THEN 41275
    WHEN 78 THEN 41276
    WHEN 79 THEN 41277
    WHEN 80 THEN 41278
    WHEN 81 THEN 41279
    WHEN 82 THEN 41280
    WHEN 83 THEN 41281
    WHEN 84 THEN 41282
    WHEN 85 THEN 41283
    WHEN 86 THEN 41284
    WHEN 87 THEN 41285
    WHEN 88 THEN 41286
    WHEN 89 THEN 41287
    WHEN 90 THEN 41288
    WHEN 91 THEN 41289
    WHEN 92 THEN 41290
    WHEN 93 THEN 41291
    WHEN 94 THEN 41292
    WHEN 95 THEN 41293
    WHEN 96 THEN 41294
    WHEN 97 THEN 41295
    WHEN 98 THEN 41296
    WHEN 99 THEN 41297
    WHEN 100 THEN 41298
    WHEN 101 THEN 41299
    WHEN 102 THEN 41300
    WHEN 103 THEN 41301
    WHEN 104 THEN 41302
    WHEN 105 THEN 41303
    WHEN 106 THEN 41304
    WHEN 107 THEN 41305
    WHEN 108 THEN 41306
    WHEN 109 THEN 41307
    WHEN 110 THEN 41308
    WHEN 111 THEN 41309
    WHEN 112 THEN 41310
    WHEN 113 THEN 41311
    WHEN 114 THEN 41312
    WHEN 115 THEN 41313
    WHEN 116 THEN 41314
    WHEN 117 THEN 41315
    WHEN 118 THEN 41316
    WHEN 119 THEN 41317
    WHEN 120 THEN 41318
    WHEN 121 THEN 41319
    WHEN 122 THEN 41320
    WHEN 123 THEN 41321
    WHEN 124 THEN 41322
    WHEN 125 THEN 41323
    WHEN 126 THEN 41324
    WHEN 127 THEN 41325
    WHEN 128 THEN 41326
    WHEN 129 THEN 41327
    WHEN 130 THEN 41328
    WHEN 131 THEN 41329
    WHEN 132 THEN 41330
    WHEN 133 THEN 41331
    WHEN 134 THEN 41332
    WHEN 135 THEN 41333
    WHEN 136 THEN 41334
    WHEN 137 THEN 41335
    WHEN 138 THEN 41336
    WHEN 139 THEN 41337
    WHEN 140 THEN 41338
    WHEN 141 THEN 41339
    WHEN 142 THEN 41340
    WHEN 143 THEN 41341
    WHEN 144 THEN 41342
    WHEN 145 THEN 41343
    WHEN 146 THEN 41344
    WHEN 147 THEN 41345
    WHEN 148 THEN 41346
    WHEN 149 THEN 41347
    WHEN 150 THEN 41352
    WHEN 151 THEN 41353
    WHEN 152 THEN 41354
    WHEN 153 THEN 41355
    WHEN 154 THEN 41356
    WHEN 155 THEN 41357
    WHEN 156 THEN 41358
    WHEN 157 THEN 41359
    WHEN 158 THEN 41360
    WHEN 159 THEN 41361
    WHEN 160 THEN 41362
    WHEN 161 THEN 41363
    WHEN 162 THEN 41364
    WHEN 163 THEN 41365
    WHEN 164 THEN 41366
    WHEN 165 THEN 41367
    WHEN 166 THEN 41368
    WHEN 167 THEN 41369
    WHEN 168 THEN 41370
    WHEN 169 THEN 41371
    WHEN 170 THEN 41376
    WHEN 171 THEN 41377
    WHEN 172 THEN 41378
    WHEN 173 THEN 41379
    WHEN 174 THEN 41380
    WHEN 175 THEN 41381
    WHEN 176 THEN 41382
    WHEN 177 THEN 41383
    WHEN 178 THEN 41384
    WHEN 179 THEN 41385
    WHEN 180 THEN 41386
    WHEN 181 THEN 41387
    WHEN 182 THEN 41388
    WHEN 183 THEN 41389
    WHEN 184 THEN 41390
    WHEN 185 THEN 41391
    WHEN 186 THEN 41392
    WHEN 187 THEN 41393
    WHEN 188 THEN 41394
    WHEN 189 THEN 41395
    WHEN 190 THEN 41396
    WHEN 191 THEN 41397
    WHEN 192 THEN 41398
    WHEN 193 THEN 41399
    WHEN 194 THEN 41400
    WHEN 195 THEN 41401
    WHEN 196 THEN 41402
    WHEN 197 THEN 41403
    WHEN 198 THEN 41404
    WHEN 199 THEN 41405
    WHEN 200 THEN 41406
    WHEN 201 THEN 41407
    WHEN 202 THEN 41408
    WHEN 203 THEN 41409
    WHEN 204 THEN 41410
    WHEN 205 THEN 41411
    WHEN 206 THEN 41412
    WHEN 207 THEN 41413
    WHEN 208 THEN 41414
    WHEN 209 THEN 41415
    WHEN 210 THEN 41416
    WHEN 211 THEN 41417
    WHEN 212 THEN 41418
    WHEN 213 THEN 41419
    WHEN 214 THEN 41420
    WHEN 215 THEN 41421
    WHEN 216 THEN 41422
    WHEN 217 THEN 41423
    WHEN 218 THEN 41424
    WHEN 219 THEN 41425
    WHEN 220 THEN 41426
    WHEN 221 THEN 41427
    WHEN 222 THEN 41428
    WHEN 223 THEN 41429
    WHEN 224 THEN 41430
    WHEN 225 THEN 41431
    WHEN 226 THEN 41432
    WHEN 227 THEN 41433
    WHEN 228 THEN 41434
    WHEN 229 THEN 41435
    WHEN 230 THEN 41436
    WHEN 231 THEN 41437
    WHEN 232 THEN 41438
    WHEN 233 THEN 41439
    WHEN 234 THEN 41440
    WHEN 235 THEN 41441
    WHEN 236 THEN 41442
    WHEN 237 THEN 41443
    WHEN 238 THEN 41444
    WHEN 239 THEN 41445
    WHEN 240 THEN 41446
    WHEN 241 THEN 41447
    WHEN 242 THEN 41448
    WHEN 243 THEN 41449
    WHEN 244 THEN 41450
    WHEN 245 THEN 41451
    WHEN 246 THEN 41452
    WHEN 247 THEN 41453
    WHEN 248 THEN 41454
    WHEN 249 THEN 41455
    WHEN 250 THEN 41456
    WHEN 251 THEN 41457
    WHEN 252 THEN 41458
    WHEN 253 THEN 41459
    WHEN 254 THEN 41460
    WHEN 255 THEN 41461
    WHEN 256 THEN 41462
    WHEN 257 THEN 41463
    WHEN 258 THEN 41464
    WHEN 259 THEN 41465
    WHEN 260 THEN 41466
    WHEN 261 THEN 41467
    WHEN 262 THEN 41468
    WHEN 263 THEN 41469
    WHEN 264 THEN 41470
    WHEN 265 THEN 41471
    WHEN 266 THEN 41472
    WHEN 267 THEN 41473
    WHEN 268 THEN 41474
    WHEN 269 THEN 41475
    WHEN 270 THEN 41476
    WHEN 271 THEN 41477
    WHEN 272 THEN 41478
    WHEN 273 THEN 41479
    WHEN 274 THEN 41480
    WHEN 275 THEN 41481
    WHEN 276 THEN 41482
    WHEN 277 THEN 41483
    WHEN 278 THEN 41484
    WHEN 279 THEN 41485
    WHEN 280 THEN 41486
    WHEN 281 THEN 41487
    WHEN 282 THEN 41488
    WHEN 283 THEN 41489
    WHEN 284 THEN 41490
    WHEN 285 THEN 41491
    WHEN 286 THEN 41492
    WHEN 287 THEN 41493
    WHEN 288 THEN 41494
    WHEN 289 THEN 41495
    WHEN 290 THEN 41496
    WHEN 291 THEN 41497
    WHEN 292 THEN 41498
    WHEN 293 THEN 41499
    WHEN 294 THEN 41500
    WHEN 295 THEN 41501
    WHEN 296 THEN 41502
    WHEN 297 THEN 41503
    WHEN 298 THEN 41504
    WHEN 299 THEN 41505
    WHEN 300 THEN 41506
    WHEN 301 THEN 41507
    WHEN 302 THEN 41508
    WHEN 303 THEN 41509
    WHEN 304 THEN 41510
    WHEN 305 THEN 41511
    WHEN 306 THEN 41512
    WHEN 307 THEN 41513
    WHEN 308 THEN 41514
    WHEN 309 THEN 41515
    WHEN 310 THEN 41516
    WHEN 311 THEN 41517
    WHEN 312 THEN 41518
    WHEN 313 THEN 41519
    WHEN 314 THEN 41520
    WHEN 315 THEN 41521
    WHEN 316 THEN 41522
    WHEN 317 THEN 41523
    WHEN 318 THEN 41524
    WHEN 319 THEN 41525
    WHEN 320 THEN 41526
    WHEN 321 THEN 41527
    WHEN 322 THEN 41528
    WHEN 323 THEN 41529
    WHEN 324 THEN 41530
    WHEN 325 THEN 41531
    WHEN 326 THEN 41532
    WHEN 327 THEN 41533
    WHEN 328 THEN 41534
    WHEN 329 THEN 41535
    WHEN 330 THEN 41536
    WHEN 331 THEN 41537
    WHEN 332 THEN 41538
    WHEN 333 THEN 41539
    WHEN 334 THEN 41540
    WHEN 335 THEN 41541
    WHEN 336 THEN 41542
    WHEN 337 THEN 41543
    WHEN 338 THEN 41544
    WHEN 339 THEN 41545
    WHEN 340 THEN 41546
    WHEN 341 THEN 41547
    WHEN 342 THEN 41548
    WHEN 343 THEN 41549
    WHEN 344 THEN 41550
    WHEN 345 THEN 41551
    WHEN 346 THEN 41552
    WHEN 347 THEN 41553
    WHEN 348 THEN 41554
    WHEN 349 THEN 41555
    WHEN 350 THEN 41556
    WHEN 351 THEN 41557
    WHEN 352 THEN 41558
    WHEN 353 THEN 41559
    WHEN 354 THEN 41560
    WHEN 355 THEN 41561
    WHEN 356 THEN 41562
    WHEN 357 THEN 41563
    WHEN 358 THEN 41564
    WHEN 359 THEN 41565
    WHEN 360 THEN 41566
    WHEN 361 THEN 41567
    WHEN 362 THEN 41568
    WHEN 363 THEN 41569
    WHEN 364 THEN 41570
    WHEN 365 THEN 41571
    WHEN 366 THEN 41572
    WHEN 367 THEN 41573
    WHEN 368 THEN 41574
    WHEN 369 THEN 41575
    WHEN 370 THEN 41576
    WHEN 371 THEN 41577
    WHEN 372 THEN 41578
    WHEN 373 THEN 41579
    WHEN 374 THEN 41580
    WHEN 375 THEN 41581
    WHEN 376 THEN 41582
    WHEN 377 THEN 41583
    WHEN 378 THEN 41584
    WHEN 379 THEN 41585
    WHEN 380 THEN 41586
    WHEN 381 THEN 41587
    WHEN 382 THEN 41588
    WHEN 383 THEN 41589
    WHEN 384 THEN 41590
    WHEN 385 THEN 41591
    WHEN 386 THEN 41592
    WHEN 387 THEN 41593
    WHEN 388 THEN 41594
    WHEN 389 THEN 41595
    WHEN 390 THEN 41596
    WHEN 391 THEN 41597
    WHEN 392 THEN 41598
    WHEN 393 THEN 41599
    WHEN 394 THEN 41600
    WHEN 395 THEN 41601
    WHEN 396 THEN 41602
    WHEN 397 THEN 41603
    WHEN 398 THEN 41604
    WHEN 399 THEN 41605
    WHEN 400 THEN 41606
    WHEN 401 THEN 41607
    WHEN 402 THEN 41608
    WHEN 403 THEN 41609
    WHEN 404 THEN 41610
    WHEN 405 THEN 41611
    WHEN 406 THEN 41612
    WHEN 407 THEN 41613
    WHEN 408 THEN 41614
    WHEN 409 THEN 41615
    WHEN 410 THEN 41616
    WHEN 411 THEN 41617
    WHEN 412 THEN 41618
    WHEN 413 THEN 41619
    WHEN 414 THEN 41620
    WHEN 415 THEN 41621
    WHEN 416 THEN 41622
    WHEN 417 THEN 41623
    WHEN 418 THEN 41624
    WHEN 419 THEN 41625
    WHEN 420 THEN 41626
    WHEN 421 THEN 41627
    WHEN 422 THEN 41628
    WHEN 423 THEN 41629
    WHEN 424 THEN 41630
    WHEN 425 THEN 41631
    WHEN 426 THEN 41632
    WHEN 427 THEN 41633
    WHEN 428 THEN 41634
    WHEN 429 THEN 41635
    WHEN 430 THEN 41636
    WHEN 431 THEN 41637
    WHEN 432 THEN 41638
    WHEN 433 THEN 41639
    WHEN 434 THEN 41640
    WHEN 435 THEN 41641
    WHEN 436 THEN 41642
    WHEN 437 THEN 41643
    WHEN 438 THEN 41644
    WHEN 439 THEN 41645
    WHEN 440 THEN 41646
    WHEN 441 THEN 41647
    WHEN 442 THEN 41648
    WHEN 443 THEN 41649
    WHEN 444 THEN 41650
    WHEN 445 THEN 41651
    WHEN 446 THEN 41652
    WHEN 447 THEN 41653
    WHEN 448 THEN 41654
    WHEN 449 THEN 41655
    WHEN 450 THEN 41656
    WHEN 451 THEN 41657
    WHEN 452 THEN 41658
    WHEN 453 THEN 41659
    WHEN 454 THEN 41660
    WHEN 455 THEN 41661
    WHEN 456 THEN 41662
    WHEN 457 THEN 41663
    WHEN 458 THEN 41664
    WHEN 459 THEN 41665
    WHEN 460 THEN 41666
    WHEN 461 THEN 41667
    WHEN 462 THEN 41668
    WHEN 463 THEN 41669
    WHEN 464 THEN 41670
    WHEN 465 THEN 41671
    WHEN 466 THEN 41672
    WHEN 467 THEN 41673
    WHEN 468 THEN 41674
    WHEN 469 THEN 41675
    WHEN 470 THEN 41676
    WHEN 471 THEN 41677
    ELSE `description_dbstr_id`
END
WHERE `id` IN (1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 253, 254, 255, 256, 257, 258, 259, 260, 261, 262, 263, 264, 265, 266, 267, 268, 269, 270, 271, 272, 273, 274, 275, 276, 277, 278, 279, 280, 281, 282, 283, 284, 285, 286, 287, 288, 289, 290, 291, 292, 293, 294, 295, 296, 297, 298, 299, 300, 301, 302, 303, 304, 305, 306, 307, 308, 309, 310, 311, 312, 313, 314, 315, 316, 317, 318, 319, 320, 321, 322, 323, 324, 325, 326, 327, 328, 329, 330, 331, 332, 333, 334, 335, 336, 337, 338, 339, 340, 341, 342, 343, 344, 345, 346, 347, 348, 349, 350, 351, 352, 353, 354, 355, 356, 357, 358, 359, 360, 361, 362, 363, 364, 365, 366, 367, 368, 369, 370, 371, 372, 373, 374, 375, 376, 377, 378, 379, 380, 381, 382, 383, 384, 385, 386, 387, 388, 389, 390, 391, 392, 393, 394, 395, 396, 397, 398, 399, 400, 401, 402, 403, 404, 405, 406, 407, 408, 409, 410, 411, 412, 413, 414, 415, 416, 417, 418, 419, 420, 421, 422, 423, 424, 425, 426, 427, 428, 429, 430, 431, 432, 433, 434, 435, 436, 437, 438, 439, 440, 441, 442, 443, 444, 445, 446, 447, 448, 449, 450, 451, 452, 453, 454, 455, 456, 457, 458, 459, 460, 461, 462, 463, 464, 465, 466, 467, 468, 469, 470, 471);

UPDATE `fellowship_camp_types`
SET `description` = REPLACE(`description`, 'bundle: Light Brown Fir', 'bundle: Light Brown Alder')
WHERE `id` = 372;

DELETE FROM `fellowship_camp_type_requirements`
WHERE `camp_type_id` = 372 AND `item_id` = 33147;

INSERT INTO `fellowship_camp_type_requirements`
    (`camp_type_id`, `item_id`, `item_count`, `consume`)
VALUES
    (372, 33098, 1, 1)
ON DUPLICATE KEY UPDATE
    `item_count` = VALUES(`item_count`),
    `consume` = VALUES(`consume`);

COMMIT;


-- Fellowship camp aura runtime data generated from the original spells_new Standard spell rows.
-- Applies after 2026_06_21_fellowship_camp_catalog.sql and wires camps to the visible campfire aura caster.
)SQL"
			+ R"SQL(-- This maps every empowered camp row currently present in the RoF2 fellowship_camp_types catalog.
-- spells_new also contains later/future Standard rows that do not have catalog rows yet:
-- Fine Standard of Extension I-IV, Fine Standard of Benefit Extension I-IV,
-- and Elegant/Extravagant focus tiers for Anger, Recovery, Conservation, Benefit Conservation,
-- Alacrity, Benefit Alacrity, Extension, and Benefit Extension.

START TRANSACTION;

SET @fellowship_camp_aura_npc_type_id := 990001;

INSERT INTO `npc_types`
	(`id`, `name`, `lastname`, `level`, `race`, `class`, `bodytype`, `hp`, `mana`, `gender`, `texture`, `size`, `npc_faction_id`, `mindmg`, `maxdmg`, `attack_count`, `special_abilities`, `runspeed`, `trackable`, `exclude`, `no_target_hotkey`, `show_name`, `untargetable`, `flymode`)
VALUES
	(@fellowship_camp_aura_npc_type_id, 'Fellowship_Camp_Aura', 'Fellowship Camp Aura', 1, 567, 1, 11, 1000000, 0, 2, 0, 1.0, 0, 0, 0, -1, '19,1^20,1^24,1^35,1', 0, 0, 1, 1, 0, 1, -1)
ON DUPLICATE KEY UPDATE
	`name` = VALUES(`name`),
	`lastname` = VALUES(`lastname`),
	`race` = VALUES(`race`),
	`bodytype` = VALUES(`bodytype`),
	`special_abilities` = VALUES(`special_abilities`),
	`exclude` = VALUES(`exclude`),
	`no_target_hotkey` = VALUES(`no_target_hotkey`),
	`show_name` = VALUES(`show_name`),
	`untargetable` = VALUES(`untargetable`);

UPDATE `fellowship_camp_types`
SET `aura_npc_type_id` = @fellowship_camp_aura_npc_type_id
WHERE `id` = 1
	AND `aura_npc_type_id` = 0;

CREATE TEMPORARY TABLE IF NOT EXISTS `tmp_fellowship_camp_aura_spells` (
	`camp_type_id` int(10) unsigned NOT NULL,
	`aura_spell_id` int(11) NOT NULL,
	`aura_spell_name` varchar(128) NOT NULL,
	PRIMARY KEY (`camp_type_id`)
) ENGINE=Memory;

DELETE FROM `tmp_fellowship_camp_aura_spells`;

INSERT INTO `tmp_fellowship_camp_aura_spells` (`camp_type_id`, `aura_spell_id`, `aura_spell_name`)
VALUES
	(2, 3092, 'Simple Standard of Anger I'), -- Initiate''s Fellowship of Anger I
	(3, 3094, 'Simple Standard of Anger II'), -- Initiate''s Fellowship of Anger II
	(4, 3095, 'Simple Standard of Anger III'), -- Initiate''s Fellowship of Anger III
	(5, 3096, 'Simple Standard of Anger IV'), -- Initiate''s Fellowship of Anger IV
	(6, 3097, 'Fine Standard of Anger I'), -- Apprentice''s Fellowship of Anger I
	(7, 3098, 'Fine Standard of Anger II'), -- Apprentice''s Fellowship of Anger II
	(8, 3099, 'Fine Standard of Anger III'), -- Apprentice''s Fellowship of Anger III
	(9, 3147, 'Fine Standard of Anger IV'), -- Apprentice''s Fellowship of Anger IV
	(10, 3148, 'Fancy Standard of Anger I'), -- Neophyte''s Fellowship of Anger I
	(11, 3149, 'Fancy Standard of Anger II'), -- Neophyte''s Fellowship of Anger II
	(12, 3211, 'Fancy Standard of Anger III'), -- Neophyte''s Fellowship of Anger III
	(13, 3212, 'Fancy Standard of Anger IV'), -- Neophyte''s Fellowship of Anger IV
	(14, 3213, 'Ornate Standard of Anger I'), -- Journeyman''s Fellowship of Anger I
	(15, 3214, 'Ornate Standard of Anger II'), -- Journeyman''s Fellowship of Anger II
	(16, 3215, 'Ornate Standard of Anger III'), -- Journeyman''s Fellowship of Anger III
	(17, 3216, 'Ornate Standard of Anger IV'), -- Journeyman''s Fellowship of Anger IV
	(18, 3217, 'Intricate Standard of Anger I'), -- Adept''s Fellowship of Anger I
	(19, 3218, 'Intricate Standard of Anger II'), -- Adept''s Fellowship of Anger II
	(20, 3219, 'Intricate Standard of Anger III'), -- Adept''s Fellowship of Anger III
	(21, 3220, 'Intricate Standard of Anger IV'), -- Adept''s Fellowship of Anger IV
	(22, 3556, 'Elaborate Standard of Anger I'), -- Expert''s Fellowship of Anger I
	(23, 3557, 'Elaborate Standard of Anger II'), -- Expert''s Fellowship of Anger II
	(24, 3558, 'Elaborate Standard of Anger III'), -- Expert''s Fellowship of Anger III
	(25, 3559, 'Elaborate Standard of Anger IV'), -- Expert''s Fellowship of Anger IV
	(26, 3677, 'Simple Standard of Recovery I'), -- Initiate''s Fellowship of Recovery I
	(27, 3678, 'Simple Standard of Recovery II'), -- Initiate''s Fellowship of Recovery II
	(28, 3679, 'Simple Standard of Recovery III'), -- Initiate''s Fellowship of Recovery III
	(29, 3680, 'Simple Standard of Recovery IV'), -- Initiate''s Fellowship of Recovery IV
	(30, 3707, 'Fine Standard of Recovery I'), -- Apprentice''s Fellowship of Recovery I
	(31, 3708, 'Fine Standard of Recovery II'), -- Apprentice''s Fellowship of Recovery II
	(32, 3709, 'Fine Standard of Recovery III'), -- Apprentice''s Fellowship of Recovery III
	(33, 3917, 'Fine Standard of Recovery IV'), -- Apprentice''s Fellowship of Recovery IV
	(34, 3918, 'Fancy Standard of Recovery I'), -- Neophyte''s Fellowship of Recovery I
	(35, 3919, 'Fancy Standard of Recovery II'), -- Neophyte''s Fellowship of Recovery II
	(36, 4044, 'Fancy Standard of Recovery III'), -- Neophyte''s Fellowship of Recovery III
	(37, 4045, 'Fancy Standard of Recovery IV'), -- Neophyte''s Fellowship of Recovery IV
	(38, 4046, 'Ornate Standard of Recovery I'), -- Journeyman''s Fellowship of Recovery I
	(39, 4047, 'Ornate Standard of Recovery II'), -- Journeyman''s Fellowship of Recovery II
	(40, 4048, 'Ornate Standard of Recovery III'), -- Journeyman''s Fellowship of Recovery III
	(41, 4181, 'Ornate Standard of Recovery IV'), -- Journeyman''s Fellowship of Recovery IV
	(42, 4182, 'Intricate Standard of Recovery I'), -- Adept''s Fellowship of Recovery I
	(43, 4183, 'Intricate Standard of Recovery II'), -- Adept''s Fellowship of Recovery II
	(44, 4184, 'Intricate Standard of Recovery III'), -- Adept''s Fellowship of Recovery III
	(45, 4750, 'Intricate Standard of Recovery IV'), -- Adept''s Fellowship of Recovery IV
	(46, 4751, 'Elaborate Standard of Recovery I'), -- Expert''s Fellowship of Recovery I
	(47, 4752, 'Elaborate Standard of Recovery II'), -- Expert''s Fellowship of Recovery II
	(48, 4753, 'Elaborate Standard of Recovery III'), -- Expert''s Fellowship of Recovery III
	(49, 4754, 'Elaborate Standard of Recovery IV'), -- Expert''s Fellowship of Recovery IV
	(50, 4755, 'Simple Standard of Conservation I'), -- Initiate''s Fellowship of Conservation I
	(51, 4756, 'Simple Standard of Conservation II'), -- Initiate''s Fellowship of Conservation II
	(52, 4757, 'Simple Standard of Conservation III'), -- Initiate''s Fellowship of Conservation III
	(53, 4758, 'Simple Standard of Conservation IV'), -- Initiate''s Fellowship of Conservation IV
	(54, 4759, 'Fine Standard of Conservation I'), -- Apprentice''s Fellowship of Conservation I
	(55, 4760, 'Fine Standard of Conservation II'), -- Apprentice''s Fellowship of Conservation II
	(56, 4761, 'Fine Standard of Conservation III'), -- Apprentice''s Fellowship of Conservation III
	(57, 4762, 'Fine Standard of Conservation IV'), -- Apprentice''s Fellowship of Conservation IV
	(58, 4763, 'Fancy Standard of Conservation I'), -- Neophyte''s Fellowship of Conservation I
	(59, 4764, 'Fancy Standard of Conservation II'), -- Neophyte''s Fellowship of Conservation II
	(60, 4765, 'Fancy Standard of Conservation III'), -- Neophyte''s Fellowship of Conservation III
	(61, 4766, 'Fancy Standard of Conservation IV'), -- Neophyte''s Fellowship of Conservation IV
	(62, 4767, 'Ornate Standard of Conservation I'), -- Journeyman''s Fellowship of Conservation I
	(63, 4768, 'Ornate Standard of Conservation II'), -- Journeyman''s Fellowship of Conservation II
	(64, 4769, 'Ornate Standard of Conservation III'), -- Journeyman''s Fellowship of Conservation III
	(65, 4770, 'Ornate Standard of Conservation IV'), -- Journeyman''s Fellowship of Conservation IV
	(66, 4771, 'Intricate Standard of Conservation I'), -- Adept''s Fellowship of Conservation I
	(67, 4772, 'Intricate Standard of Conservation II'), -- Adept''s Fellowship of Conservation II
	(68, 4773, 'Intricate Standard of Conservation III'), -- Adept''s Fellowship of Conservation III
	(69, 4774, 'Intricate Standard of Conservation IV'), -- Adept''s Fellowship of Conservation IV
	(70, 4775, 'Elaborate Standard of Conservation I'), -- Expert''s Fellowship of Conservation I
	(71, 4776, 'Elaborate Standard of Conservation II'), -- Expert''s Fellowship of Conservation II
	(72, 4777, 'Elaborate Standard of Conservation III'), -- Expert''s Fellowship of Conservation III
	(73, 4778, 'Elaborate Standard of Conservation IV'), -- Expert''s Fellowship of Conservation IV
	(74, 4779, 'Simple Standard of Benefit Conservation I'), -- Initiate''s Fellowship of Benefit Conservation I
	(75, 4780, 'Simple Standard of Benefit Conservation II'), -- Initiate''s Fellowship of Benefit Conservation II
	(76, 4781, 'Simple Standard of Benefit Conservation III'), -- Initiate''s Fellowship of Benefit Conservation III
	(77, 4782, 'Simple Standard of Benefit Conservation IV'), -- Initiate''s Fellowship of Benefit Conservation IV
	(78, 4783, 'Fine Standard of Benefit Conservation I'), -- Apprentice''s Fellowship of Benefit Conservation I
	(79, 4784, 'Fine Standard of Benefit Conservation II'), -- Apprentice''s Fellowship of Benefit Conservation II
	(80, 4785, 'Fine Standard of Benefit Conservation III'), -- Apprentice''s Fellowship of Benefit Conservation III
	(81, 5764, 'Fine Standard of Benefit Conservation IV'), -- Apprentice''s Fellowship of Benefit Conservation IV
	(82, 5765, 'Fancy Standard of Benefit Conservation I'), -- Neophyte''s Fellowship of Benefit Conservation I
	(83, 5766, 'Fancy Standard of Benefit Conservation II'), -- Neophyte''s Fellowship of Benefit Conservation II
	(84, 5767, 'Fancy Standard of Benefit Conservation III'), -- Neophyte''s Fellowship of Benefit Conservation III
	(85, 5768, 'Fancy Standard of Benefit Conservation IV'), -- Neophyte''s Fellowship of Benefit Conservation IV
	(86, 5769, 'Ornate Standard of Benefit Conservation I'), -- Journeyman''s Fellowship of Benefit Conservation I
	(87, 5833, 'Ornate Standard of Benefit Conservation II'), -- Journeyman''s Fellowship of Benefit Conservation II
	(88, 5834, 'Ornate Standard of Benefit Conservation III'), -- Journeyman''s Fellowship of Benefit Conservation III
	(89, 5835, 'Ornate Standard of Benefit Conservation IV'), -- Journeyman''s Fellowship of Benefit Conservation IV
	(90, 5836, 'Intricate Standard of Benefit Conservation I'), -- Adept''s Fellowship of Benefit Conservation I
	(91, 5884, 'Intricate Standard of Benefit Conservation II'), -- Adept''s Fellowship of Benefit Conservation II
	(92, 5885, 'Intricate Standard of Benefit Conservation III'), -- Adept''s Fellowship of Benefit Conservation III
	(93, 5886, 'Intricate Standard of Benefit Conservation IV'), -- Adept''s Fellowship of Benefit Conservation IV
	(94, 5890, 'Elaborate Standard of Benefit Conservation I'), -- Expert''s Fellowship of Benefit Conservation I
	(95, 5891, 'Elaborate Standard of Benefit Conservation II'), -- Expert''s Fellowship of Benefit Conservation II
	(96, 5892, 'Elaborate Standard of Benefit Conservation III'), -- Expert''s Fellowship of Benefit Conservation III
	(97, 5893, 'Elaborate Standard of Benefit Conservation IV'), -- Expert''s Fellowship of Benefit Conservation IV
	(98, 5894, 'Simple Standard of Alacrity I'), -- Initiate''s Fellowship of Alacrity I
	(99, 5895, 'Simple Standard of Alacrity II'), -- Initiate''s Fellowship of Alacrity II
	(100, 5896, 'Simple Standard of Alacrity III'), -- Initiate''s Fellowship of Alacrity III
	(101, 5897, 'Simple Standard of Alacrity IV'), -- Initiate''s Fellowship of Alacrity IV
	(102, 5898, 'Fine Standard of Alacrity I'), -- Apprentice''s Fellowship of Alacrity I
	(103, 5899, 'Fine Standard of Alacrity II'), -- Apprentice''s Fellowship of Alacrity II
	(104, 5940, 'Fine Standard of Alacrity III'), -- Apprentice''s Fellowship of Alacrity III
	(105, 5941, 'Fine Standard of Alacrity IV'), -- Apprentice''s Fellowship of Alacrity IV
	(106, 5942, 'Fancy Standard of Alacrity I'), -- Neophyte''s Fellowship of Alacrity I
	(107, 5954, 'Fancy Standard of Alacrity II'), -- Neophyte''s Fellowship of Alacrity II
	(108, 5955, 'Fancy Standard of Alacrity III'), -- Neophyte''s Fellowship of Alacrity III
	(109, 5956, 'Fancy Standard of Alacrity IV'), -- Neophyte''s Fellowship of Alacrity IV
	(110, 5957, 'Ornate Standard of Alacrity I'), -- Journeyman''s Fellowship of Alacrity I
	(111, 5958, 'Ornate Standard of Alacrity II'), -- Journeyman''s Fellowship of Alacrity II
	(112, 5959, 'Ornate Standard of Alacrity III'), -- Journeyman''s Fellowship of Alacrity III
	(113, 5960, 'Ornate Standard of Alacrity IV'), -- Journeyman''s Fellowship of Alacrity IV
	(114, 5961, 'Intricate Standard of Alacrity I'), -- Adept''s Fellowship of Alacrity I
	(115, 5962, 'Intricate Standard of Alacrity II'), -- Adept''s Fellowship of Alacrity II
	(116, 5963, 'Intricate Standard of Alacrity III'), -- Adept''s Fellowship of Alacrity III
	(117, 5964, 'Intricate Standard of Alacrity IV'), -- Adept''s Fellowship of Alacrity IV
	(118, 5965, 'Elaborate Standard of Alacrity I'), -- Expert''s Fellowship of Alacrity I
	(119, 5966, 'Elaborate Standard of Alacrity II'), -- Expert''s Fellowship of Alacrity II
	(120, 5967, 'Elaborate Standard of Alacrity III'), -- Expert''s Fellowship of Alacrity III
	(121, 5968, 'Elaborate Standard of Alacrity IV'), -- Expert''s Fellowship of Alacrity IV
	(122, 5969, 'Simple Standard of Benefit Alacrity I'), -- Initiate''s Fellowship of Benefit Alacrity I
	(123, 5970, 'Simple Standard of Benefit Alacrity II'), -- Initiate''s Fellowship of Benefit Alacrity II
	(124, 5971, 'Simple Standard of Benefit Alacrity III'), -- Initiate''s Fellowship of Benefit Alacrity III
	(125, 5972, 'Simple Standard of Benefit Alacrity IV'), -- Initiate''s Fellowship of Benefit Alacrity IV
	(126, 5973, 'Fine Standard of Benefit Alacrity I'), -- Apprentice''s Fellowship of Benefit Alacrity I
	(127, 5974, 'Fine Standard of Benefit Alacrity II'), -- Apprentice''s Fellowship of Benefit Alacrity II
)SQL"
			+ R"SQL(	(128, 6076, 'Fine Standard of Benefit Alacrity III'), -- Apprentice''s Fellowship of Benefit Alacrity III
	(129, 6077, 'Fine Standard of Benefit Alacrity IV'), -- Apprentice''s Fellowship of Benefit Alacrity IV
	(130, 6078, 'Fancy Standard of Benefit Alacrity I'), -- Neophyte''s Fellowship of Benefit Alacrity I
	(131, 6082, 'Fancy Standard of Benefit Alacrity II'), -- Neophyte''s Fellowship of Benefit Alacrity II
	(132, 6083, 'Fancy Standard of Benefit Alacrity III'), -- Neophyte''s Fellowship of Benefit Alacrity III
	(133, 6084, 'Fancy Standard of Benefit Alacrity IV'), -- Neophyte''s Fellowship of Benefit Alacrity IV
	(134, 6085, 'Ornate Standard of Benefit Alacrity I'), -- Journeyman''s Fellowship of Benefit Alacrity I
	(135, 6086, 'Ornate Standard of Benefit Alacrity II'), -- Journeyman''s Fellowship of Benefit Alacrity II
	(136, 6087, 'Ornate Standard of Benefit Alacrity III'), -- Journeyman''s Fellowship of Benefit Alacrity III
	(137, 6088, 'Ornate Standard of Benefit Alacrity IV'), -- Journeyman''s Fellowship of Benefit Alacrity IV
	(138, 6136, 'Intricate Standard of Benefit Alacrity I'), -- Adept''s Fellowship of Benefit Alacrity I
	(139, 6137, 'Intricate Standard of Benefit Alacrity II'), -- Adept''s Fellowship of Benefit Alacrity II
	(140, 6138, 'Intricate Standard of Benefit Alacrity III'), -- Adept''s Fellowship of Benefit Alacrity III
	(141, 6139, 'Intricate Standard of Benefit Alacrity IV'), -- Adept''s Fellowship of Benefit Alacrity IV
	(142, 6148, 'Elaborate Standard of Benefit Alacrity I'), -- Expert''s Fellowship of Benefit Alacrity I
	(143, 6149, 'Elaborate Standard of Benefit Alacrity II'), -- Expert''s Fellowship of Benefit Alacrity II
	(144, 6150, 'Elaborate Standard of Benefit Alacrity III'), -- Expert''s Fellowship of Benefit Alacrity III
	(145, 6151, 'Elaborate Standard of Benefit Alacrity IV'), -- Expert''s Fellowship of Benefit Alacrity IV
	(146, 7235, 'Simple Standard of Extension I'), -- Initiate''s Fellowship of Extension I
	(147, 7236, 'Simple Standard of Extension II'), -- Initiate''s Fellowship of Extension II
	(148, 7237, 'Simple Standard of Extension III'), -- Initiate''s Fellowship of Extension III
	(149, 7238, 'Simple Standard of Extension IV'), -- Initiate''s Fellowship of Extension IV
	(150, 7243, 'Fancy Standard of Extension I'), -- Neophyte''s Fellowship of Extension I
	(151, 7244, 'Fancy Standard of Extension II'), -- Neophyte''s Fellowship of Extension II
	(152, 7245, 'Fancy Standard of Extension III'), -- Neophyte''s Fellowship of Extension III
	(153, 7246, 'Fancy Standard of Extension IV'), -- Neophyte''s Fellowship of Extension IV
	(154, 7247, 'Ornate Standard of Extension I'), -- Journeyman''s Fellowship of Extension I
	(155, 7248, 'Ornate Standard of Extension II'), -- Journeyman''s Fellowship of Extension II
	(156, 7249, 'Ornate Standard of Extension III'), -- Journeyman''s Fellowship of Extension III
	(157, 7250, 'Ornate Standard of Extension IV'), -- Journeyman''s Fellowship of Extension IV
	(158, 7274, 'Intricate Standard of Extension I'), -- Adept''s Fellowship of Extension I
	(159, 7275, 'Intricate Standard of Extension II'), -- Adept''s Fellowship of Extension II
	(160, 7276, 'Intricate Standard of Extension III'), -- Adept''s Fellowship of Extension III
	(161, 7277, 'Intricate Standard of Extension IV'), -- Adept''s Fellowship of Extension IV
	(162, 7278, 'Elaborate Standard of Extension I'), -- Expert''s Fellowship of Extension I
	(163, 7279, 'Elaborate Standard of Extension II'), -- Expert''s Fellowship of Extension II
	(164, 7280, 'Elaborate Standard of Extension III'), -- Expert''s Fellowship of Extension III
	(165, 7281, 'Elaborate Standard of Extension IV'), -- Expert''s Fellowship of Extension IV
	(166, 7282, 'Simple Standard of Benefit Extension I'), -- Initiate''s Fellowship of Benefit Extension I
	(167, 7283, 'Simple Standard of Benefit Extension II'), -- Initiate''s Fellowship of Benefit Extension II
	(168, 7284, 'Simple Standard of Benefit Extension III'), -- Initiate''s Fellowship of Benefit Extension III
	(169, 7285, 'Simple Standard of Benefit Extension IV'), -- Initiate''s Fellowship of Benefit Extension IV
	(170, 7290, 'Fancy Standard of Benefit Extension I'), -- Neophyte''s Fellowship of Benefit Extension I
	(171, 7291, 'Fancy Standard of Benefit Extension II'), -- Neophyte''s Fellowship of Benefit Extension II
	(172, 7292, 'Fancy Standard of Benefit Extension III'), -- Neophyte''s Fellowship of Benefit Extension III
	(173, 7293, 'Fancy Standard of Benefit Extension IV'), -- Neophyte''s Fellowship of Benefit Extension IV
	(174, 7294, 'Ornate Standard of Benefit Extension I'), -- Journeyman''s Fellowship of Benefit Extension I
	(175, 7295, 'Ornate Standard of Benefit Extension II'), -- Journeyman''s Fellowship of Benefit Extension II
	(176, 7296, 'Ornate Standard of Benefit Extension III'), -- Journeyman''s Fellowship of Benefit Extension III
	(177, 7297, 'Ornate Standard of Benefit Extension IV'), -- Journeyman''s Fellowship of Benefit Extension IV
	(178, 7298, 'Intricate Standard of Benefit Extension I'), -- Adept''s Fellowship of Benefit Extension I
	(179, 7299, 'Intricate Standard of Benefit Extension II'), -- Adept''s Fellowship of Benefit Extension II
	(180, 7348, 'Intricate Standard of Benefit Extension III'), -- Adept''s Fellowship of Benefit Extension III
	(181, 7349, 'Intricate Standard of Benefit Extension IV'), -- Adept''s Fellowship of Benefit Extension IV
	(182, 7350, 'Elaborate Standard of Benefit Extension I'), -- Expert''s Fellowship of Benefit Extension I
	(183, 7351, 'Elaborate Standard of Benefit Extension II'), -- Expert''s Fellowship of Benefit Extension II
	(184, 7352, 'Elaborate Standard of Benefit Extension III'), -- Expert''s Fellowship of Benefit Extension III
	(185, 7353, 'Elaborate Standard of Benefit Extension IV'), -- Expert''s Fellowship of Benefit Extension IV
	(186, 7354, 'Standard of Cleave'), -- Initiate''s Fellowship of Cleave
	(187, 7354, 'Standard of Cleave'), -- Apprentice''s Fellowship of Cleave
	(188, 7354, 'Standard of Cleave'), -- Neophyte''s Fellowship of Cleave
	(189, 7354, 'Standard of Cleave'), -- Journeyman''s Fellowship of Cleave
	(190, 7354, 'Standard of Cleave'), -- Adept''s Fellowship of Cleave
	(191, 7354, 'Standard of Cleave'), -- Expert''s Fellowship of Cleave
	(192, 7355, 'Standard of Ferocity'), -- Initiate''s Fellowship of Ferocity
	(193, 7355, 'Standard of Ferocity'), -- Apprentice''s Fellowship of Ferocity
	(194, 7355, 'Standard of Ferocity'), -- Neophyte''s Fellowship of Ferocity
	(195, 7355, 'Standard of Ferocity'), -- Journeyman''s Fellowship of Ferocity
	(196, 7355, 'Standard of Ferocity'), -- Adept''s Fellowship of Ferocity
	(197, 7355, 'Standard of Ferocity'), -- Expert''s Fellowship of Ferocity
	(198, 7356, 'Standard of Sharpshooting'), -- Initiate''s Fellowship of Sharpshooting
	(199, 7356, 'Standard of Sharpshooting'), -- Apprentice''s Fellowship of Sharpshooting
	(200, 7356, 'Standard of Sharpshooting'), -- Neophyte''s Fellowship of Sharpshooting
	(201, 7356, 'Standard of Sharpshooting'), -- Journeyman''s Fellowship of Sharpshooting
	(202, 7356, 'Standard of Sharpshooting'), -- Adept''s Fellowship of Sharpshooting
	(203, 7356, 'Standard of Sharpshooting'), -- Expert''s Fellowship of Sharpshooting
	(204, 7357, 'Standard of Evasion'), -- Initiate''s Fellowship of Evasion
	(205, 7357, 'Standard of Evasion'), -- Apprentice''s Fellowship of Evasion
	(206, 7357, 'Standard of Evasion'), -- Neophyte''s Fellowship of Evasion
	(207, 7357, 'Standard of Evasion'), -- Journeyman''s Fellowship of Evasion
	(208, 7357, 'Standard of Evasion'), -- Adept''s Fellowship of Evasion
	(209, 7357, 'Standard of Evasion'), -- Expert''s Fellowship of Evasion
	(210, 7358, 'Standard of Prevention'), -- Initiate''s Fellowship of Prevention
	(211, 7358, 'Standard of Prevention'), -- Apprentice''s Fellowship of Prevention
	(212, 7358, 'Standard of Prevention'), -- Neophyte''s Fellowship of Prevention
	(213, 7358, 'Standard of Prevention'), -- Journeyman''s Fellowship of Prevention
	(214, 7358, 'Standard of Prevention'), -- Adept''s Fellowship of Prevention
	(215, 7358, 'Standard of Prevention'), -- Expert''s Fellowship of Prevention
	(216, 7359, 'Standard of the Beast'), -- Initiate''s Fellowship of the Beast
	(217, 7359, 'Standard of the Beast'), -- Apprentice''s Fellowship of the Beast
	(218, 7359, 'Standard of the Beast'), -- Neophyte''s Fellowship of the Beast
	(219, 7359, 'Standard of the Beast'), -- Journeyman''s Fellowship of the Beast
	(220, 7359, 'Standard of the Beast'), -- Adept''s Fellowship of the Beast
	(221, 7359, 'Standard of the Beast'), -- Expert''s Fellowship of the Beast
	(222, 7359, 'Standard of the Beast'), -- Specialist''s Fellowship of the Beast
	(223, 7359, 'Standard of the Beast'), -- Disciple''s Fellowship of the Beast
	(224, 7359, 'Standard of the Beast'), -- Master''s Fellowship of the Beast
	(225, 7359, 'Standard of the Beast'), -- Grandmaster''s Fellowship of the Beast
	(226, 7360, 'Standard of the Ursine'), -- Initiate''s Fellowship of the Ursine
	(227, 7360, 'Standard of the Ursine'), -- Apprentice''s Fellowship of the Ursine
	(228, 7360, 'Standard of the Ursine'), -- Neophyte''s Fellowship of the Ursine
	(229, 7360, 'Standard of the Ursine'), -- Journeyman''s Fellowship of the Ursine
	(230, 7360, 'Standard of the Ursine'), -- Adept''s Fellowship of the Ursine
	(231, 7360, 'Standard of the Ursine'), -- Expert''s Fellowship of the Ursine
	(232, 7360, 'Standard of the Ursine'), -- Specialist''s Fellowship of the Ursine
	(233, 7360, 'Standard of the Ursine'), -- Disciple''s Fellowship of the Ursine
	(234, 7360, 'Standard of the Ursine'), -- Master''s Fellowship of the Ursine
	(235, 7360, 'Standard of the Ursine'), -- Grandmaster''s Fellowship of the Ursine
	(236, 7361, 'Standard of the Simian'), -- Initiate''s Fellowship of the Simian
	(237, 7361, 'Standard of the Simian'), -- Apprentice''s Fellowship of the Simian
	(238, 7361, 'Standard of the Simian'), -- Neophyte''s Fellowship of the Simian
	(239, 7361, 'Standard of the Simian'), -- Journeyman''s Fellowship of the Simian
	(240, 7361, 'Standard of the Simian'), -- Adept''s Fellowship of the Simian
	(241, 7361, 'Standard of the Simian'), -- Expert''s Fellowship of the Simian
	(242, 7361, 'Standard of the Simian'), -- Specialist''s Fellowship of the Simian
	(243, 7361, 'Standard of the Simian'), -- Disciple''s Fellowship of the Simian
	(244, 7361, 'Standard of the Simian'), -- Master''s Fellowship of the Simian
	(245, 7361, 'Standard of the Simian'), -- Grandmaster''s Fellowship of the Simian
	(246, 7362, 'Standard of the Feline'), -- Initiate''s Fellowship of the Feline
	(247, 7362, 'Standard of the Feline'), -- Apprentice''s Fellowship of the Feline
	(248, 7362, 'Standard of the Feline'), -- Neophyte''s Fellowship of the Feline
	(249, 7362, 'Standard of the Feline'), -- Journeyman''s Fellowship of the Feline
	(250, 7362, 'Standard of the Feline'), -- Adept''s Fellowship of the Feline
	(251, 7362, 'Standard of the Feline'), -- Expert''s Fellowship of the Feline
	(252, 7362, 'Standard of the Feline'), -- Specialist''s Fellowship of the Feline
	(253, 7362, 'Standard of the Feline'), -- Disciple''s Fellowship of the Feline
	(254, 7362, 'Standard of the Feline'), -- Master''s Fellowship of the Feline
	(255, 7362, 'Standard of the Feline'), -- Grandmaster''s Fellowship of the Feline
	(256, 7363, 'Standard of the Cetacean'), -- Initiate''s Fellowship of the Cetecean
	(257, 7363, 'Standard of the Cetacean'), -- Apprentice''s Fellowship of the Cetecean
	(258, 7363, 'Standard of the Cetacean'), -- Neophyte''s Fellowship of the Cetecean
	(259, 7363, 'Standard of the Cetacean'), -- Journeyman''s Fellowship of the Cetecean
	(260, 7363, 'Standard of the Cetacean'), -- Adept''s Fellowship of the Cetecean
	(261, 7363, 'Standard of the Cetacean'), -- Expert''s Fellowship of the Cetecean
	(262, 7363, 'Standard of the Cetacean'), -- Specialist''s Fellowship of the Cetecean
	(263, 7363, 'Standard of the Cetacean'), -- Disciple''s Fellowship of the Cetecean
	(264, 7363, 'Standard of the Cetacean'), -- Master''s Fellowship of the Cetecean
	(265, 7363, 'Standard of the Cetacean'), -- Grandmaster''s Fellowship of the Cetecean
	(266, 7364, 'Standard of the Avian'), -- Initiate''s Fellowship of the Avian
	(267, 7364, 'Standard of the Avian'), -- Apprentice''s Fellowship of the Avian
	(268, 7364, 'Standard of the Avian'), -- Neophyte''s Fellowship of the Avian
	(269, 7364, 'Standard of the Avian'), -- Journeyman''s Fellowship of the Avian
	(270, 7364, 'Standard of the Avian'), -- Adept''s Fellowship of the Avian
	(271, 7364, 'Standard of the Avian'), -- Expert''s Fellowship of the Avian
	(272, 7364, 'Standard of the Avian'), -- Specialist''s Fellowship of the Avian
	(273, 7364, 'Standard of the Avian'), -- Disciple''s Fellowship of the Avian
	(274, 7364, 'Standard of the Avian'), -- Master''s Fellowship of the Avian
	(275, 7364, 'Standard of the Avian'), -- Grandmaster''s Fellowship of the Avian
	(276, 7365, 'Standard of the Serpentine'), -- Initiate''s Fellowship of the Serpentine
	(277, 7365, 'Standard of the Serpentine'), -- Apprentice''s Fellowship of the Serpentine
	(278, 7365, 'Standard of the Serpentine'), -- Neophyte''s Fellowship of the Serpentine
	(279, 7365, 'Standard of the Serpentine'), -- Journeyman''s Fellowship of the Serpentine
	(280, 7365, 'Standard of the Serpentine'), -- Adept''s Fellowship of the Serpentine
	(281, 7365, 'Standard of the Serpentine'), -- Expert''s Fellowship of the Serpentine
	(282, 7365, 'Standard of the Serpentine'), -- Specialist''s Fellowship of the Serpentine
	(283, 7365, 'Standard of the Serpentine'), -- Disciple''s Fellowship of the Serpentine
	(284, 7365, 'Standard of the Serpentine'), -- Master''s Fellowship of the Serpentine
)SQL"
			+ R"SQL(	(285, 7365, 'Standard of the Serpentine'), -- Grandmaster''s Fellowship of the Serpentine
	(286, 7368, 'Standard of Druzzil'), -- Initiate''s Fellowship of Druzzil
	(287, 7368, 'Standard of Druzzil'), -- Apprentice''s Fellowship of Druzzil
	(288, 7368, 'Standard of Druzzil'), -- Neophyte''s Fellowship of Druzzil
	(289, 7368, 'Standard of Druzzil'), -- Journeyman''s Fellowship of Druzzil
	(290, 7368, 'Standard of Druzzil'), -- Adept''s Fellowship of Druzzil
	(291, 7368, 'Standard of Druzzil'), -- Expert''s Fellowship of Druzzil
	(292, 7368, 'Standard of Druzzil'), -- Specialist''s Fellowship of Druzzil
	(293, 7368, 'Standard of Druzzil'), -- Disciple''s Fellowship of Druzzil
	(294, 7368, 'Standard of Druzzil'), -- Master''s Fellowship of Druzzil
	(295, 7368, 'Standard of Druzzil'), -- Grandmaster''s Fellowship of Druzzil
	(296, 7366, 'Standard of Fennin'), -- Initiate''s Fellowship of Fennin
	(297, 7366, 'Standard of Fennin'), -- Apprentice''s Fellowship of Fennin
	(298, 7366, 'Standard of Fennin'), -- Neophyte''s Fellowship of Fennin
	(299, 7366, 'Standard of Fennin'), -- Journeyman''s Fellowship of Fennin
	(300, 7366, 'Standard of Fennin'), -- Adept''s Fellowship of Fennin
	(301, 7366, 'Standard of Fennin'), -- Expert''s Fellowship of Fennin
	(302, 7366, 'Standard of Fennin'), -- Specialist''s Fellowship of Fennin
	(303, 7366, 'Standard of Fennin'), -- Disciple''s Fellowship of Fennin
	(304, 7366, 'Standard of Fennin'), -- Master''s Fellowship of Fennin
	(305, 7366, 'Standard of Fennin'), -- Grandmaster''s Fellowship of Fennin
	(306, 7367, 'Standard of E''ci'), -- Initiate''s Fellowship of E''ci
	(307, 7367, 'Standard of E''ci'), -- Apprentice''s Fellowship of E''ci
	(308, 7367, 'Standard of E''ci'), -- Neophyte''s Fellowship of E''ci
	(309, 7367, 'Standard of E''ci'), -- Journeyman''s Fellowship of E''ci
	(310, 7367, 'Standard of E''ci'), -- Adept''s Fellowship of E''ci
	(311, 7367, 'Standard of E''ci'), -- Expert''s Fellowship of E''ci
	(312, 7367, 'Standard of E''ci'), -- Specialist''s Fellowship of E''ci
	(313, 7367, 'Standard of E''ci'), -- Disciple''s Fellowship of E''ci
	(314, 7367, 'Standard of E''ci'), -- Master''s Fellowship of E''ci
	(315, 7367, 'Standard of E''ci'), -- Grandmaster''s Fellowship of E''ci
	(316, 7369, 'Standard of Saryrn'), -- Initiate''s Fellowship of Saryn
	(317, 7369, 'Standard of Saryrn'), -- Apprentice''s Fellowship of Saryn
	(318, 7369, 'Standard of Saryrn'), -- Neophyte''s Fellowship of Saryn
	(319, 7369, 'Standard of Saryrn'), -- Journeyman''s Fellowship of Saryn
	(320, 7369, 'Standard of Saryrn'), -- Adept''s Fellowship of Saryn
	(321, 7369, 'Standard of Saryrn'), -- Expert''s Fellowship of Saryn
	(322, 7369, 'Standard of Saryrn'), -- Specialist''s Fellowship of Saryn
	(323, 7369, 'Standard of Saryrn'), -- Disciple''s Fellowship of Saryn
	(324, 7369, 'Standard of Saryrn'), -- Master''s Fellowship of Saryn
	(325, 7369, 'Standard of Saryrn'), -- Grandmaster''s Fellowship of Saryn
	(326, 7370, 'Standard of Bertoxxulous'), -- Initiate''s Fellowship of Bertoxxulous
	(327, 7370, 'Standard of Bertoxxulous'), -- Apprentice''s Fellowship of Bertoxxulous
	(328, 7370, 'Standard of Bertoxxulous'), -- Neophyte''s Fellowship of Bertoxxulous
	(329, 7370, 'Standard of Bertoxxulous'), -- Journeyman''s Fellowship of Bertoxxulous
	(330, 7370, 'Standard of Bertoxxulous'), -- Adept''s Fellowship of Bertoxxulous
	(331, 7370, 'Standard of Bertoxxulous'), -- Expert''s Fellowship of Bertoxxulous
	(332, 7370, 'Standard of Bertoxxulous'), -- Specialist''s Fellowship of Bertoxxulous
	(333, 7370, 'Standard of Bertoxxulous'), -- Disciple''s Fellowship of Bertoxxulous
	(334, 7370, 'Standard of Bertoxxulous'), -- Master''s Fellowship of Bertoxxulous
	(335, 7370, 'Standard of Bertoxxulous'), -- Grandmaster''s Fellowship of Bertoxxulous
	(336, 7371, 'Standard of Mistmoore'), -- Initiate''s Fellowship of Mistmoore
	(337, 7371, 'Standard of Mistmoore'), -- Apprentice''s Fellowship of Mistmoore
	(338, 7371, 'Standard of Mistmoore'), -- Neophyte''s Fellowship of Mistmoore
	(339, 7371, 'Standard of Mistmoore'), -- Journeyman''s Fellowship of Mistmoore
	(340, 7371, 'Standard of Mistmoore'), -- Adept''s Fellowship of Mistmoore
	(341, 7371, 'Standard of Mistmoore'), -- Expert''s Fellowship of Mistmoore
	(342, 7371, 'Standard of Mistmoore'), -- Specialist''s Fellowship of Mistmoore
	(343, 7371, 'Standard of Mistmoore'), -- Disciple''s Fellowship of Mistmoore
	(344, 7371, 'Standard of Mistmoore'), -- Master''s Fellowship of Mistmoore
	(345, 7371, 'Standard of Mistmoore'), -- Grandmaster''s Fellowship of Mistmoore
	(346, 7372, 'Standard of the Barbarian'), -- Fellowship of the Barbarian
	(347, 7373, 'Standard of the Dark Elf'), -- Fellowship of the Dark Elf
	(348, 7374, 'Standard of the Dwarf'), -- Fellowship of the Dwarf
	(349, 7375, 'Standard of the Erudite'), -- Fellowship of the Erudite
	(350, 7376, 'Standard of the Gnome'), -- Fellowship of the Gnome
	(351, 7377, 'Standard of the Half Elf'), -- Fellowship of the Half-Elf
	(352, 7378, 'Standard of the Halfling'), -- Fellowship of the Halfling
	(353, 7379, 'Standard of the High Elf'), -- Fellowship of the High Elf
	(354, 7380, 'Standard of the Human'), -- Fellowship of the Human
	(355, 7381, 'Standard of the Iksar'), -- Fellowship of the Iksar
	(356, 7382, 'Standard of the Ogre'), -- Fellowship of the Ogre
	(357, 7383, 'Standard of the Troll'), -- Fellowship of the Troll
	(358, 7384, 'Standard of the Vah Shir'), -- Fellowship of the Vah Shir
	(359, 7385, 'Standard of the Wood Elf'), -- Fellowship of the Wood Elf
	(360, 7386, 'Standard of the Guktan'), -- Fellowship of the Guktan
	(361, 7387, 'Standard of the Drakkin'), -- Fellowship of the Drakkin
	(362, 7388, 'Standard of the Earthen Elemental'), -- Fellowship of the Earthern Elemental
	(363, 7389, 'Standard of the Aery Elemental'), -- Fellowship of the Aery Elemental
	(364, 7390, 'Standard of the Fiery Elemental'), -- Fellowship of the Fiery Elemental
	(365, 7391, 'Standard of the Aqueous Elemental'), -- Fellowship of the Aqueous Elemental
	(366, 7392, 'Standard of the Spirit Wolf'), -- Fellowship of the Spirtwolf
	(367, 7393, 'Standard of the Werewolf'), -- Fellowship of the Werewolf
	(368, 7394, 'Standard of the Evil Eye'), -- Fellowship of the Evil Eye
	(369, 7395, 'Standard of the Imp'), -- Fellowship of the Imp
	(370, 7396, 'Standard of the Froglok'), -- Fellowship of the Froglok
	(371, 7397, 'Standard of the Scarecrow'), -- Fellowship of the Scarecrow
	(372, 7398, 'Standard of the Skeleton'), -- Fellowship of the Skeleton
	(373, 7399, 'Standard of the Drybone Skeleton'), -- Fellowship of the Drybone Skeleton
	(374, 7601, 'Standard of the Frostbone Skeleton'), -- Fellowship of the Frostbone Skeleton
	(375, 7602, 'Standard of the Orc'), -- Fellowship of the Orc
	(376, 7603, 'Standard of the Goblin'), -- Fellowship of the Goblin
	(377, 7604, 'Standard of the Sporali'), -- Fellowship of the Sporali
	(378, 7605, 'Standard of the Fairy'), -- Fellowship of the Fairy
	(379, 7606, 'Standard of the Scaled Wolf'), -- Fellowship of the Scaled Wolf
	(380, 7607, 'Standard of Health'), -- Initiate''s Fellowship of Health
	(381, 7607, 'Standard of Health'), -- Apprentice''s Fellowship of Health
	(382, 7607, 'Standard of Health'), -- Neophyte''s Fellowship of Health
	(383, 7607, 'Standard of Health'), -- Journeyman''s Fellowship of Health
	(384, 7607, 'Standard of Health'), -- Adept''s Fellowship of Health
	(385, 7607, 'Standard of Health'), -- Expert''s Fellowship of Health
	(386, 7607, 'Standard of Health'), -- Specialist''s Fellowship of Health
	(387, 7607, 'Standard of Health'), -- Disciple''s Fellowship of Health
	(388, 7607, 'Standard of Health'), -- Master''s Fellowship of Health
	(389, 7607, 'Standard of Health'), -- Grandmaster''s Fellowship of Health
	(390, 7608, 'Standard of Health Regeneration'), -- Initiate''s Fellowship of Replenishment
	(391, 7608, 'Standard of Health Regeneration'), -- Apprentice''s Fellowship of Replenishment
	(392, 7608, 'Standard of Health Regeneration'), -- Neophyte''s Fellowship of Replenishment
	(393, 7608, 'Standard of Health Regeneration'), -- Journeyman''s Fellowship of Replenishment
	(394, 7608, 'Standard of Health Regeneration'), -- Adept''s Fellowship of Replenishment
	(395, 7608, 'Standard of Health Regeneration'), -- Expert''s Fellowship of Replenishment
	(396, 7608, 'Standard of Health Regeneration'), -- Specialist''s Fellowship of Replenishment
	(397, 7608, 'Standard of Health Regeneration'), -- Disciple''s Fellowship of Replenishment
	(398, 7608, 'Standard of Health Regeneration'), -- Master''s Fellowship of Replenishment
	(399, 7608, 'Standard of Health Regeneration'), -- Grandmaster''s Fellowship of Replenishment
	(400, 7609, 'Standard of Mana'), -- Initiate''s Fellowship of Mana
	(401, 7609, 'Standard of Mana'), -- Apprentice''s Fellowship of Mana
	(402, 7609, 'Standard of Mana'), -- Neophyte''s Fellowship of Mana
	(403, 7609, 'Standard of Mana'), -- Journeyman''s Fellowship of Mana
	(404, 7609, 'Standard of Mana'), -- Adept''s Fellowship of Mana
	(405, 7609, 'Standard of Mana'), -- Expert''s Fellowship of Mana
	(406, 7609, 'Standard of Mana'), -- Specialist''s Fellowship of Mana
	(407, 7609, 'Standard of Mana'), -- Disciple''s Fellowship of Mana
	(408, 7609, 'Standard of Mana'), -- Master''s Fellowship of Mana
	(409, 7609, 'Standard of Mana'), -- Grandmaster''s Fellowship of Mana
	(410, 7610, 'Standard of Mana Regeneration'), -- Initiate''s Fellowship of Clarity
	(411, 7610, 'Standard of Mana Regeneration'), -- Apprentice''s Fellowship of Clarity
	(412, 7610, 'Standard of Mana Regeneration'), -- Neophyte''s Fellowship of Clarity
	(413, 7610, 'Standard of Mana Regeneration'), -- Journeyman''s Fellowship of Clarity
	(414, 7610, 'Standard of Mana Regeneration'), -- Adept''s Fellowship of Clarity
	(415, 7610, 'Standard of Mana Regeneration'), -- Expert''s Fellowship of Clarity
	(416, 7610, 'Standard of Mana Regeneration'), -- Specialist''s Fellowship of Clarity
	(417, 7610, 'Standard of Mana Regeneration'), -- Disciple''s Fellowship of Clarity
	(418, 7610, 'Standard of Mana Regeneration'), -- Master''s Fellowship of Clarity
	(419, 7610, 'Standard of Mana Regeneration'), -- Grandmaster''s Fellowship of Clarity
	(420, 7611, 'Standard of Endurance'), -- Initiate''s Fellowship of Endurance
	(421, 7611, 'Standard of Endurance'), -- Apprentice''s Fellowship of Endurance
	(422, 7611, 'Standard of Endurance'), -- Neophyte''s Fellowship of Endurance
	(423, 7611, 'Standard of Endurance'), -- Journeyman''s Fellowship of Endurance
	(424, 7611, 'Standard of Endurance'), -- Adept''s Fellowship of Endurance
	(425, 7611, 'Standard of Endurance'), -- Expert''s Fellowship of Endurance
	(426, 7611, 'Standard of Endurance'), -- Specialist''s Fellowship of Endurance
	(427, 7611, 'Standard of Endurance'), -- Disciple''s Fellowship of Endurance
	(428, 7611, 'Standard of Endurance'), -- Master''s Fellowship of Endurance
	(429, 7611, 'Standard of Endurance'), -- Grandmaster''s Fellowship of Endurance
	(430, 7612, 'Standard of Endurance Regeneration'), -- Initiate''s Fellowship of Vigor
	(431, 7612, 'Standard of Endurance Regeneration'), -- Apprentice''s Fellowship of Vigor
	(432, 7612, 'Standard of Endurance Regeneration'), -- Neophyte''s Fellowship of Vigor
	(433, 7612, 'Standard of Endurance Regeneration'), -- Journeyman''s Fellowship of Vigor
	(434, 7612, 'Standard of Endurance Regeneration'), -- Adept''s Fellowship of Vigor
	(435, 7612, 'Standard of Endurance Regeneration'), -- Expert''s Fellowship of Vigor
	(436, 7612, 'Standard of Endurance Regeneration'), -- Specialist''s Fellowship of Vigor
	(437, 7612, 'Standard of Endurance Regeneration'), -- Disciple''s Fellowship of Vigor
	(438, 7612, 'Standard of Endurance Regeneration'), -- Master''s Fellowship of Vigor
	(439, 7612, 'Standard of Endurance Regeneration'), -- Grandmaster''s Fellowship of Vigor
	(440, 7613, 'Standard of Celerity'), -- Initiate''s Fellowship of Celerity
	(441, 7613, 'Standard of Celerity'), -- Apprentice''s Fellowship of Celerity
	(442, 7613, 'Standard of Celerity'), -- Neophyte''s Fellowship of Celerity
	(443, 7613, 'Standard of Celerity'), -- Journeyman''s Fellowship of Celerity
	(444, 7613, 'Standard of Celerity'), -- Adept''s Fellowship of Celerity
	(445, 7613, 'Standard of Celerity'), -- Expert''s Fellowship of Celerity
	(446, 7613, 'Standard of Celerity'), -- Specialist''s Fellowship of Celerity
	(447, 7613, 'Standard of Celerity'), -- Disciple''s Fellowship of Celerity
	(448, 7613, 'Standard of Celerity'), -- Master''s Fellowship of Celerity
	(449, 7613, 'Standard of Celerity'), -- Grandmaster''s Fellowship of Celerity
	(450, 7614, 'Standard of Vengeance'), -- Initiate''s Fellowship of Vengeance
	(451, 7614, 'Standard of Vengeance'), -- Apprentice''s Fellowship of Vengeance
	(452, 7614, 'Standard of Vengeance'), -- Neophyte''s Fellowship of Vengeance
	(453, 7614, 'Standard of Vengeance'), -- Journeyman''s Fellowship of Vengeance
	(454, 7614, 'Standard of Vengeance'), -- Adept''s Fellowship of Vengeance
	(455, 7614, 'Standard of Vengeance'), -- Expert''s Fellowship of Vengeance
	(456, 7614, 'Standard of Vengeance'), -- Specialist''s Fellowship of Vengeance
	(457, 7614, 'Standard of Vengeance'), -- Disciple''s Fellowship of Vengeance
	(458, 7614, 'Standard of Vengeance'), -- Master''s Fellowship of Vengeance
	(459, 7614, 'Standard of Vengeance'), -- Grandmaster''s Fellowship of Vengeance
	(460, 7615, 'Standard of Spikes'), -- Initiate''s Fellowship of Skinspikes
	(461, 7615, 'Standard of Spikes'), -- Apprentice''s Fellowship of Skinspikes
	(462, 7615, 'Standard of Spikes'), -- Neophyte''s Fellowship of Skinspikes
	(463, 7615, 'Standard of Spikes'), -- Journeyman''s Fellowship of Skinspikes
)SQL"
			+ R"SQL(	(464, 7615, 'Standard of Spikes'), -- Adept''s Fellowship of Skinspikes
	(465, 7615, 'Standard of Spikes'), -- Expert''s Fellowship of Skinspikes
	(466, 7615, 'Standard of Spikes'), -- Specialist''s Fellowship of Skinspikes
	(467, 7615, 'Standard of Spikes'), -- Disciple''s Fellowship of Skinspikes
	(468, 7615, 'Standard of Spikes'), -- Master''s Fellowship of Skinspikes
	(469, 7615, 'Standard of Spikes'), -- Grandmaster''s Fellowship of Skinspikes
	(470, 7616, 'Standard of Faerune'), -- Fellowship of Faerune
	(471, 7617, 'Standard of the Dead Man'); -- Fellowship of the Dead Man

UPDATE `fellowship_camp_types` camp
INNER JOIN `tmp_fellowship_camp_aura_spells` aura
	ON aura.`camp_type_id` = camp.`id`
SET
	camp.`aura_spell_id` = aura.`aura_spell_id`,
	camp.`aura_npc_type_id` = @fellowship_camp_aura_npc_type_id
WHERE camp.`is_empowered` = 1;

DELETE aura_rows
FROM `auras` aura_rows
INNER JOIN `tmp_fellowship_camp_aura_spells` aura
	ON aura_rows.`spell_id` = aura.`aura_spell_id`
	OR aura_rows.`type` = aura.`aura_spell_id`
WHERE aura_rows.`name` LIKE 'Fellowship %';

DROP TEMPORARY TABLE IF EXISTS `tmp_fellowship_camp_aura_spells`;

COMMIT;


-- Sane level gates for tiered fellowship camps.
-- The server enforces min_level on aura application and min_average_level on camp creation.
-- Spell focus camps carry explicit effect-level text and start at level 20.
-- Other tiered camps start at level 1 for Initiate and scale upward by tier.
-- Non-tiered camps, including Fellowship of Honor and illusion camps, are left unchanged.

UPDATE `fellowship_camp_types`
SET
	`min_level` = CASE
		WHEN `category` = 2 AND `name` LIKE 'Initiate''s Fellowship of %' THEN 20
		WHEN `category` = 2 AND `name` LIKE 'Apprentice''s Fellowship of %' THEN 40
		WHEN `category` = 2 AND `name` LIKE 'Neophyte''s Fellowship of %' THEN 60
		WHEN `category` = 2 AND `name` LIKE 'Journeyman''s Fellowship of %' THEN 65
		WHEN `category` = 2 AND `name` LIKE 'Adept''s Fellowship of %' THEN 70
		WHEN `category` = 2 AND `name` LIKE 'Expert''s Fellowship of %' THEN 75
		WHEN `name` LIKE 'Initiate''s Fellowship of %' THEN 1
		WHEN `name` LIKE 'Apprentice''s Fellowship of %' THEN 20
		WHEN `name` LIKE 'Neophyte''s Fellowship of %' THEN 40
		WHEN `name` LIKE 'Journeyman''s Fellowship of %' THEN 60
		WHEN `name` LIKE 'Adept''s Fellowship of %' THEN 65
		WHEN `name` LIKE 'Expert''s Fellowship of %' THEN 70
		WHEN `name` LIKE 'Specialist''s Fellowship of %' THEN 75
		WHEN `name` LIKE 'Disciple''s Fellowship of %' THEN 80
		WHEN `name` LIKE 'Master''s Fellowship of %' THEN 85
		WHEN `name` LIKE 'Grandmaster''s Fellowship of %' THEN 90
		ELSE `min_level`
	END,
	`min_average_level` = CASE
		WHEN `category` = 2 AND `name` LIKE 'Initiate''s Fellowship of %' THEN 20
		WHEN `category` = 2 AND `name` LIKE 'Apprentice''s Fellowship of %' THEN 40
		WHEN `category` = 2 AND `name` LIKE 'Neophyte''s Fellowship of %' THEN 60
		WHEN `category` = 2 AND `name` LIKE 'Journeyman''s Fellowship of %' THEN 65
		WHEN `category` = 2 AND `name` LIKE 'Adept''s Fellowship of %' THEN 70
		WHEN `category` = 2 AND `name` LIKE 'Expert''s Fellowship of %' THEN 75
		WHEN `name` LIKE 'Initiate''s Fellowship of %' THEN 1
		WHEN `name` LIKE 'Apprentice''s Fellowship of %' THEN 20
		WHEN `name` LIKE 'Neophyte''s Fellowship of %' THEN 40
		WHEN `name` LIKE 'Journeyman''s Fellowship of %' THEN 60
		WHEN `name` LIKE 'Adept''s Fellowship of %' THEN 65
		WHEN `name` LIKE 'Expert''s Fellowship of %' THEN 70
		WHEN `name` LIKE 'Specialist''s Fellowship of %' THEN 75
		WHEN `name` LIKE 'Disciple''s Fellowship of %' THEN 80
		WHEN `name` LIKE 'Master''s Fellowship of %' THEN 85
		WHEN `name` LIKE 'Grandmaster''s Fellowship of %' THEN 90
		ELSE `min_average_level`
	END
WHERE `name` LIKE 'Initiate''s Fellowship of %'
	OR `name` LIKE 'Apprentice''s Fellowship of %'
	OR `name` LIKE 'Neophyte''s Fellowship of %'
	OR `name` LIKE 'Journeyman''s Fellowship of %'
	OR `name` LIKE 'Adept''s Fellowship of %'
	OR `name` LIKE 'Expert''s Fellowship of %'
	OR `name` LIKE 'Specialist''s Fellowship of %'
	OR `name` LIKE 'Disciple''s Fellowship of %'
	OR `name` LIKE 'Master''s Fellowship of %'
	OR `name` LIKE 'Grandmaster''s Fellowship of %';
)SQL";

inline const std::string FellowshipCampAuraSpellsSql = R"SQL(

-- Reseed unique Fellowship camp aura spells from the current production spell rows.
--
-- Intended flow:
--   1. Restore a clean production spells_new table.
--   2. Ensure Fellowship camp catalog/runtime data exists.
--   3. Run this file.
--
-- Every empowered camp gets a dedicated generated spell id starting at 42700,
-- preserving the current source spell effects while avoiding shared source rows.

START TRANSACTION;

-- Preflight: 42700-43169 is reserved for generated Fellowship camp aura spells.
DROP TEMPORARY TABLE IF EXISTS `tmp_fellowship_spell_seed_conflict_guard`;
CREATE TEMPORARY TABLE `tmp_fellowship_spell_seed_conflict_guard` (`id` int NOT NULL PRIMARY KEY) ENGINE=Memory;

INSERT INTO `tmp_fellowship_spell_seed_conflict_guard` (`id`)
SELECT 1
FROM `spells_new`
WHERE `id` BETWEEN 42700 AND 43169
	AND `name` NOT LIKE '%Fellowship%'
LIMIT 1;
INSERT INTO `tmp_fellowship_spell_seed_conflict_guard` (`id`)
SELECT 1
FROM `spells_new`
WHERE `id` BETWEEN 42700 AND 43169
	AND `name` NOT LIKE '%Fellowship%'
LIMIT 1;

DELETE FROM `tmp_fellowship_spell_seed_conflict_guard`;
INSERT INTO `tmp_fellowship_spell_seed_conflict_guard` (`id`)
SELECT 1
FROM `fellowship_camp_types`
WHERE `is_empowered` = 1
	AND `aura_spell_id` = 0
LIMIT 1;
INSERT INTO `tmp_fellowship_spell_seed_conflict_guard` (`id`)
SELECT 1
FROM `fellowship_camp_types`
WHERE `is_empowered` = 1
	AND `aura_spell_id` = 0
LIMIT 1;

DROP TEMPORARY TABLE IF EXISTS `tmp_fellowship_spell_seed_conflict_guard`;


DROP TEMPORARY TABLE IF EXISTS `tmp_fellowship_camp_spell_reseed`;
CREATE TEMPORARY TABLE `tmp_fellowship_camp_spell_reseed` (
	`remap_id` int unsigned NOT NULL AUTO_INCREMENT,
	`camp_type_id` int NOT NULL,
	`source_spell_id` int NOT NULL,
	`new_spell_id` int NOT NULL DEFAULT 0,
	`spell_name` varchar(64) NOT NULL,
	PRIMARY KEY (`remap_id`),
	UNIQUE KEY `camp_type_id` (`camp_type_id`),
	KEY `source_spell_id` (`source_spell_id`)
) ENGINE=Memory;

INSERT INTO `tmp_fellowship_camp_spell_reseed` (`camp_type_id`, `source_spell_id`, `spell_name`)
SELECT
	camp.`id`,
	camp.`aura_spell_id`,
	camp.`name`
FROM `fellowship_camp_types` camp
INNER JOIN `spells_new` source_spell
	ON source_spell.`id` = camp.`aura_spell_id`
WHERE camp.`is_empowered` = 1
	AND camp.`aura_spell_id` > 0
ORDER BY camp.`id`;

UPDATE `tmp_fellowship_camp_spell_reseed`
SET `new_spell_id` = 42699 + `remap_id`;

ALTER TABLE `tmp_fellowship_camp_spell_reseed`
	ADD UNIQUE KEY `new_spell_id` (`new_spell_id`);

DROP TEMPORARY TABLE IF EXISTS `tmp_fellowship_camp_reseed_spells_new`;
CREATE TEMPORARY TABLE `tmp_fellowship_camp_reseed_spells_new` AS
SELECT
	remap.`remap_id`,
	source_spell.*
FROM `tmp_fellowship_camp_spell_reseed` remap
INNER JOIN `spells_new` source_spell
	ON source_spell.`id` = remap.`source_spell_id`;

UPDATE `tmp_fellowship_camp_reseed_spells_new` spell
INNER JOIN `tmp_fellowship_camp_spell_reseed` remap
	ON remap.`remap_id` = spell.`remap_id`
SET
	spell.`id` = remap.`new_spell_id`,
	spell.`name` = remap.`spell_name`,
	spell.`player_1` = 'PLAYER_1',
	spell.`teleport_zone` = '',
	spell.`you_cast` = '',
	spell.`other_casts` = '',
	spell.`cast_on_you` = '',
	spell.`cast_on_other` = '',
	spell.`spell_fades` = '',
	spell.`buffdurationformula` = 3,
	spell.`buffduration` = 10,
	spell.`short_buff_box` = 1,
	spell.`targettype` = 5,
	spell.`goodEffect` = 1,
	spell.`CastingAnim` = 0,
	spell.`TargetAnim` = 0,
	spell.`TravelType` = 0,
	spell.`spellanim` = 0,
	spell.`formula1` = IF(spell.`effectid1` <> 254, 100, spell.`formula1`),
	spell.`formula2` = IF(spell.`effectid2` <> 254, 100, spell.`formula2`),
	spell.`formula3` = IF(spell.`effectid3` <> 254, 100, spell.`formula3`),
	spell.`formula4` = IF(spell.`effectid4` <> 254, 100, spell.`formula4`),
	spell.`formula5` = IF(spell.`effectid5` <> 254, 100, spell.`formula5`),
	spell.`formula6` = IF(spell.`effectid6` <> 254, 100, spell.`formula6`),
	spell.`formula7` = IF(spell.`effectid7` <> 254, 100, spell.`formula7`),
	spell.`formula8` = IF(spell.`effectid8` <> 254, 100, spell.`formula8`),
	spell.`formula9` = IF(spell.`effectid9` <> 254, 100, spell.`formula9`),
	spell.`formula10` = IF(spell.`effectid10` <> 254, 100, spell.`formula10`),
	spell.`formula11` = IF(spell.`effectid11` <> 254, 100, spell.`formula11`),
	spell.`formula12` = IF(spell.`effectid12` <> 254, 100, spell.`formula12`),
	spell.`effect_base_value1` = IF(spell.`effectid1` <> 254 AND spell.`effect_base_value1` = 0 AND spell.`max1` <> 0, spell.`max1`, spell.`effect_base_value1`),
	spell.`effect_base_value2` = IF(spell.`effectid2` <> 254 AND spell.`effect_base_value2` = 0 AND spell.`max2` <> 0, spell.`max2`, spell.`effect_base_value2`),
	spell.`effect_base_value3` = IF(spell.`effectid3` <> 254 AND spell.`effect_base_value3` = 0 AND spell.`max3` <> 0, spell.`max3`, spell.`effect_base_value3`),
	spell.`effect_base_value4` = IF(spell.`effectid4` <> 254 AND spell.`effect_base_value4` = 0 AND spell.`max4` <> 0, spell.`max4`, spell.`effect_base_value4`),
	spell.`effect_base_value5` = IF(spell.`effectid5` <> 254 AND spell.`effect_base_value5` = 0 AND spell.`max5` <> 0, spell.`max5`, spell.`effect_base_value5`),
	spell.`effect_base_value6` = IF(spell.`effectid6` <> 254 AND spell.`effect_base_value6` = 0 AND spell.`max6` <> 0, spell.`max6`, spell.`effect_base_value6`),
	spell.`effect_base_value7` = IF(spell.`effectid7` <> 254 AND spell.`effect_base_value7` = 0 AND spell.`max7` <> 0, spell.`max7`, spell.`effect_base_value7`),
	spell.`effect_base_value8` = IF(spell.`effectid8` <> 254 AND spell.`effect_base_value8` = 0 AND spell.`max8` <> 0, spell.`max8`, spell.`effect_base_value8`),
	spell.`effect_base_value9` = IF(spell.`effectid9` <> 254 AND spell.`effect_base_value9` = 0 AND spell.`max9` <> 0, spell.`max9`, spell.`effect_base_value9`),
	spell.`effect_base_value10` = IF(spell.`effectid10` <> 254 AND spell.`effect_base_value10` = 0 AND spell.`max10` <> 0, spell.`max10`, spell.`effect_base_value10`),
	spell.`effect_base_value11` = IF(spell.`effectid11` <> 254 AND spell.`effect_base_value11` = 0 AND spell.`max11` <> 0, spell.`max11`, spell.`effect_base_value11`),
	spell.`effect_base_value12` = IF(spell.`effectid12` <> 254 AND spell.`effect_base_value12` = 0 AND spell.`max12` <> 0, spell.`max12`, spell.`effect_base_value12`);

DROP TEMPORARY TABLE IF EXISTS `tmp_fellowship_health_camp_spell_values`;
CREATE TEMPORARY TABLE `tmp_fellowship_health_camp_spell_values` AS
	SELECT
		spell.`id` AS `spell_id`,
		COALESCE(
			CASE WHEN spell.`effectid12` = 69 THEN NULLIF(spell.`effect_base_value12`, 0) END,
			CASE WHEN spell.`effectid12` = 69 THEN NULLIF(spell.`max12`, 0) END,
			CASE WHEN spell.`effectid3` = 69 THEN NULLIF(spell.`effect_base_value3`, 0) END,
			CASE WHEN spell.`effectid3` = 69 THEN NULLIF(spell.`max3`, 0) END,
			CASE WHEN spell.`effectid2` = 69 THEN NULLIF(spell.`effect_base_value2`, 0) END,
			CASE WHEN spell.`effectid2` = 69 THEN NULLIF(spell.`max2`, 0) END,
			CASE WHEN spell.`effectid1` = 69 THEN NULLIF(spell.`effect_base_value1`, 0) END,
			CASE WHEN spell.`effectid1` = 69 THEN NULLIF(spell.`max1`, 0) END,
			0
		) AS `hp_value`
	FROM `tmp_fellowship_camp_reseed_spells_new` spell
	WHERE spell.`name` LIKE '%Fellowship of Health';

UPDATE `tmp_fellowship_camp_reseed_spells_new` spell
INNER JOIN `tmp_fellowship_health_camp_spell_values` health_spell
	ON health_spell.`spell_id` = spell.`id`
SET
	spell.`effectid1` = 254,
	spell.`effect_base_value1` = 0,
	spell.`effect_limit_value1` = 0,
	spell.`max1` = 0,
	spell.`formula1` = 100,
	spell.`effectid2` = 69,
	spell.`effect_base_value2` = health_spell.`hp_value`,
	spell.`effect_limit_value2` = 0,
	spell.`max2` = health_spell.`hp_value`,
	spell.`formula2` = 100,
	spell.`effectid3` = 254,
	spell.`effect_base_value3` = 0,
	spell.`effect_limit_value3` = 0,
	spell.`max3` = 0,
	spell.`formula3` = 100,
	spell.`effectid4` = 254,
	spell.`effect_base_value4` = 0,
	spell.`effect_limit_value4` = 0,
	spell.`max4` = 0,
	spell.`formula4` = 100,
	spell.`effectid5` = 254,
	spell.`effect_base_value5` = 0,
	spell.`effect_limit_value5` = 0,
	spell.`max5` = 0,
	spell.`formula5` = 100,
	spell.`effectid6` = 254,
	spell.`effect_base_value6` = 0,
	spell.`effect_limit_value6` = 0,
	spell.`max6` = 0,
	spell.`formula6` = 100,
	spell.`effectid7` = 254,
	spell.`effect_base_value7` = 0,
	spell.`effect_limit_value7` = 0,
	spell.`max7` = 0,
	spell.`formula7` = 100,
	spell.`effectid8` = 254,
	spell.`effect_base_value8` = 0,
	spell.`effect_limit_value8` = 0,
	spell.`max8` = 0,
	spell.`formula8` = 100,
	spell.`effectid9` = 254,
	spell.`effect_base_value9` = 0,
	spell.`effect_limit_value9` = 0,
	spell.`max9` = 0,
	spell.`formula9` = 100,
	spell.`effectid10` = 254,
	spell.`effect_base_value10` = 0,
	spell.`effect_limit_value10` = 0,
	spell.`max10` = 0,
	spell.`formula10` = 100,
	spell.`effectid11` = 254,
	spell.`effect_base_value11` = 0,
	spell.`effect_limit_value11` = 0,
	spell.`max11` = 0,
	spell.`formula11` = 100,
	spell.`effectid12` = 254,
	spell.`effect_base_value12` = 0,
	spell.`effect_limit_value12` = 0,
	spell.`max12` = 0,
	spell.`formula12` = 100
WHERE health_spell.`hp_value` > 0;

DELETE spell
FROM `spells_new` spell
INNER JOIN `tmp_fellowship_camp_spell_reseed` remap
	ON remap.`new_spell_id` = spell.`id`
WHERE spell.`name` LIKE '%Fellowship%';

ALTER TABLE `tmp_fellowship_camp_reseed_spells_new`
	DROP COLUMN `remap_id`;

INSERT INTO `spells_new`
SELECT *
FROM `tmp_fellowship_camp_reseed_spells_new`;

UPDATE `fellowship_camp_types` camp
INNER JOIN `tmp_fellowship_camp_spell_reseed` remap
	ON remap.`camp_type_id` = camp.`id`
SET camp.`aura_spell_id` = remap.`new_spell_id`
WHERE camp.`is_empowered` = 1;

DELETE aura_rows
FROM `auras` aura_rows
INNER JOIN `tmp_fellowship_camp_spell_reseed` remap
	ON aura_rows.`spell_id` = remap.`new_spell_id`
	OR aura_rows.`type` = remap.`new_spell_id`
WHERE aura_rows.`name` LIKE 'Fellowship %';

DROP TEMPORARY TABLE IF EXISTS `tmp_fellowship_health_camp_spell_values`;
DROP TEMPORARY TABLE IF EXISTS `tmp_fellowship_camp_reseed_spells_new`;
DROP TEMPORARY TABLE IF EXISTS `tmp_fellowship_camp_spell_reseed`;

COMMIT;
)SQL";
