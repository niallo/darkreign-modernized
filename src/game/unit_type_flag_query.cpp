// Provisional identity; GOG 2.1.0.46 DKREIGN.EXE RVA [0x6d1c0,0x6d205).
#include "unit.h"
#include "unit_type.h"
extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
extern const char condition_1e60d0[], path_1e60d4[];
extern const char condition_1e60fc[], path_1e6104[];
int __fastcall Unit_HasTypeFlagBit10(SquadMember *unit) {
    if (!unit)
        Game_Assert(496, path_1e60d4, condition_1e60d0);
    if (!unit->type)
        Game_Assert(497, path_1e6104, condition_1e60fc);
    // VC4.2 /O2: signed right shift is arithmetic on the pinned target.
    return static_cast<int>(unit->type->flags << 21) >> 31;
}
}
