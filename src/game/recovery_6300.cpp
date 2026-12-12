// LP64 override for src/recovery_6300.cpp (PathSearch_CanCrushUnit, RVA 0x6300).
// Uses canonical LP64 SquadMember (unit.h) and UnitType (unit_type.h).

#include "unit.h"
#include "unit_type.h"

extern "C" {
int __fastcall Team_GetRelationship(int teamA, int teamB);

int __fastcall PathSearch_CanCrushUnit(
    const SquadMember *mover,
    const SquadMember *target) {
    // tfunit_91030.cpp: rundownAttack/Defence (i386 +0xef0/+0xef4) are at LP64 3856/3860 (+16 after emp/terraform ptrs).
    int crushPower = *reinterpret_cast<const int *>(mover->type->unknownce8 + (0xef0 - 0xce8) + 16);
    int crushResistance = *reinterpret_cast<const int *>(target->type->unknownce8 + (0xef4 - 0xce8) + 16);
    if (crushPower >= crushResistance) {
        if (Team_GetRelationship((int)mover->teamIndex, (int)target->teamIndex) == 1) {
            return 1;
        }
    }
    return 0;
}
}
