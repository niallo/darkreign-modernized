// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0xcc280, 0xcc36b) (235 bytes).
// Queue hint symbol: @f_cc280@0 -> semantic name @Build_RegisterForSave@0.
// Called from the master save-registration routine at RVA 0x8e7fe (alongside
// Sprite_RegisterForSave, Explosions_RegisterForSave, Random_RegisterSeeds).
// Registers building list head, resets the periodic building update cursor,
// registers building type count/update remainder/building count globals,
// registers each BuildingType record (save tag 0x0a, 0x2cc bytes), and walks
// the OverviewArea (MINIBUILDING, save tag 0x11, 0x2c bytes) linked list to
// register each node's pointers and block.

#include "building_full.h"
#include "save.h"

extern "C" {
extern Building *g_buildingList;            // RVA 0x31792c
extern int g_gridBuildingTypeCount;         // RVA 0x31791c
extern int g_buildingCount;                 // RVA 0x317920
extern BuildingType *g_gridBuildingTypes;   // RVA 0x31793c
extern OverviewArea *g_overviewAreaListHead;// RVA 0x1fa914
extern BuildingIdSlot g_buildingUpdateCursor; // RVA 0x1fa908 (unbound)
extern int g_buildingUpdateRemainder;       // RVA 0x1fa910 (unbound)

void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250
void __fastcall provisional_Buildid_064040(BuildingIdSlot *buildId);          // RVA 0x64040
void __fastcall Save_RegisterOverviewAreaPointers(OverviewArea *area);                        // RVA 0x82fd0
}

extern "C" void __fastcall Build_RegisterForSave() {
    Save_RegisterPointer(&g_buildingList, g_buildingList, 0x08);
    Save_RegisterBlock(1, &g_buildingList, 0x01, sizeof(Building *));

    provisional_Buildid_064040(&g_buildingUpdateCursor);

    Save_RegisterBlock(1, &g_gridBuildingTypeCount, 0x03, sizeof(int));
    Save_RegisterBlock(1, &g_buildingUpdateRemainder, 0x03, sizeof(int));
    Save_RegisterBlock(1, &g_buildingCount, 0x03, sizeof(int));

    int i;
    BuildingType *bt = g_gridBuildingTypes;
    for (i = 0; i < g_gridBuildingTypeCount; ++i) {
        Save_RegisterBlock(3, bt, 0x0a, sizeof(BuildingType));
        ++bt;
    }

    Save_RegisterPointer(&g_overviewAreaListHead, g_overviewAreaListHead, 0x11);
    Save_RegisterBlock(1, &g_overviewAreaListHead, 0x01, sizeof(OverviewArea *));

    for (OverviewArea *area = g_overviewAreaListHead; area != 0; area = area->next) {
        Save_RegisterOverviewAreaPointers(area);
        Save_RegisterBlock(0, area, 0x11, sizeof(OverviewArea));
    }
}
