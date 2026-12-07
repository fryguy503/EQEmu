#include "guild_banner_runtime.h"
#include "guild_banner_supply.h"

#include "../common/content/world_content_service.h"
#include "../common/repositories/guild_banner_repository.h"
#include "../common/repositories/inventory_repository.h"
#include "../common/servertalk.h"
#include "../common/zone_store.h"
#include "camp_placement.h"
#include "client.h"
#include "entity.h"
#include "guild_mgr.h"
#include "map.h"
#include "npc.h"
#include "water_map.h"
#include "worldserver.h"
#include "zone.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <ctime>
#include <limits>
#include <list>
#include <memory>
#include <unordered_map>

extern ZoneDatabase database;
extern ZoneDatabase content_db;
extern WorldServer worldserver;

namespace GuildBanners {
namespace {

using GuildBanner::BasicKitID;
using GuildBanner::InvalidKitID;
using GuildBanner::State;
using GuildBanner::Type;

constexpr uint8 NoAnnouncement = 0;
constexpr uint8 PlantAnnouncement = 1;
constexpr uint8 RemoveAnnouncement = 2;
constexpr uint8 QuorumAnnouncement = 3;
constexpr int AuraDurationTicks = 3;
constexpr uint32 ProcessInterval = 5000;
constexpr std::array<uint32, 7> ModificationInsignias{32295, 32296, 32297, 32298, 32299, 32589, 32590};
constexpr std::array<const char*, 7> ModificationInsigniaNames{
	"Copper", "Silver", "Electrum", "Gold", "Platinum", "Velium", "Mithril"
};

class BannerNPC final : public NPC {
public:
	BannerNPC(NPCType* type, const State& state)
		: NPC(type, nullptr, glm::vec4(state.x, state.y, state.z, state.heading), GravityBehavior::Ground),
		  design(state.design)
	{
		GiveNPCTypeData(type);
		SetEntityVariable(RuntimeEntityVariable, "1");
	}

	void FillSpawnStruct(NewSpawn_Struct* spawn, Mob* viewer) override
	{
		NPC::FillSpawnStruct(spawn, viewer);
		spawn->spawn.is_guild_banner = true;
		spawn->spawn.banner_pattern_background = design.background;
		spawn->spawn.banner_pattern_emblem = design.emblem;
		spawn->spawn.banner_tint_background = design.background_color;
		spawn->spawn.banner_tint_emblem = design.emblem_color;
	}

