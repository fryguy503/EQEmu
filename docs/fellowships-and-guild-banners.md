# Fellowships and Guild Banners

This update adds native RoF2 Fellowship and Guild Banner windows, persistent camps and banners, and Fellowship vitality sharing from kill experience. Use a RoF2 client with the regular models, UI files, and database strings. The server generates empowered camp and banner spell rows from the stock RoF2 templates in PEQ `spells_new`.

## Install on a staging server

1. Back up the character and content databases, your server's `patch_RoF2.conf`, and your current RoF2 client spell file. Build and deploy `world`, `zone`, and `shared_memory` from the same revision. Deploy `utils/patches/patch_RoF2.conf` from this checkout to the server's patch configuration directory. If the server has custom opcode mappings, merge and check the new entries for collisions before starting it.
2. From the server directory, run `./world database:updates` (`world.exe database:updates` on Windows). Check the update output for failures before starting zones. The feature uses EQEmu's custom database version stream. Membership, vitality, active camps, and planted banners live in the character database. Camp and banner catalogs, materials, runtime NPCs, aura spells, and vendor stock live in the content database. Compare the custom manifest with any local migrations that already use `db_version.custom_version` before upgrading. Fresh installs store vitality in `character_data`. Custom migrations 12 and 13 copy older balances only when `fellowship_members` has the corresponding legacy column. If you apply migrations manually, run each complete guarded SQL batch in order.
3. Use a current PEQ content database with the original RoF2 spell templates. The catalog references PEQ item IDs for the Fellowship Insignia, camp supplies, Banner Material Kits, Banner Dye Kits, and Splinters from a Guild Standard. Vendor stock is added for matching item records. On custom content, check the item, merchant, and spawn records before enabling the features, especially if you reuse stock IDs. The aura migrations reserve spell IDs `42700`–`43169` and `44300`–`44917`. On a custom content database, make sure its source spell rows match stock RoF2 before applying the update. The migrations copy the source effect slots, values, limits, caps, and formulas without changing the source rows. The campfire, banner, and Fellowship Registrar use NPC type IDs `990001`, `990002`, and `990003`. The Fellowship Kit Merchant and Fellowship Lumber Merchant use NPC and merchant IDs `990004` and `990005`.
4. Export the matching aura spell rows and install them on the RoF2 clients using the instructions below. Restart the server processes after applying the migrations so they load the current content.
5. For player access to the Fellowship Registration Insignia (`34023`), install [the Fellowship Registrar quest](../utils/quests/poknowledge/Fellowship_Registrar.lua) in your server's `quests/poknowledge` directory. The migration places the registrar in Plane of Knowledge near the banner merchants when the item and zone are present. The Fellowship Kit Merchant and Fellowship Lumber Merchant sell the supplies required for empowered camps. The PoK registrar and these merchants are gated to The Buried Sea or later. On customized content, you can use an existing quest that grants the item or merge the `insignia` dialogue into your registrar's `event_say`. Fellowship Calling (`7618`) is built into the server and an existing Lua or Perl spell handler can override it by consuming the event.
6. Keep the PEQ Guild Hall `Zeflmin_Werlikanin.lua` and `#Porter.lua` quests. Zeflmin accepts the Splinter (`88737`), and the porter (NPC type `345005`) prompts players when they step onto the portal. Custom Guild Hall scripts need to provide the same flow: set `guild_portal-<guild-id>` to `88737` after turn-in, establish the porter's proximity, and use `88737` as the travel confirmation popup ID. The server validates the destination and handles the travel.

### Optional Fellowship Calling Lua example

The [Fellowship Calling example](../utils/quests/examples/global/spells/7618.lua) reads the active campsite and handles the missing-campsite message. To enable it, install it as `quests/global/spells/7618.lua`. For an active camp it returns control to the native handler, which checks zone access, instance membership, and destination spell blocks before moving the player.

### RoF2 aura spell data

Run `./export_client_files spells` from the server directory after the database update. Use `export_client_files.exe spells` on Windows. This writes `export/spells_us.txt` from the configured content database. The export utility is built with `EQEMU_BUILD_CLIENT_FILES` enabled.

Keep the client's existing RoF2 spell data and merge the Fellowship and Guild Banner aura rows by ID. If you tested the earlier draft, rerun the database update, export the new auras, and merge against the client spell file you backed up before installing the feature. Use an output file separate from your current client file. This Python 3 example works with a stock RoF2 spell file and preserves its existing entries. A differing row in a reserved range stops the merge so you can inspect it first if a previous update or custom spell uses that ID.

