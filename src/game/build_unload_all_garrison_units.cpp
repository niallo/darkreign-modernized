// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0xc9fd0, 0xca023) (83 bytes)
// Source unit: D:\Dev\Projects\DarkReign\Build.c (adjacent to Build_UnloadGarrisonUnit at 0xc9df0)
// Legacy queue symbol: provisional_sub_c9fd0
// Proposed semantic symbol: @Build_UnloadAllGarrisonUnits@4
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Caller evidence:
// - 0xcf128 and 0xd0b72 call 0xc9fd0 with ecx = Building *b.

#include "unit_id.h"
#include "unitlist_layout.h"

struct UnitListNode {
    UnitId u;
    UnitListNode *next;
    UnitListNode *prev;
};

struct UnitListIterator {
    unsigned char state[0x40];
};

struct Building {
    unsigned char unknown00[0x54];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_84_0[72];
#endif
    int state;                                          // +0x54
    unsigned char unknown58[0x118 - 0x58];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_280_1[88];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_280_2[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_280_3[8];
#endif
    UnitList garrisonList;                              // +0x118
};

extern "C" {
// Retail .data 20x14 building-state table at RVA 0x317940 (bound as _g_buildingStateCanInteract).
// Row 4 (+0x38 = RVA 0x317978) gates unloading garrisoned units.
extern unsigned char g_buildingStateCanInteract[20][14];

void __fastcall provisional_sub_6b7d0(UnitListIterator *iter, UnitList *list); // RVA 0x6b7d0
UnitListNode *__fastcall provisional_Iterate_06b7e0(UnitListIterator *iter);        // RVA 0x6b7e0
int __fastcall Build_UnloadGarrisonUnit(Building *b, int unitId);              // RVA 0xc9df0
unsigned __fastcall UnitList_GetCount(UnitList *list);                         // RVA 0x53e10
}

extern "C" int __fastcall Build_UnloadAllGarrisonUnits(Building *b) {
    if (g_buildingStateCanInteract[4][b->state]) {
        UnitListIterator iter;
        provisional_sub_6b7d0(&iter, &b->garrisonList);
        UnitListNode *node;
        while ((node = provisional_Iterate_06b7e0(&iter)) != 0) {
            Build_UnloadGarrisonUnit(b, node->u.id);
        }
    }
    return UnitList_GetCount(&b->garrisonList) == 0;
}
