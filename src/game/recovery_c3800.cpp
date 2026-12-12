// GOG 2.1.0.46 DKREIGN.EXE: RVA [0xc3800, 0xc3862) (98 bytes).
// Queue symbol: provisional_sub_c3800 (Build.c).
// Removes all active buildings, frees the building free list, and resets list globals.

struct Building {
    unsigned char pad00[0x154];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_340_0[160];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_340_1[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_340_2[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_340_3[8];
#endif
    Building *nextBuilding;
};

extern "C" {
void __fastcall Build_RemoveInstance(Building *building, int removeMode); // RVA 0xc9750
void __fastcall Game_FreeSlot(void *slotPtr);                             // RVA 0x262e0

extern Building *g_buildingList;            // RVA 0x31792c
extern Building *g_buildingFreeList;        // RVA 0x1fa900
extern int g_buildingAllocatedCount;        // RVA 0x1fa904
extern int g_buildingCount;                     // RVA 0x317920
}

extern "C" void __fastcall Build_ClearAll(void)
{
    Building *cur = g_buildingList;
    while (cur != 0) {
        Building *next = cur->nextBuilding;
        Build_RemoveInstance(cur, 1);
        cur = next;
    }

    while (g_buildingFreeList != 0) {
        Building *next = g_buildingFreeList->nextBuilding;
        Game_FreeSlot(&g_buildingFreeList);
        g_buildingFreeList = next;
        g_buildingAllocatedCount--;
    }

    g_buildingList = 0;
    g_buildingCount = 0;
}
