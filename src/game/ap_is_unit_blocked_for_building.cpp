// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x37270,0x37372).
// Ap_IsUnitBlockedForBuilding is descriptive, not a recovered original spelling.
#include "building_id.h"
#include "genllist_types.h"

// Same 28-byte view used by the adjacent AP status and queue owners.
// Kept local because this worker cannot promote shared declarations.
struct ApQueueEntry {
    BuildId primary;
    GenList *buildings;
    int userSetPrimary;
    int allPaused;
    int primaryPaused;
    GenList *pausedBuildings;
};

extern "C" {
extern ApQueueEntry g_apEntries[][200];                  // RVA 0x332fc0
extern int g_viewTeam;                                 // RVA 0x34d664
int __fastcall provisional_sub_64100(BuildId *reference);      // RVA 0x64100
int __fastcall BuildId_GetId(BuildId *reference);        // RVA 0x641c0
BuildId *__fastcall GLL_GetCurrentReference(GenList *list); // RVA 0x6ab30
void __fastcall provisional_sub_6ac30(GenList *list);          // RVA 0x6ac30
void __fastcall provisional_sub_6ae90(GenList *list);             // RVA 0x6ae90
}

static inline Building *Ap_GetPrimary(int unitType) {
    BuildId *reference = &g_apEntries[g_viewTeam][unitType].primary;
    return provisional_sub_64100(reference) ? BuildId_Get(reference) : 0;
}

static inline int Ap_ContainsPausedBuilding(GenList *list, int buildingId) {
    if (!list)
        return 0;
    provisional_sub_6ac30(list);
    while (!GLL_OffRight(list)) {
        if (BuildId_GetId(GLL_GetCurrentReference(list)) == buildingId)
            return 1;
        provisional_sub_6ae90(list);
    }
    return 0;
}

extern "C" int __fastcall Ap_IsUnitBlockedForBuilding(Building *building, int unitType) {
    if (!building) {
        return g_apEntries[g_viewTeam][unitType].allPaused;
    }

    Building *primary = Ap_GetPrimary(unitType);
    if (primary && primary->id == building->id) {
        return g_apEntries[g_viewTeam][unitType].primaryPaused;
    }

    return Ap_ContainsPausedBuilding(g_apEntries[g_viewTeam][unitType].pausedBuildings, building->id);
}
