#ifndef EQEMU_GUILD_BANNER_VENDORS_H
#define EQEMU_GUILD_BANNER_VENDORS_H

#include <string>

namespace GuildBannerVendorMigration {

// PEQ places both flaggers next to the Fellowship vendors in Plane of Knowledge.
// The archived spawn listings display Y/X/Z. The SQL uses X/Y/Z.
inline const std::string VendorLocations = R"SQL(
    SELECT 202398 AS id, 'Sephorra_the_Flagger' AS name, 75.0 AS x, 422.0 AS y
    UNION ALL SELECT 202399, 'Rhondda_the_Flagger', 86.0, 417.0
)SQL";

inline const std::string MissingVendors = "FROM (" + VendorLocations + R"SQL() vendor
WHERE EXISTS (SELECT 1 FROM zone WHERE short_name = 'poknowledge' AND version = 0)
  AND NOT EXISTS (
    SELECT 1 FROM npc_types npc
    WHERE npc.id = vendor.id OR npc.name = vendor.name OR npc.merchant_id = vendor.id
  )
)SQL";

inline const std::string MissingSpawns = "FROM (" + VendorLocations + R"SQL() vendor
JOIN npc_types npc ON npc.id = (
    SELECT MIN(id) FROM npc_types WHERE name = vendor.name AND merchant_id = vendor.id AND class = 41
)
WHERE EXISTS (SELECT 1 FROM zone WHERE short_name = 'poknowledge' AND version = 0)
  AND NOT EXISTS (
    SELECT 1 FROM spawnentry entry
    JOIN spawn2 spawn ON spawn.spawngroupID = entry.spawngroupID
    WHERE entry.npcID = npc.id AND spawn.zone = 'poknowledge' AND spawn.version IN (-1, 0)
  )
  AND NOT EXISTS (
    SELECT 1 FROM spawngroup grp
    JOIN spawnentry entry ON entry.spawngroupID = grp.id
    WHERE grp.name = CONCAT('poknowledge_', vendor.name) AND entry.npcID <> npc.id
  )
  AND NOT EXISTS (
    SELECT 1 FROM spawngroup grp
    JOIN spawn2 spawn ON spawn.spawngroupID = grp.id
    WHERE grp.name = CONCAT('poknowledge_', vendor.name)
  )
)SQL";

inline const std::string MissingStock = R"SQL(
FROM (
    SELECT 202398 AS merchant_id, items.id AS item_id
    FROM guild_banner_types JOIN items ON items.id = guild_banner_types.dye_item_id
    WHERE items.Name LIKE 'Banner Dye Kit:%'
    UNION
    SELECT 202399, items.id
    FROM guild_banner_types JOIN items ON items.id = guild_banner_types.material_item_id
    WHERE items.Name LIKE 'Banner Material Kit:%'
    UNION
    SELECT 202399, id FROM items
    WHERE id IN (32295, 32296, 32297, 32298, 32299, 32589, 32590)
      AND Name LIKE 'Banner Exchange Insignia:%'
    UNION
    SELECT 345004, id FROM items
    WHERE id = 88737 AND Name = 'Splinter from a Guild Standard'
      AND EXISTS (SELECT 1 FROM npc_types WHERE name = 'Zeflmin_Werlikanin' AND merchant_id = 345004)
) stock
WHERE NOT EXISTS (
    SELECT 1 FROM merchantlist existing WHERE existing.merchantid = stock.merchant_id AND existing.item = stock.item_id
)
AND NOT EXISTS (
    SELECT 1 FROM npc_types npc WHERE npc.merchant_id = stock.merchant_id
      AND npc.name <> CASE stock.merchant_id
          WHEN 202398 THEN 'Sephorra_the_Flagger'
          WHEN 202399 THEN 'Rhondda_the_Flagger'
          ELSE 'Zeflmin_Werlikanin'
      END
)
)SQL";

