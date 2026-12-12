// LP64 override for src/unit_set_tenacity.cpp (Unit_SetTenacity, RVA 0x70710).
// Uses canonical LP64 SquadMember layout from unit_state.h instead of i386 byte offsets.

#include "unit_state.h"
#include <cstring>

extern "C" void __fastcall Unit_SetTenacity(SquadMember *unit, int tenacity)
{
    unit->activeTenacity = tenacity;
    unit->tenacity = tenacity;
    if (unit->order == 1) {
        int pos[2] = { unit->x, unit->y };
        std::memcpy(unit->unknown74, pos, sizeof(pos));
    }
}
