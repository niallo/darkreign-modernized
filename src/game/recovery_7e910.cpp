// LP64 override for src/recovery_7e910.cpp (Endcond_CheckTeamNonCombatBuildingsRemaining).
// Uses canonical LP64 Building / BuildingType (building_full.h).

#include "building_full.h"

struct EndcondTeamBuildingPercentParam {
    int unknown00;
    int targetTeam;
    int percent;
};

extern "C" {
extern Building *g_buildingList;
extern int g_endcondTeamBuildingCounts[9];

int __fastcall Endcond_CheckTeamNonCombatBuildingsRemaining(int team, EndcondTeamBuildingPercentParam *condition) {
    int targetTeam = condition->targetTeam;
    int count = 0;
    int threshold = (g_endcondTeamBuildingCounts[targetTeam] * condition->percent) / 100;
    Building *building = g_buildingList;

    (void)team;
    while (building != 0) {
        if (building->team == targetTeam) {
            int slot;
            for (slot = 0; slot < 5; slot++) {
                if (building->type->resources[slot].rateFlag > 0) {
                    break;
                }
            }
            if (slot == 5) {
                count++;
            }
        }
        building = building->nextGlobal;
    }

    return count <= threshold;
}
}
