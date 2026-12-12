// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Retail span: [0x73ae0, 0x73b09) (41 bytes)
// Symbol: @Unit_RefreshPartPositions@4
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Iterates over all parts in unit->parts (+0x218, linked via UnitPart::next at +0xb8),
// calling UnitPart_UpdateDisplayPosition (RVA 0x67ac0) on each, then updates the
// unit's shadow display via Unit_UpdateShadowDisplay (RVA 0x736d0).

#include "unit.h"
#include "unit_part.h"

extern "C" {
void __fastcall provisional_sub_67ac0(UnitPart *part); // RVA 0x67ac0
void __fastcall Unit_UpdateShadowDisplay(SquadMember *unit);    // RVA 0x736d0

void __fastcall Unit_RefreshPartPositions(SquadMember *unit) {
    for (UnitPart *part = unit->parts; part != 0; part = part->next) {
        provisional_sub_67ac0(part);
    }
    Unit_UpdateShadowDisplay(unit);
}
}
