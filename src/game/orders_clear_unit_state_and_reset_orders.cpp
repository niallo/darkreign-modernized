#include "unit.h"

// Retail GOG 2.1.0.46 DKREIGN.EXE RVA 0xce7a0 (15 bytes):
//   mov dword ptr [ecx+0x90], 0
//   jmp 0x4a0e40 (Unit_ResetOrders)
//
// Clears the unit's queued order type (+0x90, SquadMember::queuedOrderType)
// and tail-transfers to Unit_ResetOrders (RVA 0xa0e40).

extern "C" void __fastcall provisional_sub_a0e40(SquadMember *unit);

extern "C" void __fastcall Orders_ClearUnitStateAndResetOrders(SquadMember *unit) {
    unit->queuedOrderType = 0;
    provisional_sub_a0e40(unit);
}
