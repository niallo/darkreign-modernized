// LP64 override for src/ap_resume_building_queue.cpp (Ap_ResumeBuildingQueue, RVA 0x36e50).
// Uses canonical LP64 Building offsets (id @ 144, team @ 152, constructionOrdered @ 1160).

#include "building_id.h"
#include "genllist_types.h"

namespace {

struct ApBuildingView {
    unsigned char pad00[144];
    int id;                            // LP64: 144
    unsigned char pad148[4];
    int team;                          // LP64: 152
    unsigned char pad156[1160 - 156];
    unsigned char constructionOrdered; // LP64: 1160
};

struct ApQueueEntry {
    BuildId primary;
    GenList *buildings;
    int userSetPrimary;
    int allPaused;
    int primaryPaused;
    GenList *pausedBuildings;
};

struct ApNode {
    ApNode *next;
    BuildId reference;
};

} // namespace

extern "C" {
extern ApQueueEntry g_apEntries[][200];
extern int g_viewTeam;
extern ApNode *g_apFreeNodes;

int __fastcall provisional_sub_64100(BuildId *reference);
int __fastcall BuildId_GetId(BuildId *reference);
void __fastcall GLL_Destroy(GenList *list, int mode);
ApNode *__fastcall provisional_sub_6a7a0(GenList *list);
BuildId *__fastcall GLL_GetCurrentReference(GenList *list);
void __fastcall provisional_sub_6ac30(GenList *list);
void __fastcall provisional_sub_6ae90(GenList *list);
int __fastcall BuildQueue_PopNextForBuilding(Building *building);
int __fastcall Build_IsAvailable(Building *building);
void __fastcall Orders_QueueConstructUnit(int team, int unitType, Building *building);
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

static inline void Ap_RemoveBuildingId(GenList *list, int buildingId) {
    if (!list)
        return;
    provisional_sub_6ac30(list);
    while (!GLL_OffRight(list)) {
        if (BuildId_GetId(GLL_GetCurrentReference(list)) == buildingId) {
            ApNode *node = provisional_sub_6a7a0(list);
            node->next = g_apFreeNodes;
            g_apFreeNodes = node;
            return;
        }
        provisional_sub_6ae90(list);
    }
}

static inline void Ap_DestroyBuildingList(GenList **listPtr) {
    if (*listPtr) {
        provisional_sub_6ac30(*listPtr);
        while (!GLL_OffRight(*listPtr)) {
            ApNode *node = provisional_sub_6a7a0(*listPtr);
            node->next = g_apFreeNodes;
            g_apFreeNodes = node;
            provisional_sub_6ae90(*listPtr);
        }
        GLL_Destroy(*listPtr, -1);
    }
    *listPtr = 0;
}

static inline void Ap_TryStartNextBuild(Building *building) {
    ApBuildingView *view = reinterpret_cast<ApBuildingView *>(building);
    if (view->team == g_viewTeam && !view->constructionOrdered &&
        Build_IsAvailable(building)) {
        int nextUnitType = BuildQueue_PopNextForBuilding(building);
        if (nextUnitType != -1) {
            Orders_QueueConstructUnit(g_viewTeam, nextUnitType, building);
        }
    }
}

extern "C" void __fastcall Ap_ResumeBuildingQueue(Building *building, int unitType) {
    if (!building) {
        g_apEntries[g_viewTeam][unitType].allPaused = 0;
        g_apEntries[g_viewTeam][unitType].primaryPaused = 0;
        GenList *list = g_apEntries[g_viewTeam][unitType].pausedBuildings;
        if (!list)
            return;
        while (list->count > 0) {
            provisional_sub_6ac30(list);
            BuildId *reference = GLL_GetCurrentReference(list);
            int buildingId = BuildId_GetId(reference);
            Building *member = BuildId_Get(reference);
            Ap_RemoveBuildingId(list, buildingId);
            Ap_TryStartNextBuild(member);
        }
        Ap_DestroyBuildingList(&g_apEntries[g_viewTeam][unitType].pausedBuildings);
    } else {
        Building *primary = Ap_GetPrimary(unitType);
        if (primary && building->id == primary->id) {
            if (g_apEntries[g_viewTeam][unitType].primaryPaused) {
                g_apEntries[g_viewTeam][unitType].allPaused = 0;
                g_apEntries[g_viewTeam][unitType].primaryPaused = 0;
                Ap_RemoveBuildingId(g_apEntries[g_viewTeam][unitType].pausedBuildings, primary->id);
                Ap_TryStartNextBuild(primary);
            }
        } else if (Ap_ContainsPausedBuilding(g_apEntries[g_viewTeam][unitType].pausedBuildings, building->id)) {
            g_apEntries[g_viewTeam][unitType].allPaused = 0;
            Ap_RemoveBuildingId(g_apEntries[g_viewTeam][unitType].pausedBuildings, building->id);
            Ap_TryStartNextBuild(building);
        }
    }
}
