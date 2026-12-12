// GOG 2.1.0.46 DKREIGN.EXE RVA 0xcf770, 208 retail bytes.
// Original function name unknown (queue provenance: provisional_sub_cf770).
#include "file_record.h"
#include "orders_payload_views.h"
#include "team_data.h"

namespace {
struct GiveCreditsPayload {
    unsigned char targetTeam;
    int credits;
};
} // namespace

extern "C" {
extern int g_viewTeam;                       // RVA 0x34d664
extern void *g_msgOrdGivenCredits;           // RVA 0x31839c
extern void *g_msgGaveCredits;               // RVA 0x3183a0

void __fastcall provisional_Team_c_routine_at_0x1ca0(int team, int delta);             // RVA 0x1ca0
const char *__fastcall provisional_sub_23d0(int team);           // RVA 0x23d0
void __cdecl GameMsg_PostFormatted(void *msg, ...);             // RVA 0x63960
int __cdecl Effect_PlayFormattedAt(void *msg, int x, int y, ...); // RVA 0x639e0
void __fastcall AiBuild_AdjustTeamCredits(int team, int delta); // RVA 0x89d40
void __fastcall Ai_SpendRepairCredits(int team, int credits);   // RVA 0x89d70

// FileRecord::flags (+6) is the donor team index, payload[0] (+8) is the
// recipient team index, and payload+4 (+0xc) is the requested credit amount.
// TeamData::value24C/value250 (+0x24c/+0x250) provide the notification map
// coordinates (same fields as Orders_ApplyRelationship at 0xcfa00).
void __fastcall Orders_ApplyGiveCredits(FileRecord *command) {
    int credits = ORDERS_PAYLOAD(GiveCreditsPayload, command).credits > 0
        ? ORDERS_PAYLOAD(GiveCreditsPayload, command).credits : 0;
    ORDERS_PAYLOAD(GiveCreditsPayload, command).credits = credits;

    int transfer = g_teamData[command->flags].funds;
    if (transfer >= credits) {
        transfer = credits;
    }

    provisional_Team_c_routine_at_0x1ca0(command->flags, -transfer);
    Ai_SpendRepairCredits(command->flags, transfer);
    provisional_Team_c_routine_at_0x1ca0(ORDERS_PAYLOAD(GiveCreditsPayload, command).targetTeam, transfer);
    AiBuild_AdjustTeamCredits(ORDERS_PAYLOAD(GiveCreditsPayload, command).targetTeam, transfer);

    if (g_viewTeam == ORDERS_PAYLOAD(GiveCreditsPayload, command).targetTeam) {
        int sender = command->flags;
        Effect_PlayFormattedAt(
            g_msgOrdGivenCredits,
            g_teamData[sender].value24C,
            g_teamData[sender].value250,
            transfer,
            provisional_sub_23d0(sender));
    } else if (command->flags == g_viewTeam) {
        GameMsg_PostFormatted(
            g_msgGaveCredits,
            transfer,
            provisional_sub_23d0(ORDERS_PAYLOAD(GiveCreditsPayload, command).targetTeam));
    }
}
}
