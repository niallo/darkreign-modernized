// LP64 override for src/unit_41590.cpp (UnitAct_CanEngageTarget).
// On LP64 TargetRecord::data.unit starts at byte offset 8 (words[2]), not offset 4 (words[1]).
#include "projectile.h"
#include "unit_id.h"
#include "unit_part.h"
#include "unit_state.h"
#include "unit_type.h"

extern "C" int __fastcall Part_CanFireAtTarget(UnitPart *part, ProjectileTarget *target);

extern "C" int __fastcall UnitAct_CanEngageTarget(Unit *unit, ProjectileTarget *target) {
    UnitPart *part;

    if (!Target_IsValid(target)) {
        return 0;
    }

    if (!(unit->flags & 0x100)) {
        return 0;
    }

    for (part = unit->parts; part != 0; part = part->next) {
        if (Part_CanFireAtTarget(part, target)) {
            return 1;
        }
    }

    if (target->words[0] == 2) {
        Unit *targetUnit = UnitId_GetUnit(reinterpret_cast<UnitId *>(
            reinterpret_cast<unsigned char *>(target) + 8));
        if (targetUnit != 0 && (targetUnit->type->flags & 0x400)) {
            if ((unit->type->flags & 0x1) || (unit->type->flags & 0x10000)) {
                return 1;
            }
        }
    }

    return 0;
}
