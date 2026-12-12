#include "state_views.h"
// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0xca080, 0xca130) (176 bytes)
// Source unit: D:\Dev\Projects\DarkReign\Build.c (lines 4277, 4299)
// Legacy queue symbol: provisional_sub_ca080
// Proposed semantic symbol: @Build_UnloadOrDestroyAllGarrisonUnits@4
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)

#include "retail_strings.h"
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
extern char g_buildUnloadAllAssertFile[];               // RVA 0x1fb568
extern char g_buildUnloadAllAssertCond[];               // RVA 0x1fb560
extern char g_buildDestroyAllAssertFile[];              // RVA 0x1fb53c
extern char g_buildDestroyAllAssertCond[];              // RVA 0x1fb534

void __fastcall Game_Assert(int line, const char *file, const char *cond);      // RVA 0x28740
void __fastcall provisional_sub_6b7d0(UnitListIterator *iter, UnitList *list);  // RVA 0x6b7d0
UnitListNode *__fastcall provisional_Iterate_06b7e0(UnitListIterator *iter);         // RVA 0x6b7e0
int __fastcall Build_UnloadGarrisonUnit(Building *bhold, int unitId);           // RVA 0xc9df0
unsigned __fastcall UnitList_GetCount(UnitList *list);                          // RVA 0x53e10
void __fastcall Unit_Destroy(UnitListNode *unit);                               // RVA 0x735e0
}

extern "C" int __fastcall Build_UnloadOrDestroyAllGarrisonUnits(Building *bhold) {
    UnitListIterator iter;
    UnitListNode *node;

    if (!bhold) {
        DR_ASSERT_FILE_AT(
            4299,
            g_buildUnloadAllAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildUnloadAllAssertCond,
            "bhold");
    }

    if (g_buildingStateCanUnload[bhold->state]) {
        provisional_sub_6b7d0(&iter, &bhold->garrisonList);
        while ((node = provisional_Iterate_06b7e0(&iter)) != 0) {
            Build_UnloadGarrisonUnit(bhold, node->u.id);
        }
    }

    if (UnitList_GetCount(&bhold->garrisonList) != 0) {
        if (!bhold) {
            DR_ASSERT_FILE_AT(
                4277,
                g_buildDestroyAllAssertFile,
                "D:\\Dev\\Projects\\DarkReign\\Build.c",
                g_buildDestroyAllAssertCond,
                "bhold");
        }
        provisional_sub_6b7d0(&iter, &bhold->garrisonList);
        while ((node = provisional_Iterate_06b7e0(&iter)) != 0) {
            Unit_Destroy(node);
        }
        return 0;
    }

    return 1;
}
