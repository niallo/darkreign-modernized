// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xabc60, 0xabc99) (57 bytes).
// Queue symbol: provisional_sub_abc60.
// Source evidence: D:\Dev\Projects\DarkReign\Igievnt.c line 400 (Game_Assert "u").

#include "retail_strings.h"

struct IgiUnitRecord {
    unsigned int header;
    unsigned int unitId;
};

extern "C" {
extern char g_igiEvntAssertCondLine400[]; // RVA 0x1f86cc ("u")
extern char g_igiEvntAssertFileLine400[]; // RVA 0x1f86d0 ("D:\\Dev\\Projects\\DarkReign\\Igievnt.c")
extern unsigned char g_igiSelectedUnits[]; // RVA 0x343cfc
extern void *g_igiSelectedUnit;        // RVA 0x343d80

void __fastcall Game_Assert(int line, const char *file, const char *cond); // RVA 0x28740
void __fastcall provisional_UnitList_RemoveId(void *list, unsigned int unitId); // RVA 0x53cb0
void *__fastcall UnitList_GetFirst(void *list); // RVA 0x54250

void __fastcall IgiEvnt_RemoveSelectedUnit(IgiUnitRecord *unit)
{
    if (!unit) {
        DR_ASSERT_FILE_AT(400, g_igiEvntAssertFileLine400, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c", g_igiEvntAssertCondLine400, "u");
    }
    provisional_UnitList_RemoveId(g_igiSelectedUnits, unit->unitId);
    g_igiSelectedUnit = UnitList_GetFirst(g_igiSelectedUnits);
}
}
