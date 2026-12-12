// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x68740, 0x6878e) (78 bytes).
// Original source unit: D:\Dev\Projects\DarkReign\Parts.c (assert at line 1117).
// Queue symbol provenance: provisional_sub_68740.
// Semantic name: PartType_HasIndirectFireWeapon (called from Unitinit.c at RVA 0x74312).
// Returns 1 if any weapon slot on `partType` references a WeaponDefinition with
// the indirect-fire / line-of-sight-bypass flag at offset +0xa1 (`unknown9f[2]`) set.

#include "part_type.h"
#include "retail_strings.h"

extern "C" {
extern const char g_partsTypeAssertExpr[];  // RVA 0x1e4560 ("ptype")
extern const char g_partsSourceFilePath[];  // RVA 0x1e4568 ("D:\\Dev\\Projects\\DarkReign\\Parts.c")

void __fastcall Game_Assert(int line, const char *file, const char *condition);
}

extern "C" int __fastcall PartType_HasIndirectFireWeapon(const PartType *partType) {
    if (!partType) {
        DR_ASSERT_AT(1117, g_partsSourceFilePath, g_partsTypeAssertExpr, "ptype");
    }
    for (int i = 0; i < partType->weaponCount; ++i) {
        if (partType->weapons[i].weapon->unknown9f[2] != 0) {
            return 1;
        }
    }
    return 0;
}
