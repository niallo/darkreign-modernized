// Port LP64 override for src/recovery_4e7a0.cpp (Aibuild_DumpCreditAccounts).
// Uses canonical LP64 AiTeam::prespent @ 236, credit[32] @ 248 (matching
// aibuild_update_team.cpp) and g_teamData[teamId].funds (team_data.h).
#include <stddef.h>
#include "retail_strings.h"
#include "game_report.h"
#include "team_data.h"

struct AibuildCreditState {
    int teamId;
    unsigned char unknown04[236 - 4];
    int prespent;            // LP64: 236
    void *accounts;          // LP64: 240
    int credit[32];          // LP64: 248
};

static_assert(offsetof(AibuildCreditState, prespent) == 236, "prespent LP64");
static_assert(offsetof(AibuildCreditState, credit) == 248, "credit LP64");

extern "C" {
extern const char *g_reportFile;
extern int g_reportLine;
extern char retail_source_path_001d8770[], retail_source_path_001d87bc[];
extern char retail_source_path_001d87ec[], retail_source_path_001d882c[];
extern char g_aibuildCreditDumpHeader[], g_aibuildCreditDumpAccount[];
extern char g_aibuildCreditDumpPrespent[], g_aibuildCreditDumpCash[];

void __fastcall Aibuild_DumpCreditAccounts(AibuildCreditState *state)
{
    g_reportFile = DR_STR(retail_source_path_001d8770, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
    g_reportLine = 4417;
    Game_Report(256, DR_STR(g_aibuildCreditDumpHeader, "CreditDump Non Zero Accounts Team %d\n"), state->teamId);
    for (int account = 0; account < 32; ++account) {
        if (state->credit[account]) {
            g_reportLine = 4420;
            g_reportFile = DR_STR(retail_source_path_001d87bc, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
            Game_Report(256, DR_STR(g_aibuildCreditDumpAccount, "   #%d %d\n"), account, state->credit[account]);
        }
    }
    g_reportFile = DR_STR(retail_source_path_001d87ec, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
    g_reportLine = 4423;
    Game_Report(256, DR_STR(g_aibuildCreditDumpPrespent, "   Prespent Allowance %d\n"), state->prespent);
    g_reportFile = DR_STR(retail_source_path_001d882c, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
    g_reportLine = 4424;
    Game_Report(256, DR_STR(g_aibuildCreditDumpCash, "   Actual Cash      %d\n"), g_teamData[state->teamId].funds);
}
}
