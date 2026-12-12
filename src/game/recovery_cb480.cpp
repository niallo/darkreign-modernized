// GOG 2.1.0.46 DKREIGN.EXE: RVA [0xcb480, 0xcb4d5) (85 bytes).
// Queue symbol: provisional_sub_cb480 (Build.c).
// Refreshes fog-of-war building coverage for every building belonging to a team.
#include "retail_strings.h"

struct BuildTeamIterator {
    unsigned char opaque[0x40];
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iter, int team,
                                        int relationshipMask); // RVA 0x6bf30
void *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iter); // RVA 0x6c0a0
void __fastcall Fog_RemoveBuildingCoverage(void *building);       // RVA 0x1cfb0
void __fastcall Fog_AddBuildingCoverage(void *building);          // RVA 0x1b6a0

// Unbound string at RVA 0x1fb698: "team>=0 && team<TEAM_MAXTEAMS"
extern const char g_buildTeamRangeAssertCond[];
extern const char retail_source_path_001fb6b8[]; // RVA 0x1fb6b8
}

extern "C" void __fastcall Build_RefreshTeamFogCoverage(int team)
{
    BuildTeamIterator iter;
    void *building;

    if (team < 0 || team >= 9) {
        DR_ASSERT_AT(5032, retail_source_path_001fb6b8,
                     g_buildTeamRangeAssertCond,
                     "team>=0 && team<TEAM_MAXTEAMS");
    }

    BuildTeamIterator_Start(&iter, team, 0);
    while ((building = BuildTeamIterator_Next(&iter)) != 0) {
        Fog_RemoveBuildingCoverage(building);
        Fog_AddBuildingCoverage(building);
    }
}
