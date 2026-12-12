/*
 * Retail RVA 0xabb60 (size 71 bytes), queue symbol: provisional_sub_abb60.
 * Igievnt.c:355: Inserts a unit into the selected-units list and updates the
 * current selection pointer to the first unit in the list.
 */

#include "retail_strings.h"

struct IgiSelectedUnit {
    unsigned char pad0[0x4];
    int unitId;
    unsigned char pad8[0x8];
    unsigned char priority;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *cond);
void __fastcall provisional_ListInsert(void *list, void *item, int key, int priority);
void *__fastcall UnitList_GetFirst(void *list);

extern char g_igiEvntAssertFileLine355[];
extern char g_igiAssertCondInsertSelectedUnit[];
extern unsigned char g_igiSelectedUnits[];
extern void *g_igiSelectedUnit;

int __fastcall IgiEvnt_InsertSelectedUnit(IgiSelectedUnit *unit) {
    if (unit == 0) {
        DR_ASSERT_FILE_AT(355, g_igiEvntAssertFileLine355, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                          g_igiAssertCondInsertSelectedUnit, "u");
    }
    provisional_ListInsert(g_igiSelectedUnits, unit, unit->unitId, unit->priority);
    g_igiSelectedUnit = UnitList_GetFirst(g_igiSelectedUnits);
    return 1;
}
}
