// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA [0x41ac0, 0x41b05), size 69 bytes.
// Existing binding: @Unit_CanMorphInto@8.
// Callers: RVAs 0xa126e (UnitAct_OrderMorph), 0xafe7e.
// Checks whether a unit can morph into targetType: unit->specialMode must be
// 0, 2, or 3; unit->type->flags bit 2 (0x4) must be set; targetType->flags
// bit 3 (0x8) must be set; and both types must have the same partinfo.count.

#include "unit_full.h"
#include "unit_type.h"

extern "C" {

int __fastcall Unit_CanMorphInto(SquadMember *unit, UnitType *targetType)
{
    if ((unit->specialMode == 0 || unit->specialMode == 2 || unit->specialMode == 3) &&
        (unit->type->flags & 4) &&
        (targetType->flags & 8) &&
        targetType->partinfo.count == unit->type->partinfo.count) {
        return 1;
    }
    return 0;
}

} // extern "C"
