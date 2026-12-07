#pragma once

#include "common/eq_packet_structs.h"
#include "common/eq_stream_intf.h"
#include "common/guild_banner.h"
#include "common/patches/rof2.h"
#include "common/patches/rof2_structs.h"
#include "common/patches/titanium.h"
#include "common/races.h"
#include "cppunit/cpptest.h"

#include <bit>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <vector>

class GuildBannerSpawnProtocolTest : public Test::Suite {
public:
	GuildBannerSpawnProtocolTest()
	{
		TEST_ADD(GuildBannerSpawnProtocolTest::GuildBannerSpawnWireIncludesOnlyTheRoF2Tail);
	}

private:
	class CaptureStream final : public EQStreamInterface {
	public:
		std::vector<std::unique_ptr<EQApplicationPacket>> packets;
		void QueuePacket(const EQApplicationPacket* packet, bool = true) override { packets.emplace_back(packet->Copy()); }
		void FastQueuePacket(EQApplicationPacket** packet, bool = true) override { packets.emplace_back(*packet); *packet = nullptr; }
		EQApplicationPacket* PopPacket() override { return nullptr; }
		void Close() override {}
		void ReleaseFromUse() override {}
		void RemoveData() override {}
		std::string GetRemoteAddr() const override { return {}; }
		uint32 GetRemoteIP() const override { return 0; }
		uint16 GetRemotePort() const override { return 0; }
		bool CheckState(EQStreamState state) override { return state == ESTABLISHED; }
		std::string Describe() const override { return "Guild Banner spawn capture"; }
		EQStreamState GetState() override { return ESTABLISHED; }
		void SetOpcodeManager(OpcodeManager**) override {}
		OpcodeManager* GetOpcodeManager() const override { return nullptr; }
		Stats GetStats() const override { return {}; }
		void ResetStats() override {}
		EQStreamManagerInterface* GetManager() const override { return nullptr; }
	};

	void GuildBannerSpawnWireIncludesOnlyTheRoF2Tail()
	{
		Spawn_Struct spawn{};
		std::strcpy(spawn.name, "Test_Guild_Banner");
		spawn.spawnId = 123;
		spawn.NPC = 1;
		spawn.bodytype = 1;
		spawn.race = Race::Banner2;
		spawn.size = GuildBanner::RuntimeNPCSize;
		spawn.banner_pattern_background = 16;
		spawn.banner_pattern_emblem = 58;
		spawn.banner_tint_background = 0x00123456;
		spawn.banner_tint_emblem = 0x00654321;

		const auto encode = [&](StructStrategy& strategy, bool banner) {
			spawn.is_guild_banner = banner;
			auto* packet = new EQApplicationPacket(OP_ZoneSpawns, sizeof(spawn));
			std::memcpy(packet->pBuffer, &spawn, sizeof(spawn));
			auto stream = std::make_shared<CaptureStream>();
			strategy.Encode(&packet, stream, true);
			if (packet != nullptr || stream->packets.size() != 1) {
				delete packet;
				throw std::runtime_error("Expected one encoded NPC spawn");
			}
			return std::move(stream->packets.front());
		};
		const auto read_uint32 = [](const unsigned char* data) {
			uint32 value;
			std::memcpy(&value, data, sizeof(value));
			return value;
		};

		RoF2::Strategy rof2;
		const auto ordinary = encode(rof2, false);
		const auto banner = encode(rof2, true);
		TEST_ASSERT_EQUALS(OP_ZoneEntry, banner->GetOpcode());
		// Interactive block (53 fixed bytes and three empty strings), then four tail values.
		TEST_ASSERT_EQUALS(ordinary->size + 53 + 3 + 16, banner->size);
		const auto other_data = std::strlen(spawn.name) + 1 + sizeof(uint32) + sizeof(uint8) + sizeof(float) +
			sizeof(uint8) + sizeof(RoF2::structs::Spawn_Struct_Bitfields);
		TEST_ASSERT_EQUALS(0u, static_cast<unsigned>(ordinary->pBuffer[other_data] & 0x04));
		TEST_ASSERT_EQUALS(4u, static_cast<unsigned>(banner->pBuffer[other_data] & 0x04));
		const auto interactive_type = other_data + 1 + 2 * sizeof(float) + 3 + 53 - sizeof(uint32);
		TEST_ASSERT_EQUALS(4u, read_uint32(banner->pBuffer + interactive_type));
		// The dedicated model size follows the property count, body type, and appearance fields.
		// The earlier float immediately after the spawn level is melee radius.
		const auto model_size = interactive_type + sizeof(uint32) + 1 + sizeof(uint32) + 7 + 3 * sizeof(uint32) + 4;
		TEST_ASSERT_EQUALS(20.0f, std::bit_cast<float>(read_uint32(banner->pBuffer + model_size)));
		const auto model_race = model_size + sizeof(float) + 1 + 2 * sizeof(float);
		TEST_ASSERT_EQUALS(553u, read_uint32(banner->pBuffer + model_race));
		const auto* tail = banner->pBuffer + banner->size - 16;
		TEST_ASSERT_EQUALS(16u, read_uint32(tail));
		TEST_ASSERT_EQUALS(58u, read_uint32(tail + 4));
		TEST_ASSERT_EQUALS(0xff123456u, read_uint32(tail + 8));
		TEST_ASSERT_EQUALS(0xff654321u, read_uint32(tail + 12));

		Titanium::Strategy titanium;
		const auto legacy_ordinary = encode(titanium, false);
		const auto legacy_banner = encode(titanium, true);
		TEST_ASSERT_EQUALS(legacy_ordinary->size, legacy_banner->size);
		TEST_ASSERT_EQUALS(0, std::memcmp(legacy_ordinary->pBuffer, legacy_banner->pBuffer, legacy_ordinary->size));
	}
};
