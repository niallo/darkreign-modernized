#include "dr_types.h"
// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// Target span: RVA [0x802e0, 0x80384) (164 bytes), source unit Endcond.c.
// Queue symbol provenance: @provisional_sub_802e0@0.
// Semantic name: Endcond_InitTeamCounts (original symbol name unresolved).
// Called during scenario startup from Tactics_LoadScenario (RVA 0xeba0).
// Initializes per-team unit and building counts from g_teamData and
// g_buildingList, then computes per-team enemy (all other teams) totals.

#include "building_full.h"
#include "team_data_full.h"

static inline int endcondTeamUnitCount(int team) {
    return *reinterpret_cast<int *>(g_teamData[team].unknownE0 + 68);
}

extern "C" {

extern Building *g_buildingList;               // RVA 0x31792c
extern int g_endcondTeamBuildingCounts[9];     // RVA 0x318ad0
extern int g_endcondEnemyUnitCounts[9];        // RVA 0x318b00
extern int g_endcondTeamUnitCounts[9];         // RVA 0x318b30
extern int g_endcondEnemyBuildingCounts[9];    // RVA 0x318b60

void __fastcall Endcond_InitTeamCounts()
{
    int team;
    int otherTeam;
    Building *building;

    for (team = 0; team < 9; team++) {
        g_endcondTeamBuildingCounts[team] = 0;
        g_endcondTeamUnitCounts[team] = endcondTeamUnitCount(team);
    }

    for (building = g_buildingList; building != 0; building = building->nextGlobal) {
        g_endcondTeamBuildingCounts[building->team]++;
    }

    for (team = 0; team < 9; team++) {
        g_endcondEnemyUnitCounts[team] = 0;
        g_endcondEnemyBuildingCounts[team] = 0;
        for (otherTeam = 0; otherTeam < 9; otherTeam++) {
            if (otherTeam != team) {
                g_endcondEnemyUnitCounts[team] += g_endcondTeamUnitCounts[otherTeam];
                g_endcondEnemyBuildingCounts[team] += g_endcondTeamBuildingCounts[otherTeam];
            }
        }
    }
}

} // extern "C"
