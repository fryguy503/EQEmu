#ifndef EQEMU_FELLOWSHIP_INSIGNIA_VENDOR_H
#define EQEMU_FELLOWSHIP_INSIGNIA_VENDOR_H

#include <string>

inline const std::string FellowshipInsigniaVendorSql = R"SQL(
DROP TEMPORARY TABLE IF EXISTS tmp_fellowship_registrar_guard;
CREATE TEMPORARY TABLE tmp_fellowship_registrar_guard (id INT NOT NULL PRIMARY KEY) ENGINE=MEMORY;
INSERT INTO tmp_fellowship_registrar_guard VALUES (1);
INSERT INTO tmp_fellowship_registrar_guard (id)
SELECT 1 FROM npc_types WHERE id = 990003 AND name <> 'Fellowship_Registrar';
DROP TEMPORARY TABLE tmp_fellowship_registrar_guard;

START TRANSACTION;

INSERT INTO npc_types (id, name, level, race, class, gender, hp, findable, skip_global_loot, special_abilities)
SELECT 990003, 'Fellowship_Registrar', 75, 1, 1, 0, 6375, 1, 1, '19,1^20,1^24,1'
WHERE EXISTS (SELECT 1 FROM zone WHERE short_name = 'poknowledge' AND version = 0)
  AND EXISTS (SELECT 1 FROM items WHERE id = 34023 AND Name = 'Fellowship Registration Insignia')
  AND NOT EXISTS (SELECT 1 FROM npc_types WHERE name = 'Fellowship_Registrar');

INSERT INTO spawngroup (name, spawn_limit)
SELECT 'poknowledge_Fellowship_Registrar', 1
WHERE EXISTS (SELECT 1 FROM npc_types WHERE id = 990003 AND name = 'Fellowship_Registrar')
  AND NOT EXISTS (SELECT 1 FROM spawngroup WHERE name = 'poknowledge_Fellowship_Registrar');

INSERT INTO spawnentry (spawngroupID, npcID, chance)
SELECT grp.id, 990003, 100
FROM spawngroup grp
WHERE grp.name = 'poknowledge_Fellowship_Registrar'
  AND EXISTS (SELECT 1 FROM npc_types WHERE id = 990003 AND name = 'Fellowship_Registrar')
  AND NOT EXISTS (SELECT 1 FROM spawnentry WHERE spawngroupID = grp.id);

INSERT INTO spawn2 (spawngroupID, zone, version, x, y, z, heading, respawntime, min_expansion)
SELECT grp.id, 'poknowledge', 0, 65, 423, -157, 384, 640, 12
FROM spawngroup grp
JOIN spawnentry entry ON entry.spawngroupID = grp.id AND entry.npcID = 990003
WHERE grp.name = 'poknowledge_Fellowship_Registrar'
  AND EXISTS (SELECT 1 FROM zone WHERE short_name = 'poknowledge' AND version = 0)
  AND NOT EXISTS (
    SELECT 1 FROM spawn2 spawn JOIN spawnentry existing ON existing.spawngroupID = spawn.spawngroupID
    WHERE spawn.zone = 'poknowledge' AND spawn.version IN (-1, 0) AND existing.npcID = 990003
  )
  AND NOT EXISTS (SELECT 1 FROM spawn2 WHERE spawngroupID = grp.id);

COMMIT;
)SQL";

#endif
