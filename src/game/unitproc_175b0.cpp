// Port LP64 override for src/unitproc_175b0.cpp (Unitproc_UpdateProvokedState).
// Uses canonical LP64 SquadMember (unit_state.h) and UnitType (unit_type.h)
// instead of local 32-bit views.
#include "unit_state.h"
#include "unit_type.h"

extern "C" {
int __fastcall Provoke_HasTeamTriggerAtPos(int mask, int team, int x, int y);
int __fastcall Provoke_FindRelatedTeamTriggerAtPos(int mask, int team, int relationship, int x, int y);
}

static inline int uncontrolledProvokedBehaviour(const UnitType *type) {
    return *reinterpret_cast<const int *>(type->unknownce8 + (0xd14 - 0xce8));
}

extern "C" void __fastcall Unitproc_UpdateProvokedState(SquadMember *unit) {
    int behaviour = uncontrolledProvokedBehaviour(unit->type);
    if ((unit->flags & 0x80) || behaviour == -1) {
        unit->flags |= 0x100;
    } else {
        unit->flags &= ~0x100;
        if (behaviour != 0) {
            if (Provoke_HasTeamTriggerAtPos(behaviour, unit->teamIndex, unit->x, unit->y) ||
                Provoke_FindRelatedTeamTriggerAtPos(behaviour, unit->teamIndex, 4, unit->x, unit->y) != -1) {
                unit->flags |= 0x100;
            }
        }
    }
}
