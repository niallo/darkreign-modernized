#include "unit.h"

// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xa2070,0xa209b).
// Independently reconstructed from retail instructions; original name unknown.
// ECX-only argument and RET support this provisional fastcall ABI. Return type
// and original receiver type remain unknown. The shared field called order
// occupies +0x58; this body establishes its store, not its original meaning.
extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Unit_StopMotion(SquadMember *unit);
extern const char provisional_condition_001f64f0[];
extern const char retail_source_path_001f64f4[];

void __fastcall UnitAct_SetOrder20(SquadMember *unit) {
    if (!unit)
        Game_Assert(1219, retail_source_path_001f64f4,
                    provisional_condition_001f64f0);
    Unit_StopMotion(unit);
    unit->order = 20;
}
}
