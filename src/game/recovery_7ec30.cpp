// LP64 override for src/recovery_7ec30.cpp (Endcond_AllOtherTeamsBuildingsMet, RVA 0x7ec30).
// Uses canonical LP64 Building / BuildingType (building_full.h) and g_teamData[team].unknownE0 + 68 (unitCount).

#include "building_full.h"
#include "team_data.h"

struct EndcondBuildTeamIterator {
    unsigned char opaque[0x40];
};

static inline int teamUnitCount(int team) {
    return *reinterpret_cast<const int *>(g_teamData[team].unknownE0 + 68);
}

extern "C" {
void __fastcall BuildTeamIterator_Start(EndcondBuildTeamIterator *iter, int team, int filter);
Building *__fastcall BuildTeamIterator_Next(EndcondBuildTeamIterator *iter);

int __fastcall Endcond_AllOtherTeamsBuildingsMet(int excludedTeam) {
    int allMet = 1;

    for (int team = 0; team < 8; ++team) {
        int activeCount = 0;
        if (team != excludedTeam) {
            EndcondBuildTeamIterator iter;
            BuildTeamIterator_Start(&iter, team, 0);

            Building *building;
            while ((building = BuildTeamIterator_Next(&iter)) != 0) {
                int slotIndex = 0;
                while (slotIndex < 5) {
                    if (building->type->resources[slotIndex].rateFlag > 0) {
                        if (building->builderUnit != 0) {
                            ++activeCount;
                        }
                        goto nextBuilding;
                    }
                    ++slotIndex;
                }
                allMet = 0;
            nextBuilding:;
            }

            if (teamUnitCount(team) > activeCount) {
                allMet = 0;
                break;
            }
        }
    }

    return allMet != 0 ? 1 : 0;
}
}
