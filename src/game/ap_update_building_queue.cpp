// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x36b70,0x36e42).
// Ap_UpdateBuildingQueue is descriptive, not a recovered original spelling.
#include "building_id.h"
#include "genllist_types.h"

// Same 28-byte view used by the adjacent AP status and diagnostic owners.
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
extern ApQueueEntry g_apEntries[][200];
extern int g_viewTeam;
int __fastcall provisional_sub_64100(BuildId *reference); // retail RVA 0x64100
int __fastcall BuildId_GetId(BuildId *reference);
BuildId *__fastcall GLL_GetCurrentReference(GenList *list); // RVA 0x6ab30
void __fastcall provisional_sub_6ac30(GenList *list); // RVA 0x6ac30
void __fastcall provisional_sub_6ae90(GenList *list); // RVA 0x6ae90
void __fastcall BuildQueue_RemoveType(int unitType); // RVA 0x6e0b0
void __fastcall BuildQueue_RemoveForBuilding(int unitType, int buildingId); // RVA 0x6e020
int __fastcall BuildQueue_GetUnitTypeCount(int unitType);
int __fastcall BuildQueue_CountForBuilding(int unitType, int buildingId);
void __fastcall Ap_ResumeBuildingQueue(Building *building, int unitType); // RVA 0x36e50
int __fastcall Ap_AddBuilding(GenList **list, Building *building);
}
static inline Building *Ap_GetPrimary(int unitType) {
    BuildId *reference = &g_apEntries[g_viewTeam][unitType].primary;
    return provisional_sub_64100(reference) ? BuildId_Get(reference) : 0;
}
static inline int Ap_ContainsPausedBuilding(GenList *list, int buildingId) {
    if (!list) return 0;
    provisional_sub_6ac30(list);
    while (!GLL_OffRight(list)) {
        if (BuildId_GetId(GLL_GetCurrentReference(list)) == buildingId)
            return 1;
        provisional_sub_6ae90(list);
    }
    return 0;
}
extern "C" void __fastcall Ap_UpdateBuildingQueue(Building *building, int unitType) {
    if (!building) {
        if (g_apEntries[g_viewTeam][unitType].allPaused) {
            BuildQueue_RemoveType(unitType);
            Ap_ResumeBuildingQueue(0, unitType);
        } else if (BuildQueue_GetUnitTypeCount(unitType) > 0) {
            GenList *list = g_apEntries[g_viewTeam][unitType].buildings;
            g_apEntries[g_viewTeam][unitType].allPaused = 1;
            g_apEntries[g_viewTeam][unitType].primaryPaused = 1;
            if (list) {
                provisional_sub_6ac30(list);
                while (!GLL_OffRight(list)) {
                    Building *member = BuildId_Get(GLL_GetCurrentReference(list));
                    Ap_AddBuilding(&g_apEntries[g_viewTeam][unitType].pausedBuildings, member);
                    provisional_sub_6ae90(list);
                }
            }
        }
    } else {
        Building *primary = Ap_GetPrimary(unitType);
        if (primary && primary->id == building->id) {
            if (g_apEntries[g_viewTeam][unitType].primaryPaused) {
                BuildQueue_RemoveForBuilding(unitType, -1);
                Ap_ResumeBuildingQueue(primary, unitType);
            } else if (BuildQueue_CountForBuilding(unitType, -1) > 0) {
                g_apEntries[g_viewTeam][unitType].primaryPaused = 1;
                Ap_AddBuilding(&g_apEntries[g_viewTeam][unitType].pausedBuildings, primary);
            }
        } else {
            int buildingId = building->id;
            if (Ap_ContainsPausedBuilding(g_apEntries[g_viewTeam][unitType].pausedBuildings, buildingId)) {
                BuildQueue_RemoveForBuilding(unitType, building->id);
                Ap_ResumeBuildingQueue(building, unitType);
            } else if (BuildQueue_CountForBuilding(unitType, building->id) > 0) {
                Ap_AddBuilding(&g_apEntries[g_viewTeam][unitType].pausedBuildings, building);
            }
        }
    }
    ApQueueEntry *entry = &g_apEntries[g_viewTeam][unitType];
    int pausedCount = entry->pausedBuildings ? entry->pausedBuildings->count : 0;
    int buildingCount = entry->buildings ? entry->buildings->count : 0;
    if (!pausedCount) {
        entry->allPaused = 0;
        entry->primaryPaused = 0;
    } else if (buildingCount == pausedCount) {
        entry->allPaused = 1;
        entry->primaryPaused = 1;
    }
}
