// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0x6ed40..0x6ed64 (36 bytes).
// Source unit: Unitmisc.c (queue symbol: sub_6ed40).
// Semantic name: Unitmisc_RestorePartsCounters (original symbol name unresolved).
// Callers: 0x417b11 (passes 100), 0x4c689b, 0x4c6941.
// Walks a unit's linked list of UnitPart instances (unit->parts at +0x218,
// part->next at +0xb8) and restores each part's counters by `percent` via
// Parts_RestoreCounters (RVA 0x68790, claimed as @provisional_sub_68790@8).

#include "unit.h"
#include "unit_part.h"

extern "C" {
void __fastcall Parts_RestoreCounters(UnitPart *part, int percent);
}

extern "C" void __fastcall Unitmisc_RestorePartsCounters(SquadMember *unit, int percent) {
    for (UnitPart *part = unit->parts; part != 0; part = part->next) {
        Parts_RestoreCounters(part, percent);
    }
}
