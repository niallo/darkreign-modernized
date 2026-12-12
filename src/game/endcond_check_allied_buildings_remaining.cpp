#include "dr_types.h"
// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// Target span: RVA [0x7ead0, 0x7eb69) (153 bytes), source unit Endcond.c.
// Queue symbol provenance: provisional_sub_7ead0.
// Semantic name: Endcond_CheckAlliedBuildingsRemaining (original symbol name unresolved).
// Computes the initial building count across all teams allied with `team`
// (g_teamData[team].relationships[other] == 1), calculates the remaining-building
// threshold `total - (condition->percent * total) / 100`, counts currently alive
// buildings belonging to allied teams, and returns 1 if currentCount <= threshold.

#include "building_full.h"

struct EndcondTeamRecord {
    unsigned char unknown00[0x20];
    int relationships[9];             // +0x20: relationship table (1 == allied)
#ifdef DR_PORT_LP64
    unsigned char unknown44[904 - 0x44];
#else
    unsigned char unknown44[0x274 - 0x44];
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(EndcondTeamRecord) == 904, "EndcondTeamRecord LP64 stride");
#endif

DR_I386_SIZE_CHECK(DrEndcondTeamRecordSizeCheck, sizeof(EndcondTeamRecord) == 0x274);

struct EndcondPercentParam {
    int reserved00;
    int reserved04;
    int percent;                      // +0x08: percentage of buildings destroyed
};

extern "C" {

extern EndcondTeamRecord g_teamData[9];        // RVA 0x3611a0
extern Building *g_buildingList;               // RVA 0x31792c
extern int g_endcondTeamBuildingCounts[9];     // RVA 0x318ad0

int __fastcall Endcond_CheckAlliedBuildingsRemaining(int team, EndcondPercentParam *condition)
{
    int other;
    int totalBuildings = 0;
    int currentCount = 0;
    int threshold;
    Building *building;

    for (other = 0; other < 9; other++) {
        if (g_teamData[team].relationships[other] == 1) {
            totalBuildings += g_endcondTeamBuildingCounts[other];
        }
    }

    threshold = totalBuildings - (condition->percent * totalBuildings) / 100;

    for (building = g_buildingList; building != 0; building = building->nextGlobal) {
        if (g_teamData[team].relationships[building->team] == 1) {
            currentCount++;
        }
    }

    return currentCount <= threshold;
}

} // extern "C"
