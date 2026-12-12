// LP64 override for src/recovery_432d0.cpp (Unit_SyncPositionAndRestartAnim).
// Uses canonical LP64 SquadMember layout.

#include "unit.h"

extern "C" {
void __fastcall Part_RestartDefaultAnim(UnitPart *part);

void __fastcall Unit_SyncPositionAndRestartAnim(SquadMember *unit) {
    unit->unknown1c8[17] = 0; // targetSpeed (+0x1d9)
    unit->unknown1c8[18] = 0; // stepProgress (+0x1da)
    unit->unknown1c8[16] = 0; // curSpeed (+0x1d8)
    *reinterpret_cast<int *>(unit->unknown134 + 0) = unit->x * 24;
    *reinterpret_cast<int *>(unit->unknown134 + 4) = unit->y * 24;
    *reinterpret_cast<int *>(unit->unknown1c8 + 8) = unit->x;
    *reinterpret_cast<int *>(unit->unknown1c8 + 12) = unit->y;
    Part_RestartDefaultAnim(unit->parts);
}
}
