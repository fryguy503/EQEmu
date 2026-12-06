#ifndef EQEMU_ZONE_FELLOWSHIP_H
#define EQEMU_ZONE_FELLOWSHIP_H

#include "../common/fellowship.h"

#include <string>
#include <vector>

class Client;

class FellowshipManager {
public:
	static void OnClientEnterZone(Client* client);
	static void OnClientDisconnect(Client* client);

	static bool CreateFellowship(Client* leader);
	static bool InviteMember(Client* leader, Client* invitee);
	static bool AcceptInvite(Client* invitee);
	static bool AddMember(Client* leader, Client* invitee);
	static bool LeaveFellowship(Client* client);
	static bool EndFellowship(Client* leader);
	static bool RemoveMember(Client* leader, uint32 character_id);
	static bool PromoteMember(Client* leader, uint32 character_id);
	static bool UpdateMOTD(Client* client, const std::string& motd);
	static bool IsClientInFellowship(Client* client, uint32 fellowship_id);
	static uint32 GetClientFellowshipID(Client* client);
	static bool SendFellowshipMessage(Client* sender, uint8 language, uint8 lang_skill, const char* message);
	static bool ToggleExpSharing(Client* client, uint32 character_id);
	static void BankKillVitality(Client* client, uint64 normal_exp, uint64 aa_exp);
	static bool ApplyVitalityToKillExperience(Client* client, uint64& normal_exp, uint64& aa_exp, uint64 normal_bonus_limit, uint64 aa_bonus_limit);
	static bool GetVitality(Client* client, uint64& normal_vitality, uint64& normal_cap, uint64& aa_vitality, uint64& aa_cap);
	static bool RefreshClientVitality(Client* client, bool send_window = true);
	static void SendVitalityUpdate(Client* client);
	static bool GetActiveCamp(Client* client, EQ::Fellowship::ActiveCamp& camp);
	static bool CreateCamp(Client* client, uint32 camp_type_or_item_id);
	static bool CreateCampByNameOrID(Client* client, const std::string& camp_name_or_id);
	static bool DestroyCamp(Client* client);
	static void Process();
	static void SendCampList(Client* client, uint32 category, bool show_all);

	static void SendFellowshipWindow(Client* client, uint32 previous_fellowship_id = 0);
	static void SendFellowshipWindowToOnlineMembers(uint32 fellowship_id);

private:
	static bool ValidateInvite(Client* leader, Client* invitee, bool notify_leader);
	static EQ::Fellowship::Member BuildMember(Client* client, uint32 fellowship_id, uint8 rank, uint32 joined_at);
	static bool IsLeader(const EQ::Fellowship::Member& member);
	static void SendNativeInvite(Client* leader, Client* invitee);
	static void SendEmptyFellowshipPacket(Client* client, uint32 fellowship_id);
	static void SendInferredFellowshipPacket(Client* client, const EQ::Fellowship::Fellowship& fellowship, const std::vector<EQ::Fellowship::Member>& members);
	static std::string BuildMemberListWindowText(const EQ::Fellowship::Fellowship& fellowship, const std::vector<EQ::Fellowship::Member>& members);
};

#endif
