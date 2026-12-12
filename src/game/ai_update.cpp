// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x88d20, 0x88e18) (248 bytes).
// Original source unit clue: D:\Dev\Projects\DarkReign\Ai.c (inlined team-validity check
// at line 603 and team-active check at line 615).
// Queue symbol: @Ai_Update@0.

#include "retail_strings.h"
#include "team_data_full.h"

struct AiProfile;

struct AiTeam {
    int number;
    unsigned char unknown04[0x44];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_72_0[64];
#endif
    AiProfile *profile; // +0x48
};

extern "C" {
extern AiTeam **creditTeams; // RVA 0x1eb7e8 (AI_map, starts with AiTeam *team[9])
extern int g_aiActiveTeamFlags[];         // RVA 0x318a60 (AI active team flags)

// Externally bound retail .data string symbols (verified via DR_ASSERT_AT).
extern const char g_aiTeamValidAssertExpr[];       // RVA 0x1ebe34 ("(team >= 0) && (team < TEAM_MAXTEAMS)")
extern const char g_aiTeamValidSourceFilePath[];   // RVA 0x1ebe5c ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiTeamActiveAssertExpr[];      // RVA 0x1ebe7c ("(team >= 0) && (team < TEAM_MAXTEAMS)")
extern const char g_aiTeamActiveSourceFilePath[];  // RVA 0x1ebea4 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")

void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall AiTeam_Update(AiTeam **teams, int teamIndex);  // RVA 0x794c0
void __fastcall provisional_sub_4e360(AiTeam *team);              // RVA 0x4e360 (claimed as @provisional_sub_4e360@4)
}

static inline int Ai_IsTeamValid(int team) {
    if (team < 0 || team >= 9)
        DR_ASSERT_AT(603, g_aiTeamValidSourceFilePath, g_aiTeamValidAssertExpr, "(team >= 0) && (team < TEAM_MAXTEAMS)");
    return creditTeams[team] && g_teamData[team].type == 2;
}

static inline int Ai_IsTeamActive(int team) {
    if (team < 0 || team >= 9)
        DR_ASSERT_AT(615, g_aiTeamActiveSourceFilePath, g_aiTeamActiveAssertExpr, "(team >= 0) && (team < TEAM_MAXTEAMS)");
    return Ai_IsTeamValid(team) && g_aiActiveTeamFlags[team] == 1;
}

extern "C" void __fastcall Ai_Update(void) {
    for (int teamIndex = 0; teamIndex < 8; ++teamIndex) {
        AiTeam *team = creditTeams[teamIndex];
        if (team && g_teamData[teamIndex].type == 2 && Ai_IsTeamActive(team->number)) {
            if (creditTeams[teamIndex]->profile &&
                (!g_teamData[teamIndex].minimapRestricted || g_teamData[teamIndex].minimapRestrictionBypass)) {
                AiTeam_Update(creditTeams, teamIndex);
                provisional_sub_4e360(team);
            }
        }
    }
}
