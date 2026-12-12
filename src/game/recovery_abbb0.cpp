/*
 * Retail RVA: 0xabbb0 (119 bytes)
 * Provisional queue symbol: provisional_sub_abbb0
 * Source clue: D:\Dev\Projects\DarkReign\Igievnt.c (lines 377 and 355, assert "u")
 * Adds a unit to the IGI selected units list if not already present,
 * then refreshes g_igiCurrentSelection from the first list element.
 */

#include "retail_strings.h"

struct SelectedUnit {
    unsigned char pad00[0x04];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_4_0[4];
#endif
    int unitId;
    unsigned char pad08[0x08];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_1[4];
#endif
    unsigned char priority;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *cond);
int __fastcall UnitList_FindById(void *list, int unitId);
void __fastcall provisional_ListInsert(void *list, SelectedUnit *unit, int unitId, int priority);
void *__fastcall UnitList_GetFirst(void *list);
extern char retail_source_path_001f8680[];
extern char g_igiAssertCondAddSelectedUnit[];
extern char g_igiEvntAssertFileLine355[];
extern char g_igiAssertCondInsertSelectedUnit[];
extern unsigned char g_igiSelectedUnits[];
extern void *g_igiSelectedUnit;
}

extern "C" int __fastcall Igi_AddSelectedUnit(SelectedUnit *unit) {
    if (unit == 0) {
        DR_ASSERT_FILE_AT(
            377,
            retail_source_path_001f8680,
            "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
            g_igiAssertCondAddSelectedUnit,
            "u");
    }
    if (UnitList_FindById(g_igiSelectedUnits, unit->unitId)) {
        return 1;
    }
    if (unit == 0) {
        DR_ASSERT_FILE_AT(
            355,
            g_igiEvntAssertFileLine355,
            "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
            g_igiAssertCondInsertSelectedUnit,
            "u");
    }
    provisional_ListInsert(g_igiSelectedUnits, unit, unit->unitId, (int)unit->priority);
    g_igiSelectedUnit = UnitList_GetFirst(g_igiSelectedUnits);
    return 1;
}
