// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x88f30, 0x88f7e) (78 bytes).
// Original source unit: D:\Dev\Projects\DarkReign\Ai.c (assert at line 603).
// Queue symbol provenance: provisional_sub_88f30.
// Semantic name: Ai_IsTeamValid (matches inlined helper in src/ai_team_action.cpp).
// Validates that `team` is in `[0, 9)`, then returns 1 iff the team has an
// allocated AI team record (`aibuildWeightCreditTeams[team] != 0`) and its
// TeamData type equals 2 (AI-controlled team).

#include "retail_strings.h"
#include "team_data.h"

struct AiTeam;

extern "C" {
extern AiTeam **creditTeams;        // RVA 0x1eb7e8 (AI_map team table)
extern const char g_aiTeamValidAssertExpr[];     // RVA 0x1ebe34 ("(team >= 0) && (team < TEAM_MAXTEAMS)")
extern const char g_aiTeamValidSourceFilePath[]; // RVA 0x1ebe5c ("D:\\Dev\\Projects\\DarkReign\\Ai.c")

void __fastcall Game_Assert(int line, const char *file, const char *expr);
}

extern "C" int __fastcall Ai_IsTeamValid(int team) {
    if (team < 0 || team >= 9) {
        DR_ASSERT_AT(603, g_aiTeamValidSourceFilePath, g_aiTeamValidAssertExpr, "(team >= 0) && (team < TEAM_MAXTEAMS)");
    }
    if (!creditTeams[team]) {
        return 0;
    }
    return g_teamData[team].type == 2;
}
