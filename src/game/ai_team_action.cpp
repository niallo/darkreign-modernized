// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x88e20, 0x88ea0) (128 bytes).
// Original source unit clue: D:\Dev\Projects\DarkReign\Ai.c (line 576, plus inlined
// team-validity check at line 603).
// Queue symbol provenance: @provisional_sub_88e20@4 (also bound as @credits_helper_06@4).

#include "retail_strings.h"
#include "team_data.h"

struct AiTeam;

extern "C" {
AiTeam **creditTeams = {}; // RVA 0x1eb7e8 (AI_map, starts with AiTeam *team[9])
extern int g_aiActiveTeamFlags[];         // RVA 0x318a60 (AI active team flags)

// Externally bound retail .data string symbols (verified via DR_ASSERT_AT).
extern const char g_aiTeamRangeAssertExpr[];     // RVA 0x1ebda4 ("(team >= 0) && (team < TEAM_MAXTEAMS)")
extern const char g_aiSourceFilePath[];          // RVA 0x1ebdcc ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiTeamValidAssertExpr[];     // RVA 0x1ebe34 ("(team >= 0) && (team < TEAM_MAXTEAMS)")
extern const char g_aiTeamValidSourceFilePath[]; // RVA 0x1ebe5c ("D:\\Dev\\Projects\\DarkReign\\Ai.c")

void __fastcall Game_Assert(int line, const char *file, const char *expr);
}

static inline int Ai_IsTeamValid(int team) {
    if (team < 0 || team >= 9)
        DR_ASSERT_AT(603, g_aiTeamValidSourceFilePath, g_aiTeamValidAssertExpr, "(team >= 0) && (team < TEAM_MAXTEAMS)");
    return creditTeams[team] && g_teamData[team].type == 2;
}

extern "C" int __fastcall Ai_EnableTeam(int team) {
    if (team < 0 || team >= 9)
        DR_ASSERT_AT(576, g_aiSourceFilePath, g_aiTeamRangeAssertExpr, "(team >= 0) && (team < TEAM_MAXTEAMS)");
    if (Ai_IsTeamValid(team) && !g_aiActiveTeamFlags[team]) {
        g_aiActiveTeamFlags[team] = 1;
        return 1;
    }
    return 0;
}
