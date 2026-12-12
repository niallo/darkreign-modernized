// LP64 override for src/igievnt_handle_building_shift_l.cpp (IgiEvnt_HandleBuildingShiftL).
// Uses LP64 SquadMember::destinationBuilding offset (488 instead of i386 0x170).

#include "building_full.h"

struct IgiShiftLUnit {
    unsigned char unknown00[488];       // LP64: SquadMember::destinationBuilding @ 488
    BuildingIdSlot destinationBuilding;
};

struct UnitListIterator {
    unsigned storage[16];
};

struct BuildTeamIterator {
    unsigned storage[16];
};

extern "C" {
extern UnitList g_igiSelectedUnits;        // RVA 0x343cfc
extern Building *g_igiSelectedBuilding;    // RVA 0x343d84

Building *__fastcall BuildId_Get(BuildingIdSlot *ref);                        // RVA 0x64160
void __fastcall provisional_sub_6b7d0(UnitListIterator *iter, const UnitList *list); // RVA 0x6b7d0
IgiShiftLUnit *__fastcall provisional_Iterate_06b7e0(UnitListIterator *iter);      // RVA 0x6b7e0
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iter, int team, int relationshipMask); // RVA 0x6bf30
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iter);         // RVA 0x6c0a0
void __fastcall Orders_QueueCommand47(int team, int buildingId);              // RVA 0xd5060
}

static inline Building *GetSelectedFriendlyBuilding(void) {
    if (g_igiSelectedBuilding && g_igiSelectedBuilding->team == g_viewTeam) {
        return g_igiSelectedBuilding;
    }
    return 0;
}

static inline Building *FindSelectedUnitDestinationBuilding(UnitListIterator *iter) {
    provisional_sub_6b7d0(iter, &g_igiSelectedUnits);
    IgiShiftLUnit *unit;
    while ((unit = provisional_Iterate_06b7e0(iter)) != 0) {
        Building *building = BuildId_Get(&unit->destinationBuilding);
        if (building) {
            return building;
        }
    }
    return 0;
}

extern "C" void __fastcall IgiEvnt_HandleBuildingShiftL(void) {
    union {
        UnitListIterator units;
        BuildTeamIterator buildings;
    } iter;

    Building *selected = GetSelectedFriendlyBuilding();
    if (selected &&
        g_igiSelectedBuilding->type->resources[0].unknown08[1] > 0) {
        Orders_QueueCommand47(g_viewTeam, g_igiSelectedBuilding->id);
        return;
    }

    Building *target = FindSelectedUnitDestinationBuilding(&iter.units);
    if (target) {
        Orders_QueueCommand47(g_viewTeam, target->id);
        return;
    }

    BuildTeamIterator_Start(&iter.buildings, g_viewTeam, 0);
    Building *bestBuilding = 0;
    int bestAmount = 0;
    Building *building;
    while ((building = BuildTeamIterator_Next(&iter.buildings)) != 0) {
        if (building->type->resources[0].unknown08[1] > 0 &&
            building->resources[0].amount > bestAmount) {
            bestBuilding = building;
            bestAmount = building->resources[0].amount;
        }
    }
    if (bestBuilding) {
        Orders_QueueCommand47(g_viewTeam, bestBuilding->id);
    }
}
