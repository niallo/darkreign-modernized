// Clean-room recovery of GOG 2.1.0.46 DKREIGN.EXE [0x1e20, 0x1ea6) (134 B)
// Queue symbol: provisional_sub_1e20
// Source clue: D:\Dev\Projects\DarkReign\Team.c line 207
//   assert: "team>=0 && team<TEAM_MAXTEAMS"
#include "retail_strings.h"
#include "team_data_full.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *cond);
extern char g_teamInitCondition[];
extern char retail_source_path_001c23a4[];
}

extern "C" void __fastcall Team_SetDefaultBehaviour(
    int team, int tenacity, int selfPreservation, int autonomy) {
    if (team < 0 || team >= 9) {
        DR_ASSERT_FILE_AT(207, retail_source_path_001c23a4,
                          "D:\\Dev\\Projects\\DarkReign\\Team.c",
                          g_teamInitCondition,
                          "team>=0 && team<TEAM_MAXTEAMS");
    }

    if (tenacity < 0) {
        tenacity = 0;
    }
    if (tenacity > 2) {
        tenacity = 2;
    }
    g_teamData[team].defaultTenacity = tenacity;

    if (selfPreservation <= 0) {
        selfPreservation = 0;
    }
    if (selfPreservation >= 2) {
        selfPreservation = 2;
    }
    g_teamData[team].defaultSelfPreservation = selfPreservation;

    if (autonomy <= 0) {
        autonomy = 0;
    }
    if (autonomy >= 2) {
        autonomy = 2;
    }
    g_teamData[team].defaultAutonomy = autonomy;
}
