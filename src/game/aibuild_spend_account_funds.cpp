// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x89a80, 0x89b9a) (282 bytes).
// Target symbol: @Aibuild_SpendAccountFunds@12 (profile: vc42-squad).
// Original source unit clue: D:\Dev\Projects\DarkReign\Ai.c (lines 1204-1209, plus inlined
// credit-deduction helper at line 1370).

#include "retail_strings.h"

enum {
    TEAM_MAXTEAMS = 9,
    AIBUILD_MAX_ACCOUNTS = 32
};

struct AiTeamCreditView {
    int teamIndex;                     // +0x00: team index
    int active;                        // +0x04: non-zero when AI team is active
    unsigned char pad08[0xf8 - 0x08];
    int credit[AIBUILD_MAX_ACCOUNTS];  // +0xf8: aibuild.credit[0..31]
};

extern "C" {
extern AiTeamCreditView **creditTeams; // RVA 0x1eb7e8

// Retail source path copies in .data (already bound in config/bindings.json).
extern const char retail_source_path_001ec5dc[]; // RVA 0x1ec5dc ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char retail_source_path_001ec624[]; // RVA 0x1ec624 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char retail_source_path_001ec654[]; // RVA 0x1ec654 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char retail_source_path_001ec694[]; // RVA 0x1ec694 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char retail_source_path_001ec6c0[]; // RVA 0x1ec6c0 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char retail_source_path_001ec6f8[]; // RVA 0x1ec6f8 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char retail_source_path_001ec8a0[]; // RVA 0x1ec8a0 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")

// Retail assertion condition strings in .data (proposed bindings).
extern const char g_aibuildSpendAssertTheTeam[];      // RVA 0x1ec5d0 ("the_team")
extern const char g_aibuildSpendAssertTotalCredits[]; // RVA 0x1ec5fc ("the_team->aibuild.credit[0] >= credits")
extern const char g_aibuildSpendAssertAccountMin[];   // RVA 0x1ec644 ("account >= 0")
extern const char g_aibuildSpendAssertAccountMax[];   // RVA 0x1ec674 ("account < AIBUILD_MAX_ACCOUNTS")
extern const char g_aibuildSpendAssertTeamMin[];      // RVA 0x1ec6b4 ("team >= 0")
extern const char g_aibuildSpendAssertTeamMax[];      // RVA 0x1ec6e0 ("team < TEAM_MAXTEAMS")
extern const char g_aibuildSpendAssertCreditsBound[]; // RVA 0x1ec878 ("credits <= the_team->aibuild.credit[0]")

void __fastcall Game_Assert(int line, const char *file, const char *expr);       // RVA 0x28740
void __fastcall sub_4e9a0(int teamIndex, int credits);           // RVA 0x4e9a0 (claimed @sub_4e9a0@8)
}

static inline void Ai_DeductCreditsFromTeam(int teamIndex, int credits) {
    AiTeamCreditView *the_team = creditTeams[teamIndex];
    if (!the_team || !the_team->active)
        return;
    if (!(credits <= the_team->credit[0]))
        DR_ASSERT_FILE_AT(1370, retail_source_path_001ec8a0, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                          g_aibuildSpendAssertCreditsBound, "credits <= the_team->aibuild.credit[0]");
    sub_4e9a0(teamIndex, credits);
}

extern "C" void __fastcall Aibuild_SpendAccountFunds(int team, int account, int credits) {
    AiTeamCreditView *the_team = creditTeams[team];
    if (!the_team)
        DR_ASSERT_FILE_AT(1204, retail_source_path_001ec5dc, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                          g_aibuildSpendAssertTheTeam, "the_team");
    if (!(the_team->credit[0] >= credits))
        DR_ASSERT_FILE_AT(1205, retail_source_path_001ec624, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                          g_aibuildSpendAssertTotalCredits, "the_team->aibuild.credit[0] >= credits");
    if (!(account >= 0))
        DR_ASSERT_FILE_AT(1206, retail_source_path_001ec654, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                          g_aibuildSpendAssertAccountMin, "account >= 0");
    if (!(account < AIBUILD_MAX_ACCOUNTS))
        DR_ASSERT_FILE_AT(1207, retail_source_path_001ec694, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                          g_aibuildSpendAssertAccountMax, "account < AIBUILD_MAX_ACCOUNTS");
    if (!(team >= 0))
        DR_ASSERT_FILE_AT(1208, retail_source_path_001ec6c0, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                          g_aibuildSpendAssertTeamMin, "team >= 0");
    if (!(team < TEAM_MAXTEAMS))
        DR_ASSERT_FILE_AT(1209, retail_source_path_001ec6f8, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                          g_aibuildSpendAssertTeamMax, "team < TEAM_MAXTEAMS");

    if (account == 0) {
        Ai_DeductCreditsFromTeam(the_team->teamIndex, credits);
    } else {
        the_team->credit[account] -= credits;
        the_team->credit[0] -= credits;
    }
}
