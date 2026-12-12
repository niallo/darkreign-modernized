// GOG 2.1.0.46 DKREIGN.EXE decoded [0xd0020, 0xd0124) (260 bytes).
// Orders.c (lines 1895..1905): Orders_HandleTeamLeave.
// Queue provenance: provisional_sub_d0020.
// Handles a team-leave order packet: logs the departure, switches g_runMode
// when the local view team is leaving, otherwise removes any player network
// slot and either clears/marks the team inactive or hands it over to AI.

#include "file_record.h"
#include "game_report.h"
#include "retail_strings.h"
#include "team_data_full.h"

namespace {

struct OrdersTeamLeavePayload {
    int runMode;
    int disableTeam;
};

} // namespace

extern "C" {

extern int g_viewTeam; // RVA 0x34d664
extern int g_runMode;  // RVA 0x34e60c

// Externally bound retail .data string literals in Orders.c
extern const char g_ordersTeamLeavingSourcePath[]; // RVA 0x1fc650
extern const char g_ordersTeamLeavingFormat[];     // RVA 0x1fc674
extern const char g_ordersPlayerQuitSourcePath[];  // RVA 0x1fc690
extern const char g_ordersPlayerQuitMessage[];     // RVA 0x1fc6b4
extern const char g_ordersTeamLeftSourcePath[];    // RVA 0x1fc6d4
extern const char g_ordersTeamLeftFormat[];        // RVA 0x1fc6f8

int __fastcall NetSlot_ForTeam(int team);          // RVA 0x1901f0
int __fastcall NetSlot_IsPlayer(int slot);         // RVA 0x18ff00
void __fastcall NetSlot_RemovePlayer(int slot);    // RVA 0x1901c0
void __fastcall Ai_BootTeam(int team);             // RVA 0x887f0

void __fastcall Orders_HandleTeamLeave(FileRecord *command)
{
    g_reportFile = DR_STR(g_ordersTeamLeavingSourcePath, "D:\\Dev\\Projects\\DarkReign\\Orders.c");
    g_reportLine = 1895;
    Game_Report(4, DR_STR(g_ordersTeamLeavingFormat, "Team %d is leaving the game"), command->flags);

    if (command->flags == g_viewTeam) {
        g_reportFile = DR_STR(g_ordersPlayerQuitSourcePath, "D:\\Dev\\Projects\\DarkReign\\Orders.c");
        g_reportLine = 1899;
        Game_Report(4, DR_STR(g_ordersPlayerQuitMessage, "Player wants to quit the game"));
        g_runMode = reinterpret_cast<const OrdersTeamLeavePayload *>(command->payload)->runMode;
        return;
    }

    g_reportFile = DR_STR(g_ordersTeamLeftSourcePath, "D:\\Dev\\Projects\\DarkReign\\Orders.c");
    g_reportLine = 1905;
    Game_Report(4, DR_STR(g_ordersTeamLeftFormat, "Team %d has left the game"), command->flags);

    if (NetSlot_IsPlayer(NetSlot_ForTeam(command->flags))) {
        NetSlot_RemovePlayer(NetSlot_ForTeam(command->flags));
    }

    if (reinterpret_cast<const OrdersTeamLeavePayload *>(command->payload)->disableTeam) {
        g_teamData[command->flags].unknown11c[0] = 1;
        g_teamData[command->flags].type = 0;
    } else {
        Ai_BootTeam(command->flags);
    }
}

} // extern "C"
