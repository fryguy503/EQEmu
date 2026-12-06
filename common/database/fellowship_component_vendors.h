#ifndef EQEMU_FELLOWSHIP_COMPONENT_VENDORS_H
#define EQEMU_FELLOWSHIP_COMPONENT_VENDORS_H

#include <string>

// Stock PEQ contains the camp components but does not stock them. Two merchants
// keep the catalog accessible within the inventory limit of older clients.
inline const std::string FellowshipComponentVendorSql = R"SQL(
DROP TEMPORARY TABLE IF EXISTS tmp_fellowship_component_vendors;
CREATE TEMPORARY TABLE tmp_fellowship_component_vendors (
    id INT UNSIGNED NOT NULL PRIMARY KEY,
    name VARCHAR(64) NOT NULL,
    lastname VARCHAR(64) NOT NULL,
    item_pattern VARCHAR(48) NOT NULL,
    x FLOAT NOT NULL,
    y FLOAT NOT NULL,
    gender TINYINT UNSIGNED NOT NULL
) ENGINE=MEMORY;
INSERT INTO tmp_fellowship_component_vendors VALUES
    (990004, 'Fellowship_Kit_Merchant', 'Fellowship Kits', 'Fellowship Kit:%', 55, 422, 0),
    (990005, 'Fellowship_Lumber_Merchant', 'Fellowship Lumber', 'Fellowship Lumber Bundle:%', 65, 410, 1);

-- Stop before changing content if a reserved NPC or merchant ID belongs to a different vendor.
DROP TEMPORARY TABLE IF EXISTS tmp_fellowship_component_vendor_guard;
CREATE TEMPORARY TABLE tmp_fellowship_component_vendor_guard (id INT NOT NULL PRIMARY KEY) ENGINE=MEMORY;
INSERT INTO tmp_fellowship_component_vendor_guard VALUES (1);
INSERT INTO tmp_fellowship_component_vendor_guard
SELECT 1
FROM tmp_fellowship_component_vendors vendor
WHERE EXISTS (SELECT 1 FROM zone WHERE short_name = 'poknowledge' AND version = 0)
  AND (
    EXISTS (
        SELECT 1 FROM npc_types npc
        WHERE (npc.id = vendor.id OR npc.merchant_id = vendor.id OR npc.name = vendor.name)
          AND (npc.id <> vendor.id OR npc.merchant_id <> vendor.id OR npc.name <> vendor.name OR npc.class <> 41)
    )
    OR (
        EXISTS (SELECT 1 FROM merchantlist stock WHERE stock.merchantid = vendor.id)
        AND NOT EXISTS (
            SELECT 1 FROM npc_types npc
            WHERE npc.id = vendor.id AND npc.merchant_id = vendor.id AND npc.name = vendor.name AND npc.class = 41
        )
    )
  );
DROP TEMPORARY TABLE tmp_fellowship_component_vendor_guard;

START TRANSACTION;

INSERT INTO npc_types (id, name, lastname, level, race, class, gender, hp, merchant_id, findable,
    skip_global_loot, special_abilities)
SELECT vendor.id, vendor.name, vendor.lastname, 75, 1, 41, vendor.gender, 6375, vendor.id, 1, 1,
    '19,1^20,1^24,1'
FROM tmp_fellowship_component_vendors vendor
WHERE EXISTS (SELECT 1 FROM zone WHERE short_name = 'poknowledge' AND version = 0)
  AND NOT EXISTS (SELECT 1 FROM npc_types npc WHERE npc.id = vendor.id);

INSERT INTO spawngroup (name, spawn_limit)
SELECT CONCAT('poknowledge_', vendor.name), 1
FROM tmp_fellowship_component_vendors vendor
JOIN npc_types npc ON npc.id = vendor.id AND npc.name = vendor.name AND npc.merchant_id = vendor.id AND npc.class = 41
WHERE EXISTS (SELECT 1 FROM zone WHERE short_name = 'poknowledge' AND version = 0)
  AND NOT EXISTS (SELECT 1 FROM spawngroup grp WHERE grp.name = CONCAT('poknowledge_', vendor.name))
  AND NOT EXISTS (
    SELECT 1 FROM spawn2 spawn JOIN spawnentry entry ON entry.spawngroupID = spawn.spawngroupID
    WHERE spawn.zone = 'poknowledge' AND spawn.version IN (-1, 0) AND entry.npcID = npc.id
  );

