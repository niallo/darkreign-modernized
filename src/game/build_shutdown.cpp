// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0xc32e0, 0xc33a3) (195 bytes).
// Queue hint symbol: @provisional_sub_c32e0@0
// Semantic symbol: Build_Shutdown (@Build_Shutdown@0)
// Source unit: Build.c (called from Tactics_ShutdownGame at RVA 0xe620;
//   precedes Build_InitBuildingType at RVA 0xc3410).
//
// Shuts down all active building instances and releases the building and
// overview-area ("minib") pools:
//   1. Walks g_buildingList (0x31792c) and removes each building via
//      Build_RemoveInstance(b, 1).
//   2. Frees every node on g_buildingFreeList (0x1fa900) via Game_FreeSlot,
//      decrementing g_buildingAllocatedCount (0x1fa904) for each freed node.
//   3. Clears g_buildingList (0x31792c) and g_buildingCount (0x317920).
//   4. Frees every node on g_overviewAreaListHead (0x1fa914) via Game_FreeSlot
//      and clears g_overviewAreaListHead.
//   5. Frees every node on g_overviewAreaFreeList (0x1fa918) via Game_FreeSlot
//      and clears g_overviewAreaFreeList.

#include "building_full.h"

extern "C" {

extern OverviewArea *g_overviewAreaListHead;   // RVA 0x1fa914
extern OverviewArea *g_overviewAreaFreeList;   // RVA 0x1fa918
extern int g_buildingCount;                    // RVA 0x317920
extern Building *g_buildingList;               // RVA 0x31792c

void __fastcall Game_FreeSlot(void *slot);                         // RVA 0x262e0
void __fastcall Build_RemoveInstance(Building *b, int release);    // RVA 0xc9750

}  // extern "C"

extern "C" void __fastcall Build_Shutdown(void) {
    Building *b = g_buildingList;
    while (b) {
        Building *next = b->nextGlobal;
        Build_RemoveInstance(b, 1);
        b = next;
    }

    while (g_buildingFreeList) {
        Building *next = g_buildingFreeList->nextGlobal;
        Game_FreeSlot(&g_buildingFreeList);
        g_buildingFreeList = next;
        --g_buildingAllocatedCount;
    }

    g_buildingList = 0;
    g_buildingCount = 0;

    OverviewArea *area = g_overviewAreaListHead;
    while (area) {
        OverviewArea *next = area->next;
        Game_FreeSlot(&area);
        area = next;
    }
    g_overviewAreaListHead = 0;

    area = g_overviewAreaFreeList;
    while (area) {
        OverviewArea *next = area->next;
        Game_FreeSlot(&area);
        area = next;
    }
    g_overviewAreaFreeList = 0;
}
