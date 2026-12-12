// Port LP64 override for src/recovery_41fe0.cpp (Unit_RequestStopMotion).
// Uses canonical LP64 SquadMember (unit_state.h) instead of local 32-bit view.
#include "unit_state.h"

extern "C" {
extern unsigned int g_gameTick;
void __fastcall UnitPart_ResetMotion(void *part);
void __fastcall Unit_RefreshMotion(void *unit);
}

extern "C" void __fastcall Unit_RequestStopMotion(SquadMember *unit) {
    if (unit->motionState == 1 || (unit->flags & 0x8) != 0) {
        unit->pendingAction = 7;
        return;
    }

    UnitPart_ResetMotion(unit->parts);
    unit->motionState = 2;
    unit->waitUntil = g_gameTick + 100;
    Unit_RefreshMotion(unit);
}
