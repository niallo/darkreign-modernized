// GOG 2.1.0.46 DKREIGN.EXE RVA [0x88f80, 0x88ff6) (118 B), Ai.c.
// Queue/existing binding: @Ai_IsTeamActive@4 (legacy alias @provisional_sub_88f80@4).
#include "retail_strings.h"
#include "team_data.h"

struct AiTeam;

extern "C" {
extern AiTeam **creditTeams;
extern int g_aiActiveTeamFlags[];
extern const char g_aiTeamActiveSourceFilePath[], g_aiTeamActiveAssertExpr[];
extern const char g_aiTeamValidSourceFilePath[], g_aiTeamValidAssertExpr[];
void __fastcall Game_Assert(int line, const char *file, const char *expr);
}

extern "C" int __fastcall Ai_IsTeamActive(int team) {
    if (team < 0 || team >= 9)
        DR_ASSERT_AT(615, g_aiTeamActiveSourceFilePath, g_aiTeamActiveAssertExpr, "(team >= 0) && (team < TEAM_MAXTEAMS)");
    if (team < 0 || team >= 9)
        DR_ASSERT_AT(603, g_aiTeamValidSourceFilePath, g_aiTeamValidAssertExpr, "(team >= 0) && (team < TEAM_MAXTEAMS)");
    if (creditTeams[team] && g_teamData[team].type == 2 && g_aiActiveTeamFlags[team] == 1)
        return 1;
    return 0;
}
