// RVA 0xabe40 (142 B), profile vc42-squad, Igievnt.c (queue symbol: provisional_sub_abe40).
// Removes a unit from one of the 10 IGI unit groups and clears its membership flag.
// LP64 override: IgiUnitList is 24 bytes (UnitList) and groupMembership is at LP64 offset 948.

#include "retail_strings.h"
#include "unitlist_layout.h"

#define UNITS_IGIGROUPS 10

struct IgiGroupUnit {
#ifdef DR_PORT_LP64
    unsigned char pad00[948];
#else
    unsigned char pad00[0x2dc];
#endif
    unsigned char groupMembership[UNITS_IGIGROUPS]; // +0x2dc (LP64: 948)
};

struct IgiUnitListNode {
    IgiGroupUnit *unit;
};

typedef UnitList IgiUnitList;
#ifdef DR_PORT_LP64
static_assert(sizeof(IgiUnitList) == 24, "IgiUnitList LP64 stride");
#endif

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *cond); // RVA 0x28740
IgiUnitListNode *__fastcall UnitList_FindById(IgiUnitList *list, unsigned long unitId); // RVA 0x540a0
void __fastcall provisional_UnitList_RemoveId(IgiUnitList *list, unsigned long unitId); // RVA 0x53cb0

extern IgiUnitList g_igiUnitGroups[UNITS_IGIGROUPS]; // RVA 0x343d08
extern const char g_igiAssertCondRemoveGroupNonNeg[]; // RVA 0x1f87b0: "group >= 0"
extern const char retail_source_path_001f87bc[];      // RVA 0x1f87bc: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondRemoveGroupMax[];    // RVA 0x1f87e0: "group < UNITS_IGIGROUPS"
extern const char retail_source_path_001f87f8[];      // RVA 0x1f87f8: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondRemoveGroupUnit[];   // RVA 0x1f881c: "u"
extern const char retail_source_path_001f8820[];      // RVA 0x1f8820: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
}

extern "C" void __fastcall Igievnt_RemoveUnitFromGroup(
    int group, IgiGroupUnit *u, unsigned long unitId) {
    if (group < 0) {
        DR_ASSERT_AT(478, retail_source_path_001f87bc, g_igiAssertCondRemoveGroupNonNeg, "group >= 0");
    }
    if (group >= UNITS_IGIGROUPS) {
        DR_ASSERT_AT(479, retail_source_path_001f87f8, g_igiAssertCondRemoveGroupMax, "group < UNITS_IGIGROUPS");
    }
    if (!u) {
        IgiUnitListNode *node = UnitList_FindById(&g_igiUnitGroups[group], unitId);
        if (!node) {
            return;
        }
        u = node->unit;
        if (!u) {
            DR_ASSERT_AT(494, retail_source_path_001f8820, g_igiAssertCondRemoveGroupUnit, "u");
        }
    }
    provisional_UnitList_RemoveId(&g_igiUnitGroups[group], unitId);
    u->groupMembership[group] = 0;
}