// Existing stock and custom filters are kept. Remove only the stock Splinter's out-of-era flag,
// which was used while the Guild Hall had no banner destination.
inline const std::string OutOfEraSplinter = R"SQL(
WHERE merchantid = 345004 AND item = 88737 AND content_flags = 'ooe'
  AND EXISTS (SELECT 1 FROM npc_types WHERE name = 'Zeflmin_Werlikanin' AND merchant_id = 345004)
  AND NOT EXISTS (SELECT 1 FROM npc_types WHERE name <> 'Zeflmin_Werlikanin' AND merchant_id = 345004)
)SQL";

} // namespace GuildBannerVendorMigration

inline const std::string GuildBannerVendorReadySql =
    "SELECT 1 WHERE NOT EXISTS (SELECT 1 " + GuildBannerVendorMigration::MissingVendors +
    ") AND NOT EXISTS (SELECT 1 " + GuildBannerVendorMigration::MissingSpawns +
    ") AND NOT EXISTS (SELECT 1 " + GuildBannerVendorMigration::MissingStock +
    ") AND NOT EXISTS (SELECT 1 FROM merchantlist " + GuildBannerVendorMigration::OutOfEraSplinter + ")";

inline const std::string GuildBannerVendorSql = R"SQL(
START TRANSACTION;

INSERT INTO npc_types (id, name, lastname, level, race, class, gender, hp, merchant_id, findable,
    skip_global_loot, special_abilities)
SELECT vendor.id, vendor.name, 'Guild Banners', 75, 1, 41, 1, 6375, vendor.id, 1, 1,
    '19,1^20,1^24,1'
)SQL" + GuildBannerVendorMigration::MissingVendors + R"SQL(;

INSERT INTO spawngroup (name, spawn_limit)
SELECT CONCAT('poknowledge_', vendor.name), 1
)SQL" + GuildBannerVendorMigration::MissingSpawns + R"SQL(
  AND NOT EXISTS (SELECT 1 FROM spawngroup WHERE name = CONCAT('poknowledge_', vendor.name));

INSERT INTO spawnentry (spawngroupID, npcID, chance)
SELECT grp.id, missing.npc_id, 100
FROM (SELECT npc.id AS npc_id, vendor.name
)SQL" + GuildBannerVendorMigration::MissingSpawns + R"SQL() missing
JOIN spawngroup grp ON grp.name = CONCAT('poknowledge_', missing.name)
WHERE NOT EXISTS (SELECT 1 FROM spawnentry WHERE spawngroupID = grp.id AND npcID = missing.npc_id);

INSERT INTO spawn2 (spawngroupID, zone, version, x, y, z, heading, respawntime, min_expansion)
SELECT grp.id, 'poknowledge', 0, missing.x, missing.y, -157, 384, 640, 12
FROM (SELECT vendor.name, vendor.x, vendor.y, npc.id AS npc_id
)SQL" + GuildBannerVendorMigration::MissingSpawns + R"SQL() missing
JOIN spawngroup grp ON grp.name = CONCAT('poknowledge_', missing.name)
JOIN spawnentry entry ON entry.spawngroupID = grp.id AND entry.npcID = missing.npc_id;

INSERT INTO merchantlist (merchantid, slot, item, faction_required, min_expansion)
SELECT missing.merchant_id,
       COALESCE(slots.last_slot, 0) + ROW_NUMBER() OVER (PARTITION BY missing.merchant_id ORDER BY missing.item_id),
       missing.item_id, -1100, 12
FROM (SELECT stock.merchant_id, stock.item_id
)SQL" + GuildBannerVendorMigration::MissingStock + R"SQL(
) missing
LEFT JOIN (
    SELECT merchantid, MAX(slot) AS last_slot FROM merchantlist
    WHERE merchantid IN (202398, 202399, 345004)
    GROUP BY merchantid
) slots ON slots.merchantid = missing.merchant_id;

UPDATE merchantlist SET content_flags = NULL, min_expansion = GREATEST(min_expansion, 12)
)SQL" + GuildBannerVendorMigration::OutOfEraSplinter + R"SQL(;

COMMIT;
)SQL";

#endif