	GuildBanner::Design design;
};

struct LocalBanner {
	uint64 generation = 0;
	uint16 spawn_id = 0;
	uint32 effect_kit_id = InvalidKitID;
};

struct AppliedAura {
	uint32 spell_id = 0;
};

struct Supply {
	int16 slot;
	int16 quantity;
};

Timer process_timer(ProcessInterval);
std::unordered_map<uint32, LocalBanner> local_banners;
std::unordered_map<uint32, AppliedAura> applied_auras;
std::vector<Type> catalog;
bool catalog_loaded = false;
bool dirty = true;

uint32 Now()
{
	return static_cast<uint32>(std::time(nullptr));
}

bool CanAct(Client& client)
{
	return IsEnabled(client) && client.Connected() && !client.IsDead() && !client.IsHoveringForRespawn();
}

bool HasPermission(Client& client, GuildAction action)
{
	CharGuildInfo member;
	return CanAct(client) && guild_mgr.GetCharInfo(client.CharacterID(), member) &&
		member.guild_id == client.GuildID() && guild_mgr.CheckPermission(member.guild_id, member.rank, action);
}

const std::vector<Type>& Catalog()
{
	if (!catalog_loaded) {
		catalog = GuildBannerRepository::ListTypes(content_db);
		catalog_loaded = !catalog.empty();
	}
	return catalog;
}

const Type* FindType(uint32 id)
{
	const auto& types = Catalog();
	const auto found = std::find_if(types.begin(), types.end(), [id](const Type& type) {
		return type.id == id;
	});
	return found == types.end() ? nullptr : &*found;
}

bool IsValidAuraSpell(uint32 spell_id)
{
	return spell_id <= std::numeric_limits<uint16>::max() && IsValidSpell(spell_id);
}

uint32 EffectiveKit(const State& state, uint32 now)
{
	return state.HasEnhancement(now) ? state.enhancement_kit_id : BasicKitID;
}

uint32 Policy(uint32 zone_id, uint16 version)
{
	if (!GuildBanner::AllowsPlacement(zone_id)) {
		return 0;
	}
	return GuildBannerRepository::GetZonePolicy(
		content_db, zone_id, version, static_cast<uint8>(std::clamp(RuleI(Guild, BannerDefaultZonePolicy), 0, 2))
	);
}

bool EligibleMember(Client& client, uint32 guild_id)
{
	return client.GuildID() == guild_id && client.Connected() && !client.IsDead() && !client.IsHoveringForRespawn();
}

size_t CountGuildMembers(uint32 guild_id, const glm::vec4* position = nullptr)
{
	const auto radius = static_cast<float>(std::max(1, RuleI(Guild, BannerMemberRadius)));
	return std::count_if(entity_list.GetClientList().begin(), entity_list.GetClientList().end(),
		[&](const auto& entry) {
			return EligibleMember(*entry.second, guild_id) &&
				(!position || DistanceSquared(entry.second->GetPosition(), *position) <= radius * radius);
		});
}

bool FindBannerGround(Client& client, glm::vec4& position)
{
	position = client.GetPosition();
	if (!zone->zonemap || (zone->watermap && zone->watermap->InLiquid(glm::vec3(position)))) {
		return false;
	}
	for (const auto value : {position.x, position.y, position.z, position.w}) {
		if (!std::isfinite(value)) {
			return false;
		}
	}

	// RoF2 only allows planting near the floor.
	const auto ground = FindCampPlacementGround(
		*zone->zonemap, glm::vec3(position.x, position.y, position.z + 5.0f), 6.0f, 3.0f
	);
	if (!ground || std::abs(position.z - *ground) > 10.0f) {
		return false;
	}
	position.z = *ground;
	return true;
}

bool FindSupply(Client& client, uint32 item_id, uint32 quantity, std::vector<Supply>& supplies)
{
	if (quantity == 0) {
		return true;
	}
	if (item_id == 0) {
		return false;
	}

	for (const auto slot : client.GetInventorySlots()) {
		if (!IsCarriedSupplySlot(slot)) {
			continue;
		}
		const auto* item = client.GetInv().GetItem(slot);
		if (!item || item->GetID() != item_id || item->IsType(EQ::item::ItemClassBag) || item->GetEvolveUniqueID()) {
			continue;
		}
		const auto available = static_cast<uint32>(item->IsStackable() ? std::max<int>(0, item->GetCharges()) : 1);
		const auto used = std::find_if(supplies.begin(), supplies.end(), [slot](const Supply& supply) {
			return supply.slot == slot;
		});
		const auto already_used = used == supplies.end() ? 0u : static_cast<uint32>(used->quantity);
		const auto amount = std::min(quantity, available - already_used);
		if (amount == 0) {
			continue;
		}
		if (used == supplies.end()) {
			supplies.push_back({slot, static_cast<int16>(amount)});
		} else {
			used->quantity += static_cast<int16>(amount);
		}
		quantity -= amount;
		if (quantity == 0) {
			return true;
		}
	}
	return false;
}

bool FindKitSupplies(Client& client, const Type& type, std::vector<Supply>& supplies)
{
	return FindSupply(client, type.material_item_id, type.material_count, supplies) &&
		FindSupply(client, type.dye_item_id, type.dye_count, supplies);
}

bool SaveSupplySlot(Client& client, int16 slot, EQ::ItemInstance* remaining)
{
	if (slot != EQ::invslot::slotCursor) {
		if (remaining) {
			return database.SaveInventory(client.CharacterID(), remaining, slot);
		}
		// Supplies are never containers. A fully consumed supply has one row.
		return InventoryRepository::DeleteWhere(database, fmt::format(
			"character_id = {} AND slot_id = {}", client.CharacterID(), slot
		)) == 1;
	}
	auto& inventory = client.GetInv();
	// SaveCursor rewrites the full queue. Preserve items behind the consumed row.
	std::list<EQ::ItemInstance*> cursor(inventory.cursor_cbegin(), inventory.cursor_cend());
	cursor.pop_front();
	if (remaining) {
		cursor.push_front(remaining);
	}
	constexpr auto max_cursor_items = EQ::invbag::CURSOR_BAG_END - EQ::invbag::CURSOR_BAG_BEGIN + 1;
	if (cursor.size() > static_cast<size_t>(max_cursor_items)) {
		return false;
	}
	auto start = cursor.cbegin();
	auto end = cursor.cend();
	return database.SaveCursor(client.CharacterID(), start, end);
}

template <typename Mutate>
bool Commit(Client& client, const std::vector<Supply>& supplies, Mutate mutate)
{
	// Publish inventory changes only after the banner and its supplies are durable.
	const auto result = database.RunStrictTransaction([&] {
		if (!mutate()) {
			return false;
		}
		for (const auto& supply : supplies) {
			const auto* item = client.GetInv().GetItem(supply.slot);
			std::unique_ptr<EQ::ItemInstance> remaining;
			if (item->IsStackable() && item->GetCharges() > supply.quantity) {
				remaining.reset(item->Clone());
				remaining->SetCharges(item->GetCharges() - supply.quantity);
			}
			if (!SaveSupplySlot(client, supply.slot, remaining.get())) {
				return false;
			}
		}
		return true;
	});
	if (result == DBcore::StrictTransactionResult::CommitUncertain) {
		// Reload inventory from the database before another attempt.
		client.Disconnect();
	}
	if (result != DBcore::StrictTransactionResult::Committed) {
		return false;
	}
	for (const auto& supply : supplies) {
		const auto* item = client.GetInv().GetItem(supply.slot);
		const bool cursor = supply.slot == EQ::invslot::slotCursor;
		const bool cursor_partial = cursor && item->IsStackable() && item->GetCharges() > supply.quantity;
		client.DeleteItemInInventory(supply.slot, item->IsStackable() ? supply.quantity : 0, !cursor_partial, false);
		if (cursor_partial) {
			client.SendItemPacket(supply.slot, client.GetInv().GetItem(supply.slot), ItemPacketLimbo);
		}
	}
	return true;
}

void Publish(uint32 guild_id, uint8 announcement = NoAnnouncement, uint32 zone_id = 0, const char* actor = "")
{
	ServerPacket packet(ServerOP_GuildBannerUpdate, sizeof(ServerGuildBannerUpdate_Struct));
	auto* payload = reinterpret_cast<ServerGuildBannerUpdate_Struct*>(packet.pBuffer);
	payload->guild_id = guild_id;
	payload->announcement = announcement;
	payload->zone_id = zone_id;
	strn0cpy(payload->actor, actor, sizeof(payload->actor));
	if (!worldserver.SendPacket(&packet)) {
		OnGuildUpdate(guild_id, announcement, zone_id, actor);
	}
}

void Warn(Client& client, const char* message)
{
	client.Message(Chat::Guild, "%s", message);
}

std::unique_ptr<NPCType> CreateActorType(uint32 guild_id)
{
	const auto* base = content_db.LoadNPCTypesData(GuildBanner::RuntimeNPCTypeID);
	if (!base) {
		return nullptr;
	}
	auto type = std::make_unique<NPCType>(*base);
	// Correct the original 1.0 seed on existing installs. Keep an operator's custom size.
	if (type->size == 1.0f) {
		type->size = GuildBanner::RuntimeNPCSize;
	}
	const auto name = fmt::format("{}'s Guild Banner", guild_mgr.GetGuildName(guild_id));
	strn0cpy(type->name, name.c_str(), sizeof(type->name));
	return type;
}

BannerNPC* FindActor(const LocalBanner& local)
{
	return dynamic_cast<BannerNPC*>(entity_list.GetNPCByID(local.spawn_id));
}

void Despawn(const LocalBanner& local)
{
	if (auto* npc = FindActor(local)) {
		npc->Depop(false);
	}
}

void EnsureActor(const State& state, LocalBanner& local)
{
	if (local.generation != state.plant_generation) {
		Despawn(local);
		local = LocalBanner{.generation = state.plant_generation};
	}
	auto* npc = FindActor(local);
	if (!npc) {
		local.spawn_id = 0;
		auto type = CreateActorType(state.guild_id);
		if (type) {
			npc = new BannerNPC(type.release(), state);
			entity_list.AddNPC(npc, true, true);
			local.spawn_id = npc->GetID();
		}
		return;
	}
	if (npc->design != state.design) {
		npc->design = state.design;
		for (const auto& [id, client] : entity_list.GetClientList()) {
			SendSpawnAppearance(*client, npc->GetID(), state.design, npc->GetName());
		}
	}
}

void FadeAura(Client& client, uint32 spell_id)
{
	client.BuffFadeBySpellIDAndCaster(static_cast<uint16>(spell_id), client.GetID());
}

void RefreshAura(Client& client, uint32 spell_id)
{
	auto* buffs = client.GetBuffs();
	for (int slot = 0; slot < client.GetMaxTotalSlots(); ++slot) {
		auto& buff = buffs[slot];
		if (buff.spellid != spell_id || buff.casterid != client.GetID()) {
			continue;
		}
		if (buff.ticsremaining < AuraDurationTicks) {
			buff.ticsremaining = AuraDurationTicks;
			client.SendBuffDurationPacket(buff, slot);
		}
		return;
	}
	client.SpellOnTarget(static_cast<uint16>(spell_id), &client, 0, false, 0, false, client.GetLevel(), AuraDurationTicks);
}

bool UpdateQuorum(const State& state, uint32 now)
{
	const auto required = static_cast<size_t>(std::max(0, RuleI(Guild, BannerMembersToMaintain)));
	const bool has_quorum = required == 0 || CountGuildMembers(state.guild_id) >= required;
	if (has_quorum && state.rapid_decay_at) {
		if (GuildBannerRepository::SetRapidDecay(database, state.guild_id, state.revision, 0)) {
			Publish(state.guild_id);
		}
	} else if (!has_quorum && !state.rapid_decay_at) {
		const auto grace = static_cast<uint32>(std::max(0, RuleI(Guild, BannerDecaySeconds)));
		if (grace == 0) {
			if (GuildBannerRepository::Remove(database, state.guild_id, state.revision)) {
				Publish(state.guild_id, QuorumAnnouncement, state.zone_id);
			}
			return false;
		}
		if (GuildBannerRepository::SetRapidDecay(database, state.guild_id, state.revision, now + grace)) {
			Publish(state.guild_id);
		}
	}
	return true;
}

} // namespace

bool IsEnabled(const Client& client)
{
	const auto expansion_mask = RuleB(World, UseClientBasedExpansionSettings) ?
		EQ::expansions::ConvertClientVersionToExpansionsMask(client.ClientVersion()) :
		static_cast<uint32>(RuleI(World, ExpansionSettings));
	return RuleB(Guild, EnableBanners) && WorldContentService::Instance()->IsTheBuriedSeaEnabled() &&
		(expansion_mask & EQ::expansions::bitTBS) != 0 && client.IsInAGuild();
}

uint32 GetZonePolicy()
{
	return RuleB(Guild, EnableBanners) && WorldContentService::Instance()->IsTheBuriedSeaEnabled() && zone ?
		Policy(zone->GetZoneID(), zone->GetInstanceVersion()) : 0;
}

Status GetStatus(Client& client)
{
	Status status;
	State state;
	if (!IsEnabled(client) || !GuildBannerRepository::Get(database, client.GuildID(), state)) {
		return status;
	}

	const auto now = Now();
	const bool planted = state.IsPlanted(now);
	const auto effective = EffectiveKit(state, now);
	status.design = state.design;
	status.revision = state.revision;
	status.planted_kit_id = planted ? effective : InvalidKitID;
	if (planted || state.HasEnhancement(now)) {
		if (const auto* type = FindType(effective)) {
			status.kit_id = type->id;
			status.description_id = type->description_id;
			status.name = type->name;
			const auto end = state.HasEnhancement(now) ? state.enhancement_expires_at :
				(state.rapid_decay_at ? std::min(state.rapid_decay_at, state.expires_at) : state.expires_at);
			status.remaining_ms = static_cast<int32>(std::min<uint64>(
				static_cast<uint64>(end - now) * 1000u, std::numeric_limits<int32>::max()
			));
		}
	}
	return status;
}

std::vector<CatalogEntry> GetCatalog(Client& client, uint32 category_mask, bool owned_only)
{
	std::vector<CatalogEntry> result;
	if (!IsEnabled(client)) {
		return result;
	}
	State state;
	if (!GuildBannerRepository::Get(database, client.GuildID(), state)) {
		return result;
	}
	const auto active_kit = EffectiveKit(state, Now());
	for (const auto& type : Catalog()) {
		if (type.category >= 32 || (category_mask & (1u << type.category)) == 0) {
			continue;
		}
		std::vector<Supply> supplies;
		const bool available = type.id == active_kit || FindKitSupplies(client, type, supplies);
		if (available || !owned_only) {
			result.push_back({type.id, type.name, type.description_id, available});
		}
	}
	return result;
}

ModificationToken GetModificationToken(Client& client)
{
	ModificationToken token;
	State state;
	if (!IsEnabled(client) || !GuildBannerRepository::Get(database, client.GuildID(), state)) {
		return token;
	}
	const size_t tier = std::min<size_t>(state.design_changes, ModificationInsignias.size() - 1);
	const auto override_id = RuleI(Guild, BannerModificationItemID);
	const auto id = override_id > 0 ? static_cast<uint32>(override_id) : ModificationInsignias[tier];
	const auto* item = database.GetItem(id);
	token.name = item ? std::string(item->Name) :
		fmt::format("Banner Exchange Insignia: {}", ModificationInsigniaNames[tier]);
	std::vector<Supply> supplies;
	if (item && FindSupply(client, id, 1, supplies)) {
		token.item_id = id;
	}
	return token;
}

void SaveDesign(Client& client, const GuildBanner::Design& design, uint32 token_id)
{
	if (!HasPermission(client, GUILD_ACTION_BANNER_CHANGE)) {
		Warn(client, "Your guild rank cannot change the banner design.");
		return;
	}
	if (design.background >= BackgroundCount || design.emblem >= EmblemCount ||
		design.background_color > 0xffffff || design.emblem_color > 0xffffff) {
		Warn(client, "That guild banner design is invalid.");
		return;
	}
	State state;
	if (!GuildBannerRepository::Get(database, client.GuildID(), state)) {
		Warn(client, "Your guild banner settings are unavailable.");
		return;
	}
	if (state.design == design) {
		SendStatus(client);
		return;
	}
	const auto token = GetModificationToken(client);
	std::vector<Supply> supplies;
	if (token.item_id == InvalidKitID || token.item_id != token_id ||
		!FindSupply(client, token.item_id, 1, supplies)) {
		Warn(client, "You do not have the item required to change your guild banner design.");
		return;
	}
	if (!Commit(client, supplies, [&] {
		return GuildBannerRepository::SaveDesign(database, state.guild_id, design, state.revision);
	})) {
		Warn(client, "Your guild banner changed while you were editing it. Refresh and try again.");
		SendStatus(client);
		return;
	}
	Publish(state.guild_id);
}

void Plant(Client& client, uint32 kit_id, bool reapply)
{
	// The native design editor follows Save with an optional appearance reapply.
	// The persistent design update already reaches an existing actor in its own zone.
	if (reapply) {
		return;
	}
	if (!HasPermission(client, GUILD_ACTION_BANNER_PLANT)) {
		Warn(client, "Your guild rank cannot plant the banner.");
		return;
	}
	if (GetZonePolicy() == 0) {
		client.MessageString(Chat::Guild, 632);
		return;
	}

	State state;
	if (!GuildBannerRepository::Get(database, client.GuildID(), state)) {
		Warn(client, "Your guild banner is unavailable.");
		return;
	}
	const auto now = Now();
	if (state.IsPlanted(now)) {
		Warn(client, "Your guild already has a planted banner.");
		SendStatus(client);
		return;
	}
	if (kit_id == InvalidKitID) {
		kit_id = EffectiveKit(state, now);
	}
	const auto* type = FindType(kit_id);
	if (!type || (type->aura_spell_id && !IsValidAuraSpell(type->aura_spell_id))) {
		Warn(client, "That guild banner kit is unavailable.");
		return;
	}
	glm::vec4 position;
	if (!FindBannerGround(client, position)) {
		client.MessageString(Chat::Guild, 648);
		return;
	}
	if (CountGuildMembers(state.guild_id, &position) < static_cast<size_t>(std::max(1, RuleI(Guild, BannerMembersRequired)))) {
		client.MessageString(Chat::Guild, 633);
		return;
	}
	if (!content_db.LoadNPCTypesData(GuildBanner::RuntimeNPCTypeID)) {
		Warn(client, "The guild banner actor could not be loaded.");
		return;
	}
	std::vector<Supply> supplies;
	if (kit_id != BasicKitID && EffectiveKit(state, now) != kit_id) {
		if (!FindKitSupplies(client, *type, supplies)) {
			Warn(client, "You do not have the materials and dyes required for that guild banner.");
			return;
		}
		state.enhancement_kit_id = kit_id;
		state.enhancement_expires_at = now + std::max(1u, type->duration_seconds);
	} else if (kit_id == BasicKitID) {
		state.enhancement_kit_id = InvalidKitID;
		state.enhancement_expires_at = 0;
	}
	state.kit_id = kit_id;
	state.zone_id = zone->GetZoneID();
	state.instance_id = zone->GetInstanceID();
	state.x = position.x;
	state.y = position.y;
	state.z = position.z;
	state.heading = position.w;
	state.expires_at = now + static_cast<uint32>(std::max(1, RuleI(Guild, BannerDurationSeconds)));
	state.rapid_decay_at = 0;
	if (!Commit(client, supplies, [&] {
		return GuildBannerRepository::Plant(database, state, state.revision, now);
	})) {
		Warn(client, "The guild banner could not be planted. Refresh your banner status and try again.");
		SendStatus(client);
		return;
	}
	dirty = true;
	Publish(state.guild_id, PlantAnnouncement, state.zone_id, client.GetCleanName());
	// Answer the planter directly: the window's Remove needs a status that names the planted kit, and the
	// broadcast alone can arrive after the client stops listening for it.
	SendStatus(client);
}

void Remove(Client& client)
{
	if (!HasPermission(client, GUILD_ACTION_BANNER_REMOVE)) {
		Warn(client, "Your guild rank cannot remove the banner.");
		return;
	}
	State state;
	if (!GuildBannerRepository::Get(database, client.GuildID(), state) || !state.IsPlanted(Now()) ||
		!GuildBannerRepository::Remove(database, state.guild_id, state.revision)) {
		SendStatus(client);
		return;
	}
	dirty = true;
	Publish(state.guild_id, RemoveAnnouncement, state.zone_id, client.GetCleanName());
	SendStatus(client);
}

bool Travel(Client* client)
{
	State state;
	CharGuildInfo member;
	if (client && zone && zone->GetZoneID() == Zones::GUILDHALL && CanAct(*client) && !client->IsZoning() &&
		guild_mgr.GetCharInfo(client->CharacterID(), member) && member.guild_id == client->GuildID() &&
		GuildBannerRepository::Get(database, member.guild_id, state) && state.IsPlanted(Now()) &&
		(!state.instance_id || (database.GetInstanceZoneID(state.instance_id) == state.zone_id &&
			database.VerifyInstanceAlive(state.instance_id, client->CharacterID())))) {
		const auto version = state.instance_id ? database.GetInstanceVersion(state.instance_id) : 0;
		if (GetZoneVersionWithFallback(state.zone_id, version) && Policy(state.zone_id, version) == 2 &&
			client->CanEnterZone(ZoneName(state.zone_id), version)) {
			client->MovePC(state.zone_id, state.instance_id, state.x, state.y, state.z, state.heading, 0, ZoneSolicited);
			return true;
		}
	}
	if (client) {
		client->MessageString(Chat::Guild, 644);
	}
	return false;
}

void OnGuildUpdate(uint32 guild_id, uint8 announcement, uint32 zone_id, const char* actor)
{
	if (!RuleB(Guild, EnableBanners) || !zone || guild_id == 0 || guild_id == GUILD_NONE) {
		return;
	}
	if (zone->GetZoneID() == zone_id || local_banners.contains(guild_id)) {
		dirty = true;
	}
	for (const auto& [id, client] : entity_list.GetClientList()) {
		if (client->GuildID() != guild_id || !client->Connected()) {
			continue;
		}
		SendStatus(*client, true);
		switch (announcement) {
			case PlantAnnouncement:
				client->MessageString(Chat::Guild, 637, actor, ZoneLongName(zone_id));
				break;
			case RemoveAnnouncement:
				client->MessageString(Chat::Guild, 638, guild_mgr.GetGuildName(guild_id));
				break;
			case QuorumAnnouncement:
				client->MessageString(Chat::Guild, 639, guild_mgr.GetGuildName(guild_id), ZoneLongName(zone_id));
				break;
			default:
				break;
		}
	}
}

void Process()
{
	if (!zone || (!dirty && !process_timer.Check(false))) {
		return;
	}
	dirty = false;
	process_timer.Start(ProcessInterval);

	std::unordered_map<uint32, AppliedAura> wanted;
	std::unordered_map<uint32, LocalBanner> next;
	if (RuleB(Guild, EnableBanners) && WorldContentService::Instance()->IsTheBuriedSeaEnabled()) {
		const auto rows = GuildBannerRepository::InZone(database, zone->GetZoneID(), zone->GetInstanceID());
		if (!rows) {
			return;
		}
		const auto now = Now();
		const auto aura_radius = static_cast<float>(std::max(1, RuleI(Guild, BannerAuraRadius)));
		for (const auto& state : *rows) {
			if (!state.IsPlanted(now)) {
				if (GuildBannerRepository::Remove(database, state.guild_id, state.revision)) {
					Publish(state.guild_id, state.rapid_decay_at && state.rapid_decay_at <= now ?
						QuorumAnnouncement : NoAnnouncement, state.zone_id);
				}
				continue;
			}
			const glm::vec4 position(state.x, state.y, state.z, state.heading);
			if (!UpdateQuorum(state, now)) {
				continue;
			}
			auto existing = local_banners.find(state.guild_id);
			auto& local = next[state.guild_id];
			if (existing != local_banners.end()) {
				local = existing->second;
			}
			EnsureActor(state, local);
			const auto kit_id = EffectiveKit(state, now);
			if (local.effect_kit_id != InvalidKitID && local.effect_kit_id != kit_id) {
				Publish(state.guild_id);
			}
			local.effect_kit_id = kit_id;
			const auto* type = FindType(kit_id);
			if (!local.spawn_id || !type || !type->aura_spell_id || !IsValidAuraSpell(type->aura_spell_id)) {
				continue;
			}
			for (const auto& [id, client] : entity_list.GetClientList()) {
				if (EligibleMember(*client, state.guild_id) &&
					DistanceSquared(client->GetPosition(), position) <= aura_radius * aura_radius) {
					wanted.emplace(client->CharacterID(), AppliedAura{type->aura_spell_id});
				}
			}
		}
	}
	for (const auto& [guild_id, local] : local_banners) {
		if (!next.contains(guild_id)) {
			Despawn(local);
		}
	}
	for (const auto& [character_id, aura] : applied_auras) {
		auto desired = wanted.find(character_id);
		if (desired == wanted.end() || desired->second.spell_id != aura.spell_id) {
			if (auto* client = entity_list.GetClientByCharID(character_id)) {
				FadeAura(*client, aura.spell_id);
			}
		}
	}
	for (const auto& [character_id, aura] : wanted) {
		if (auto* client = entity_list.GetClientByCharID(character_id)) {
			RefreshAura(*client, aura.spell_id);
		}
	}
	local_banners = std::move(next);
	applied_auras = std::move(wanted);
}

void Reset()
{
	local_banners.clear();
	applied_auras.clear();
	catalog.clear();
	catalog_loaded = false;
	dirty = true;
}

} // namespace GuildBanners
