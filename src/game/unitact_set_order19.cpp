// Independent reconstruction of GOG 2.1.0.46 decoded RVA [0xa2040,0xa206b).
// Name provisional. unit.h supplies the shared unit view and order at +0x58.
#include "unit.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Unit_StopMotion(SquadMember *unit);
extern const char retail_source_path_001f64cc[];
extern const char provisional_condition_001f64c8[];

void __fastcall provisional_Unitact_c_routine_at_0xa2040(SquadMember *unit) {
    if (!unit)
        Game_Assert(1207, retail_source_path_001f64cc,
                    provisional_condition_001f64c8);
    Unit_StopMotion(unit);
    unit->order = 19;
}
}