INSERT INTO spawnentry (spawngroupID, npcID, chance)
SELECT grp.id, npc.id, 100
FROM tmp_fellowship_component_vendors vendor
JOIN npc_types npc ON npc.id = vendor.id AND npc.name = vendor.name AND npc.merchant_id = vendor.id AND npc.class = 41
JOIN spawngroup grp ON grp.id = (
    SELECT MIN(id) FROM spawngroup WHERE name = CONCAT('poknowledge_', vendor.name)
)
WHERE EXISTS (SELECT 1 FROM zone WHERE short_name = 'poknowledge' AND version = 0)
  AND NOT EXISTS (SELECT 1 FROM spawnentry entry WHERE entry.spawngroupID = grp.id)
  AND NOT EXISTS (SELECT 1 FROM spawn2 spawn WHERE spawn.spawngroupID = grp.id)
  AND NOT EXISTS (
    SELECT 1 FROM spawn2 spawn JOIN spawnentry entry ON entry.spawngroupID = spawn.spawngroupID
    WHERE spawn.zone = 'poknowledge' AND spawn.version IN (-1, 0) AND entry.npcID = npc.id
  );

INSERT INTO spawn2 (spawngroupID, zone, version, x, y, z, heading, respawntime, min_expansion)
SELECT grp.id, 'poknowledge', 0, vendor.x, vendor.y, -157, 384, 640, 12
FROM tmp_fellowship_component_vendors vendor
JOIN npc_types npc ON npc.id = vendor.id AND npc.name = vendor.name AND npc.merchant_id = vendor.id AND npc.class = 41
JOIN spawngroup grp ON grp.id = (
    SELECT MIN(id) FROM spawngroup WHERE name = CONCAT('poknowledge_', vendor.name)
)
JOIN spawnentry entry ON entry.spawngroupID = grp.id AND entry.npcID = npc.id
WHERE EXISTS (SELECT 1 FROM zone WHERE short_name = 'poknowledge' AND version = 0)
  AND NOT EXISTS (SELECT 1 FROM spawnentry other WHERE other.spawngroupID = grp.id AND other.npcID <> npc.id)
  AND NOT EXISTS (SELECT 1 FROM spawn2 spawn WHERE spawn.spawngroupID = grp.id)
  AND NOT EXISTS (
    SELECT 1 FROM spawn2 spawn JOIN spawnentry existing ON existing.spawngroupID = spawn.spawngroupID
    WHERE spawn.zone = 'poknowledge' AND spawn.version IN (-1, 0) AND existing.npcID = npc.id
  );

INSERT INTO merchantlist (merchantid, slot, item, faction_required, min_expansion)
SELECT missing.merchant_id,
       COALESCE(slots.last_slot, 0) + ROW_NUMBER() OVER (PARTITION BY missing.merchant_id ORDER BY missing.item_id),
       missing.item_id, -1100, 12
FROM (
    SELECT DISTINCT vendor.id AS merchant_id, item.id AS item_id
    FROM tmp_fellowship_component_vendors vendor
    JOIN npc_types npc ON npc.id = vendor.id AND npc.name = vendor.name AND npc.merchant_id = vendor.id AND npc.class = 41
    JOIN items item ON item.Name LIKE vendor.item_pattern
    JOIN fellowship_camp_type_requirements recipe ON recipe.item_id = item.id
    WHERE NOT EXISTS (
        SELECT 1 FROM merchantlist existing WHERE existing.merchantid = vendor.id AND existing.item = item.id
    )
) missing
LEFT JOIN (
    SELECT merchantid, MAX(slot) AS last_slot FROM merchantlist
    WHERE merchantid IN (990004, 990005)
    GROUP BY merchantid
) slots ON slots.merchantid = missing.merchant_id;

COMMIT;
DROP TEMPORARY TABLE tmp_fellowship_component_vendors;
)SQL";

#endif
