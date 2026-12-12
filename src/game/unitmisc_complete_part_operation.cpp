// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x70500,0x70551).
// Provisional identity; use existing source-supported record views.
#include "unit.h"
#include "unit_part.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char assertReadyFile[];
extern const char assertReadyUnit[];
int __fastcall UnitPart_GetAnimationStatus(UnitPart *part);
}

extern "C" int __fastcall provisional_Unitmisc_c_routine_at_0x70500(SquadMember *unit) {
    if (!unit)
        Game_Assert(2769, assertReadyFile, assertReadyUnit);
    UnitPart *part = unit->parts;
    while (part) {
        if (!UnitPart_GetAnimationStatus(part))
            return 0;
        part = part->next;
    }
    unit->flags &= ~0x10u;
    return 1;
}
