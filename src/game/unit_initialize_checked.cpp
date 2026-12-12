// GOG 2.1.0.46 DKREIGN.EXE decoded [0x72ee0, 0x72f18).
// Provisional identity: assertion and forwarding wrapper; original name unknown.
// Shared types are views established elsewhere; this wrapper accesses no fields.
#include "unit.h"
#include "unit_type.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char retail_source_path_001e735c[];
extern const char provisional_condition_001e7358[];
// Callee RVA 0x728f0 writes the type pointer and checks team in [0,9).
// Return value is unused here; original return type remains unestablished.
void __fastcall provisional_initialize(SquadMember *unit, UnitType *type,
                                      int team, int id);

void __fastcall provisional_Unitinit_c_routine_at_0x72ee0(
    SquadMember *unit, UnitType *type, int team, int id)
{
    if (!unit)
        Game_Assert(865, retail_source_path_001e735c,
                    provisional_condition_001e7358);
    provisional_initialize(unit, type, team, id);
}
}
