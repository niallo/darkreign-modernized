// Retail RVA 0xabca0 (171 B, [0xabca0, 0xabd4b)), profile vc42-squad.
// Queue provisional symbol: provisional_sub_abca0.
// Source unit: D:\Dev\Projects\DarkReign\Igievnt.c (lines 413, 400, 355).

#include "retail_strings.h"

struct SelectableUnit {
    unsigned int header;

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_4_0[4];
#endif
    unsigned int id;
    unsigned int pad08;
    unsigned int pad0c;

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_1[4];
#endif
    unsigned char teamOrKind;
};

extern "C" {
extern const char g_igiEvntAssertFileLine413[];
extern const char g_igiEvntAssertCondLine413[];
extern const char g_igiEvntAssertFileLine400[];
extern const char g_igiEvntAssertCondLine400[];
extern const char g_igiEvntAssertFileLine355[];
extern const char g_igiAssertCondInsertSelectedUnit[];
extern void *g_igiSelectedUnits;
extern void *g_igiSelectedUnit;

void __fastcall Game_Assert(int line, const char *file, const char *expr);
int __fastcall UnitList_FindById(void *list, unsigned int unitId);
void __fastcall provisional_UnitList_RemoveId(void *list, unsigned int unitId);
void __fastcall provisional_ListInsert(void *list, SelectableUnit *unit, unsigned int unitId, unsigned int keyByte);
void *__fastcall UnitList_GetFirst(void *list);
}

extern "C" int __fastcall Igievnt_ToggleUnitSelection(SelectableUnit *u) {
    if (!u) {
        DR_ASSERT_AT(413, g_igiEvntAssertFileLine413, g_igiEvntAssertCondLine413, "u");
    }

    if (UnitList_FindById(&g_igiSelectedUnits, u->id) != 0) {
        if (!u) {
            DR_ASSERT_AT(400, g_igiEvntAssertFileLine400, g_igiEvntAssertCondLine400, "u");
        }
        provisional_UnitList_RemoveId(&g_igiSelectedUnits, u->id);
        g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
        return 1;
    }

    if (!u) {
        DR_ASSERT_AT(355, g_igiEvntAssertFileLine355, g_igiAssertCondInsertSelectedUnit, "u");
    }
    provisional_ListInsert(&g_igiSelectedUnits, u, u->id, u->teamOrKind);
    g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
    return 1;
}
