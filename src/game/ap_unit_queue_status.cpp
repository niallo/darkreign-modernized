// Clean-room reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x368a0, 0x36b70) (720 bytes).
// Provisional retail identity: provisional_sub_368a0 (ap.c).
// Descriptive name only: the original external symbol name is unknown.
// Compiler profile: vc42-squad.

#include "building_id.h"
#include "genllist_types.h"

struct ApRefNode {
    union {
        ApRefNode *next;
        BuildId reference;
    };
};

struct ApEntry {
    BuildId building;
    GenList *upflist;
    int usersetprimary;
    int allpaused;
    int primarypaused;
    GenList *pausedlist;
};

extern "C" {
extern int g_viewTeam;
extern ApEntry apEntries[][200];

int __fastcall provisional_sub_64100(BuildId *ref);
int __fastcall BuildId_GetId(BuildId *ref);
void __fastcall provisional_sub_6ac30(GenList *list);
ApRefNode *__fastcall GLL_GetCurrentReference(GenList *list);
void __fastcall provisional_sub_6ae90(GenList *list);

// Unbound direct callees in line.c / build queue (RVAs 0x6e220 and 0x6e230).
int __fastcall BuildQueue_GetUnitTypeCount(int unitTypeId);
int __fastcall BuildQueue_CountForBuilding(int unitTypeId, int buildingId);
}

static inline Building *Ap_GetPrimaryBuilding(int team, int unitTypeId) {
    BuildId *ref = &apEntries[team][unitTypeId].building;
    if (provisional_sub_64100(ref))
        return BuildId_Get(ref);
    return 0;
}

static inline int Ap_ListContainsBuilding(GenList *list, int id) {
    if (!list)
        return 0;

    provisional_sub_6ac30(list);
    while (!GLL_OffRight(list)) {
        ApRefNode *node = GLL_GetCurrentReference(list);
        if (BuildId_GetId(&node->reference) == id)
            return 1;
        provisional_sub_6ae90(list);
    }
    return 0;
}

static inline int Ap_IsUnitPaused(Building *building, int unitTypeId) {
    if (!building)
        return apEntries[g_viewTeam][unitTypeId].allpaused;

    Building *primary = Ap_GetPrimaryBuilding(g_viewTeam, unitTypeId);
    if (primary && primary->id == building->id)
        return apEntries[g_viewTeam][unitTypeId].primarypaused;

    return Ap_ListContainsBuilding(apEntries[g_viewTeam][unitTypeId].pausedlist, building->id);
}

extern "C" void __fastcall Ap_GetUnitQueueStatus(
    Building *building,
    int unitTypeId,
    int *outCount,
    int *outPaused)
{
    if (!building) {
        *outCount = BuildQueue_GetUnitTypeCount(unitTypeId);
        *outPaused = Ap_IsUnitPaused(0, unitTypeId);
        return;
    }

    Building *primary = Ap_GetPrimaryBuilding(g_viewTeam, unitTypeId);
    if (primary && building->id == primary->id) {
        *outCount = BuildQueue_CountForBuilding(unitTypeId, -1);
        *outPaused = Ap_IsUnitPaused(primary, unitTypeId);
    } else {
        *outCount = BuildQueue_CountForBuilding(unitTypeId, building->id);
        *outPaused = Ap_IsUnitPaused(building, unitTypeId);
    }
}
