#include "unit.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x6d240. Original routine name and
// the meaning of field08 == 1 remain unknown. Shared layout comes from unit.h.
extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char provisional_condition_6d240[] = "u";
extern const char retail_source_path_001e615c[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";

int __fastcall provisional_sub_6d240(SquadMember *u) {
    if (!u)
        Game_Assert(514, retail_source_path_001e615c, provisional_condition_6d240);
    return u->field08 == 1;
}
}

#include "unit.h"

// Provisional name: retail tests field08 == 4, original function name unknown.
extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char drain_6d2a0_condition[] = "u";
extern const char drain_6d2a0_file[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";

int __fastcall Unit_IsKindFour(SquadMember *u)
{
    if (!u)
        Game_Assert(532, drain_6d2a0_file, drain_6d2a0_condition);
    return u->field08 == 4;
}
}

// Provisional identity: GOG 2.1.0.46 DKREIGN.EXE RVA [0x6d210,0x6d237).
// Reconstructed from decoded retail; original function name, field meaning and
// source typedefs remain unknown.  Unitmisc.c attribution follows the exact
// assertion source path.  The unit pointer arrives in ECX, so one-pointer
// fastcall is a sufficient provisional ABI; thiscall cannot be excluded.
#include "unit.h"

extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
extern const char condition_1e612c[], path_1e6130[];

int __fastcall provisional_sub_6d210(SquadMember *unit) {
    if (!unit)
        Game_Assert(505, path_1e6130, condition_1e612c);
    return unit->field08 == 0;
}
}