```python
from pathlib import Path

base = Path("rof2-spells_us.txt")
export = Path("export/spells_us.txt")
output = Path("spells_us.with-camps-and-banners.txt")

def spell_rows(path):
    return {int(row.split(b"^", 1)[0]): row for row in path.read_bytes().splitlines() if row}

rows = spell_rows(base)
exported = spell_rows(export)
for first, last in ((42700, 43169), (44300, 44917)):
    aura_rows = {spell_id: row for spell_id, row in exported.items() if first <= spell_id <= last}
    if not aura_rows:
        raise SystemExit(f"No aura rows found in range {first}–{last}. Check the content migration.")
    for spell_id, row in aura_rows.items():
        if spell_id in rows and rows[spell_id] != row:
            raise SystemExit(f"Conflicting client spell ID {spell_id}.")
        rows[spell_id] = row

with output.open("xb") as file:
    for spell_id in sorted(rows):
        file.write(rows[spell_id] + b"\n")
```

Install the resulting file as `spells_us.txt` in each RoF2 client directory and restart the client. Keep the stock `dbstr_us.txt` entries for camps and banners when distributing a customized strings file. The stock spell file contains Fellowship Calling and the stock strings describe the camps and banners. The generated aura spell IDs are new. Some catalog tiers share a stock spell template. Elegant Anger I–IV use the matching Extravagant templates. Extravagant Recovery III and IV use the matching Elegant templates. Their effects follow the source spell and its level scaling, while the native window displays the client's existing catalog text.

## Rules and content

| Setting | Default or behavior |
| --- | --- |
| `Fellowship:Enable` | Enabled. Native RoF2 packet settings use the defaults in `common/ruletypes.h`. |
| `Fellowship:EnableVitality` | Off. Set to `true` in the active ruleset to enable normal and AA vitality banking, XP sharing on eligible kills, and `#vitality`. |
| Fellowship membership | Up to 12 players and a 20-hour join cooldown. |
| Fellowship camps | Three nearby Fellowship members to place a camp. Basic camps last four hours and empowered camps last an hour. Camp proximity and quorum loss affect aura refresh and decay. |
| `Fellowship:AllowCampfireBuffCommand` | Off. Enable to expose the `#campfirebuff` and `#destroycampfire` shortcuts. |
| `Guild:EnableBanners` | Enabled with The Buried Sea content. `Expansion:CurrentExpansion` must allow TBS. If `World:UseClientBasedExpansionSettings` is disabled, the `World:ExpansionSettings` mask must include TBS. |
| Guild Banner quorum | The default is 12 guild members for placement and maintenance. Tune `Guild:BannerMembersRequired` and `Guild:BannerMembersToMaintain` separately. |
| `Guild:BannerDefaultZonePolicy` | `2` allows placement and travel. Set it to `0` to block both or `1` to allow placement only. Use `guild_banner_zone_policy` to override the default per zone and version. A version of `-1` covers every version without a specific override. |

If you ran an earlier draft, check `Fellowship:EnableVitality` in your active ruleset. Existing database rules take precedence over the compiled default.

### Staging checks

- On RoF2, create a Fellowship and accept an invite. Confirm the roster, leader actions, and `/fs` chat. Verify that XP sharing starts disabled when the ruleset uses the defaults. Zone one member out and verify the other player's roster updates.
- Ask the Fellowship Registrar for an Insignia and buy a camp kit and lumber from the Fellowship merchants. Plant a basic camp and one empowered camp. Check component consumption, the aura in the short-duration buff window, Fellowship-only application, and aura fade after leaving camp. Use the Insignia from another zone. Try an expired campsite, a camp in an instance the traveler lacks permission to enter, and a destination with Call of the Hero blocked.
- Set `Fellowship:EnableVitality` to `true` on staging and test the sharing toggle, then bank and share normal and AA vitality on eligible kills. Compare the pools with `#vitality` on two characters, including a donor in a different zone. Confirm that a quest or task XP award leaves the shared pool alone.
- In Plane of Knowledge, inspect Sephorra the Flagger and Rhondda the Flagger for dye and material stock. In the Guild Hall, confirm that Zeflmin sells the Splinter and accepts it. Check that the banner window shows usable kits once the required supplies are carried.
- On a guild rank with banner permissions, save a design, plant a banner, and verify appearance, kit aura, and cross-zone guild status. Confirm another guild receives no benefits. Test the Guild Hall portal with both an eligible character and one without destination access. Unplant the banner and test rapid decay when too few guild members remain.
- Restart a staging zone hosting an active camp or banner and verify it returns with the stored location and remaining lifetime. Check custom zone rules and content filtering before repeating these checks on a live server.
