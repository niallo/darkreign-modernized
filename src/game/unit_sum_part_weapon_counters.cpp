// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x6fee0, 0x6ff06) (38 bytes)
// Legacy binding: @provisional_sub_6fee0@4
// Source unit: Unitmisc.c
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Walks a unit's UnitPart linked list (unit->parts at +0x218, part->next at
// +0xb8) and sums the per-part weapon counter returned by provisional_sub_6a000
// (RVA 0x6a000, src/parts_sum_counter.cpp).

#include "unit.h"
#include "unit_part.h"

extern "C" {

int __fastcall provisional_sub_6a000(UnitPart *part);

int __fastcall Unit_SumPartWeaponCounters(SquadMember *unit)
{
    UnitPart *part;
    int total = 0;
    part = unit->parts;
    while (part) {
        total += provisional_sub_6a000(part);
        part = part->next;
    }
    return total;
}

}
