#include "projectile.h"
#include "unit_full.h"
#include "unit_part.h"
#include "unit_type.h"

extern "C" int __fastcall UnitPart_CheckShotCandidate(UnitPart *part,
                                                      ProjectileTarget *target,
                                                      int flags);

// Provisional semantic name for queue symbol @provisional_sub_414b0@12
// (retail GOG 2.1.0.46 DKREIGN.EXE decoded [0x414b0, 0x41543), 147 bytes).
// Evaluates shot candidacy across all attached UnitPart instances on a unit.
extern "C" int __fastcall Unit_CheckShotCandidate(Unit *unit,
                                                  ProjectileTarget *target,
                                                  int flags) {
    int status = 5;
    int results[3];
    int count = 0;
    int i;
    UnitPart *part;

    if (!(unit->type->flags & 0x10001)) {
        for (part = unit->parts; part != 0; part = part->next) {
            status = UnitPart_CheckShotCandidate(part, target, flags);
            if (status == 0) {
                return status;
            }
            results[count++] = status;
        }

        for (i = 0; i < count; ++i) {
            if (results[i] == 3 || results[i] == 2) {
                return results[i];
            }
        }

        return status;
    }

    return 3;
}
