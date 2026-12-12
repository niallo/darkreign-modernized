// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// (decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Retail span: [0x6ff10, 0x6ff36) (38 bytes)
// Legacy binding to rename: @provisional_sub_6ff10@4 -> @Unit_SumPartWeaponField@4
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Walks a unit's linked list of UnitPart records (Unit +0x218 -> UnitPart +0xb8)
// and sums the per-part weapon field value returned by provisional_sub_69fa0 (0x69fa0).

#include "unit_full.h"
#include "unit_part.h"

extern "C" {
int __fastcall provisional_sub_69fa0(UnitPart *part);

int __fastcall Unit_SumPartWeaponField(Unit *unit) {
    UnitPart *part;
    int total = 0;
    for (part = unit->parts; part != 0; part = part->next) {
        total += provisional_sub_69fa0(part);
    }
    return total;
}
}
