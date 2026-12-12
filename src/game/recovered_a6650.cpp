// Independent reconstruction from decoded GOG 2.1.0.46 DKREIGN.EXE,
// RVA [0xa6650, 0xa66b6). Original function name remains unknown.
// Shared views describe observed offsets, not a complete original class.
#include "unit.h"
#include "unit_part.h"

extern "C" {
extern unsigned g_gameTick;
void __fastcall UnitPart_ResetMotion(UnitPart *part);
void __fastcall Unit_RequestMove(SquadMember *unit, int x, int y, unsigned request);

void __fastcall provisional_Unitact_c_routine_at_0xa6650(
    SquadMember *unit, int x, int y, unsigned request)
{
    for (UnitPart *part = unit->parts; part; part = part->next)
        UnitPart_ResetMotion(part);
    Unit_RequestMove(unit, x, y, request);
    unit->order = 2;
    unit->orderTick = g_gameTick;
    unit->destinationX = x;
    unit->destinationY = y;
    unit->moveRequest = request;
    unit->field6c = 0;
}
}
