// LP64 override for src/unit_act_set_board_transport_order.cpp (UnitAct_SetBoardTransportOrder, RVA 0xa1f10).
// Matches LP64 SquadMember layout in port/overrides/unitact_process_order.cpp (case 10).

#include "unit.h"
#include "unit_id_handle.h"

extern "C" {
int __fastcall Unit_CanTransportUnit(SquadMember *transport, SquadMember *passenger);
void __fastcall Unit_StopMotion(SquadMember *unit);
void __fastcall UnitId_Set(UnitId *ref, SquadMember *unit);
extern unsigned int g_gameTick;

void __fastcall UnitAct_SetBoardTransportOrder(SquadMember *unit, SquadMember *transport) {
    if (Unit_CanTransportUnit(transport, unit)) {
        Unit_StopMotion(unit);
        unit->order = 10;
        UnitId_Set(reinterpret_cast<UnitId *>(&unit->destinationX), transport);
        unit->moveRequest = 0;
        unit->orderTick = g_gameTick;
    }
}
}
