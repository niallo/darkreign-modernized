// Retail RVA 0xabc30 (48 B, [0xabc30, 0xabc60)), profile vc42-squad.
// Existing binding: @Igievnt_IsUnitSelected@4.

#include "retail_strings.h"

struct SelectableUnit {
    unsigned int header;
    unsigned int id;
};

extern "C" {
extern const char retail_source_path_001f86a8[];
extern const char g_igiAssertCondActionUnit[];
extern void *g_igiSelectedUnits;

void __fastcall Game_Assert(int line, const char *file, const char *expr);
int __fastcall UnitList_FindById(void *list, unsigned int unitId);
}

extern "C" int __fastcall Igievnt_IsUnitSelected(SelectableUnit *u) {
    if (!u) {
        DR_ASSERT_AT(391, retail_source_path_001f86a8, g_igiAssertCondActionUnit, "u");
    }
    return UnitList_FindById(&g_igiSelectedUnits, u->id) != 0;
}
