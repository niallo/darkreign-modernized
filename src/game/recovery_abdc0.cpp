#include "retail_strings.h"
#include "unitlist_layout.h"

/*
 * Retail RVA 0xabdc0 (119 bytes), queue symbol provisional_sub_abdc0.
 * Source: D:\Dev\Projects\DarkReign\Igievnt.c (lines 465-467).
 * Adds a unit to one of the 10 IGI unit groups and marks membership on the unit.
 * LP64 override: IgiUnitGroupList is UnitList (24 bytes on arm64).
 */

typedef UnitList IgiUnitGroupList;
#ifdef DR_PORT_LP64
static_assert(sizeof(IgiUnitGroupList) == 24, "IgiUnitGroupList LP64 stride");
#endif

struct IgiUnit {
    unsigned char pad00[0x04];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_4_0[4];
#endif
    int id;
    unsigned char pad08[0x08];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_1[4];
#endif
    unsigned char team;
    unsigned char pad11[0x2cb];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_732_all[208];
#endif
    unsigned char groupMembership[10];
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall provisional_ListInsert(IgiUnitGroupList *list, IgiUnit *unit, int unitId, int team);

extern char retail_source_path_001f8720[];
extern char g_igiAssertCondAddGroupUnit[];
extern char retail_source_path_001f8750[];
extern char g_igiAssertCondAddGroupNonNeg[];
extern char retail_source_path_001f878c[];
extern char g_igiAssertCondAddGroupMax[];
extern IgiUnitGroupList g_igiUnitGroups[10];
}

extern "C" void __fastcall Igi_AddUnitToGroup(int group, IgiUnit *unit)
{
    if (!unit) {
        DR_ASSERT_AT(465, retail_source_path_001f8720, g_igiAssertCondAddGroupUnit, "u");
    }
    if (group < 0) {
        DR_ASSERT_AT(466, retail_source_path_001f8750, g_igiAssertCondAddGroupNonNeg, "group >= 0");
    }
    if (group >= 10) {
        DR_ASSERT_AT(467, retail_source_path_001f878c, g_igiAssertCondAddGroupMax, "group < UNITS_IGIGROUPS");
    }

    provisional_ListInsert(&g_igiUnitGroups[group], unit, unit->id, unit->team);
    unit->groupMembership[group] = 1;
}
