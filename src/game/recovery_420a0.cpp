// LP64 override for src/recovery_420a0.cpp (Unit_EngageTarget).
// Copies the full 32-byte LP64 TargetRecord into &unit->pendingDelayOrX (instead of 20 bytes),
// preserving TargetRecord::data.building.{x,y} at offsets +24/+28!
#include "unit.h"
#include "unit_part.h"
#include <string.h>

extern "C" {
void __fastcall UnitPart_ResetMotion(UnitPart *part);
void __fastcall UnitPart_EngageTarget(UnitPart *part, const void *target);
void __fastcall Unit_RefreshMotion(SquadMember *unit);

void __fastcall Unit_EngageTarget(SquadMember *unit, const void *target) {
    if (unit->motionState == 1 || (unit->flags & 8)) {
        unit->pendingAction = 5;
        memset(&unit->pendingDelayOrX, 0, 32);
        int kind = 0;
        memcpy(&kind, target, sizeof(kind));
        size_t copyLen = (kind == 1) ? 16 : (kind == 2) ? 24 : 32;
        memcpy(&unit->pendingDelayOrX, target, copyLen);
        return;
    }

    UnitPart_ResetMotion(unit->parts);
    for (UnitPart *part = unit->parts; part != 0; part = part->next) {
        UnitPart_EngageTarget(part, target);
    }
    unit->motionState = 6;
    Unit_RefreshMotion(unit);
}
}
