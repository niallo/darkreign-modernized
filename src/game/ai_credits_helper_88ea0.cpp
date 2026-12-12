// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x88ea0, 0x88f21) (129 bytes).
// Original source unit clue: D:\Dev\Projects\DarkReign\Ai.c (line 590, plus inlined
// team-validity check at line 603).
// Queue symbol provenance: @credits_helper_07@4 (symmetric with @Ai_EnableTeam@4 at 0x88e20).

#include "retail_strings.h"
#include "team_data.h"

struct AiTeam;

extern "C" {
extern AiTeam **creditTeams; // RVA 0x1eb7e8 (AI_map, starts with AiTeam *team[9])
extern int g_aiActiveTeamFlags[];         // RVA 0x318a60 (AI active team flags)

// Externally bound retail .data string symbols (verified via DR_ASSERT_AT).
extern const char g_aiDisableTeamAssertExpr[];     // RVA 0x1ebdec ("(team >= 0) && (team < TEAM_MAXTEAMS)")
extern const char g_aiDisableTeamSourceFilePath[]; // RVA 0x1ebe14 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiTeamValidAssertExpr[];       // RVA 0x1ebe34 ("(team >= 0) && (team < TEAM_MAXTEAMS)")
extern const char g_aiTeamValidSourceFilePath[];   // RVA 0x1ebe5c ("D:\\Dev\\Projects\\DarkReign\\Ai.c")

void __fastcall Game_Assert(int line, const char *file, const char *expr);
}

static inline int Ai_IsTeamValid(int team) {
    if (team < 0 || team >= 9)
        DR_ASSERT_AT(603, g_aiTeamValidSourceFilePath, g_aiTeamValidAssertExpr, "(team >= 0) && (team < TEAM_MAXTEAMS)");
    return creditTeams[team] && g_teamData[team].type == 2;
}

extern "C" int __fastcall Ai_DisableTeam(int team) {
    if (team < 0 || team >= 9)
        DR_ASSERT_AT(590, g_aiDisableTeamSourceFilePath, g_aiDisableTeamAssertExpr, "(team >= 0) && (team < TEAM_MAXTEAMS)");
    if (Ai_IsTeamValid(team) && g_aiActiveTeamFlags[team] == 1) {
        g_aiActiveTeamFlags[team] = 0;
        return 1;
    }
    return 0;
}
