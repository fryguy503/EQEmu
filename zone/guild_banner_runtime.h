#ifndef EQEMU_GUILD_BANNER_RUNTIME_H
#define EQEMU_GUILD_BANNER_RUNTIME_H

#include "guild_banner_packets.h"

class Client;

namespace GuildBanners {

inline constexpr char RuntimeEntityVariable[] = "guild_banner_runtime";

Status GetStatus(Client& client);
std::vector<CatalogEntry> GetCatalog(Client& client, uint32 category_mask, bool owned_only);
ModificationToken GetModificationToken(Client& client);
bool IsEnabled(const Client& client);
void SaveDesign(Client& client, const GuildBanner::Design& design, uint32 token_id);
void Plant(Client& client, uint32 kit_id, bool reapply);
void Remove(Client& client);
bool Travel(Client* client);
uint32 GetZonePolicy();
void Process();
void Reset();
void OnGuildUpdate(uint32 guild_id, uint8 announcement, uint32 zone_id, const char* actor);

} // namespace GuildBanners

#endif
