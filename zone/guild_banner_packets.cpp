#include "guild_banner_packets.h"

#include "client.h"
#include "guild_banner_runtime.h"
#include "guild_banner_wire.h"

#include <algorithm>
#include <cstring>

namespace {

using namespace GuildBanners::Wire;

bool SupportsGuildBannerPackets(const Client& client)
{
	return client.ClientVersion() == EQ::versions::ClientVersion::RoF2;
}

bool CanUseGuildBannerWindow(const Client& client)
{
	return SupportsGuildBannerPackets(client) && client.IsInAGuild() && GuildBanners::IsEnabled(client);
}

template <size_t Size>
void CopyName(char (&dest)[Size], std::string_view name)
{
	name.copy(dest, Size - 1);
}

void SendKits(Client& client, uint32 category_mask, bool owned_only)
{
	const auto kits = GuildBanners::GetCatalog(client, category_mask, owned_only);
	const auto count = static_cast<uint32>(std::min(kits.size(), MaxListedKits));
	const KitListHeader header{0, count, GuildBanners::BackgroundCount, GuildBanners::EmblemCount};
	auto* out = new EQApplicationPacket(OP_GuildBannerKitList, sizeof(header) + count * sizeof(KitListRow));
	std::memcpy(out->pBuffer, &header, sizeof(header));
	auto* next = out->pBuffer + sizeof(header);
	for (uint32 i = 0; i < count; ++i) {
		const auto& kit = kits[i];
		KitListRow row{};
		row.kit_id = kit.kit_id;
		CopyName(row.name, kit.name);
		row.available = kit.available;
		row.description_id = kit.description_id;
		std::memcpy(next, &row, sizeof(row));
		next += sizeof(row);
	}
	client.FastQueuePacket(&out);
}

void SendModificationToken(Client& client)
{
	const auto token = GuildBanners::GetModificationToken(client);
	TokenReply reply{};
	reply.item_id = token.item_id;
	CopyName(reply.name, token.name);
	const EQApplicationPacket out(OP_GuildBannerModificationToken, reinterpret_cast<const unsigned char*>(&reply), sizeof(reply));
	client.QueuePacket(&out);
}

} // namespace

void GuildBanners::SendStatus(Client& client, bool refresh_kits)
{
	client.SendGuildBannerStatus(refresh_kits);
}

void GuildBanners::SendSpawnAppearance(Client& client, uint32 spawn_id, const GuildBanner::Design& design, std::string_view name)
{
	if (!SupportsGuildBannerPackets(client)) {
		return;
	}

	const AppearanceHeader header{
		{}, spawn_id, design.background, design.emblem,
		design.background_color | OpaqueAlpha, design.emblem_color | OpaqueAlpha
	};
	constexpr size_t MaxSpawnName = 63;
	const auto name_length = std::min(name.size(), MaxSpawnName);
	auto* out = new EQApplicationPacket(OP_GuildBannerAppearance, sizeof(header) + name_length + 1);
	std::memcpy(out->pBuffer, &header, sizeof(header));
	name.copy(reinterpret_cast<char*>(out->pBuffer + sizeof(header)), name_length);
	out->pBuffer[sizeof(header) + name_length] = 0;
	client.FastQueuePacket(&out);
}

void Client::SendGuildBannerStatus(bool refresh_kits, bool only_if_changed)
{
	if (!CanUseGuildBannerWindow(*this)) {
		m_guild_banner_status_sent.reset();
		return;
	}

	const auto status = GuildBanners::GetStatus(*this);
	const GuildBannerStatusSnapshot snapshot{GuildID(), status.revision, status.kit_id, status.planted_kit_id};
	// An open design editor asks for status again when it receives a snapshot.
	if (only_if_changed && m_guild_banner_status_sent == snapshot) {
		return;
	}

	StatusReply reply{};
	reply.mode = refresh_kits ? 0 : 2;
	reply.kit_id = status.kit_id;
	reply.description_id = status.description_id;
	reply.remaining_ms = status.remaining_ms;
	CopyName(reply.name, status.name);
	reply.planted_kit_id = status.planted_kit_id;
	reply.background = status.design.background;
	reply.emblem = status.design.emblem;
	reply.background_color = status.design.background_color & RGBMask;
	reply.emblem_color = status.design.emblem_color & RGBMask;
	const EQApplicationPacket out(OP_GuildBannerStatus, reinterpret_cast<const unsigned char*>(&reply), sizeof(reply));
	QueuePacket(&out);
	m_guild_banner_status_sent = snapshot;
}

void Client::Handle_OP_GuildOpenGuildWindow(const EQApplicationPacket* app)
{
	OpenGuildWindowRequest request;
	if (!ReadRequest(app->pBuffer, app->size, request) || !CanUseGuildBannerWindow(*this) ||
		request.character_id != CharacterID() || request.guild_id != GuildID()) {
		return;
	}

	SendKits(*this, 0xffffffff, true);
	SendModificationToken(*this);
	SendGuildBannerStatus(false);
}

void Client::Handle_OP_GuildBannerKitRequest(const EQApplicationPacket* app)
{
	KitRequest request;
	if (!ReadRequest(app->pBuffer, app->size, request) || !CanUseGuildBannerWindow(*this) || request.character_id != CharacterID() ||
		request.owned_count > MaxOwnedKits || request.owned_only > 1) {
		return;
	}

	// The supplied item IDs only optimize the stock client list. Availability comes from server inventory.
	SendKits(*this, request.category_mask, request.owned_only != 0);
	SendModificationToken(*this);
}

void Client::Handle_OP_GuildBannerStatusRequest(const EQApplicationPacket* app)
{
	StatusRequest request;
	if (ReadRequest(app->pBuffer, app->size, request) && request.character_id == CharacterID() && request.guild_id == GuildID()) {
		SendGuildBannerStatus(false, true);
	}
}

void Client::Handle_OP_GuildBannerSave(const EQApplicationPacket* app)
{
	SaveRequest request;
	if (!ReadRequest(app->pBuffer, app->size, request) || !CanUseGuildBannerWindow(*this) || request.character_id != CharacterID()) {
		return;
	}

	const GuildBanner::Design design{
		request.background, request.emblem,
		request.background_color & RGBMask, request.emblem_color & RGBMask
	};
	GuildBanners::SaveDesign(*this, design, request.token_id);
}

void Client::Handle_OP_GuildBannerPlant(const EQApplicationPacket* app)
{
	PlantRequest request;
	if (ReadRequest(app->pBuffer, app->size, request) && CanUseGuildBannerWindow(*this) && request.list_row <= 1 && request.reapply <= 1) {
		// Actor coordinates are advisory. The runtime uses this client session's position.
		GuildBanners::Plant(*this, request.kit_id, request.reapply != 0);
	}
}

void Client::Handle_OP_GuildBannerRemove(const EQApplicationPacket* app)
{
	RemoveRequest request;
	if (ReadRequest(app->pBuffer, app->size, request) && CanUseGuildBannerWindow(*this) &&
		request.marker == GuildBanner::InvalidKitID && request.guild_id == GuildID()) {
		GuildBanners::Remove(*this);
	}
}
