// Port LP64 override for src/recovery_4dd90.cpp (Aibuild_ProcessBuildingUpgrades).
// Uses canonical LP64 BuildingType (prereqId @ 632, upgradeType @ 752, cost @ 388)
// and Building (aiAccount/aiCost @ 1128/1132, unknown16c + 512/516 after MapgridBuildingLinks).
#include "building_full.h"

struct AiBuildTeamContext {
    int teamId;
};

struct BuildTeamIterator {
    alignas(8) unsigned char data[0x80];
};

static inline int &buildingAiAccount(Building *b) {
    return *reinterpret_cast<int *>(b->unknown16c + 512);
}

static inline int &buildingAiCost(Building *b) {
    return *reinterpret_cast<int *>(b->unknown16c + 516);
}

extern "C" {
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iter, int teamId, int filter);
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iter);
int __fastcall Building_CheckUpgradeStatus(Building *building);
int __fastcall Aibuild_EvaluatePlan(AiBuildTeamContext *teamContext, int typeId, int flag, int *outPlanSlot, int *outA, int *outB);

void __fastcall Aibuild_ProcessBuildingUpgrades(AiBuildTeamContext *teamContext)
{
    BuildTeamIterator iter;
    int unusedCoord;
    int planSlot;
    Building *building;

    BuildTeamIterator_Start(&iter, teamContext->teamId, 0);
    while ((building = BuildTeamIterator_Next(&iter)) != 0) {
        if (!Building_CheckUpgradeStatus(building)) {
            if (Aibuild_EvaluatePlan(teamContext, building->type->prereqId, 1, &planSlot, &unusedCoord, &unusedCoord)) {
                buildingAiAccount(building) = planSlot;
                buildingAiCost(building) = building->type->upgradeType->cost;
                Build_StartUpgrade(building);
            }
        }
    }
}
}
