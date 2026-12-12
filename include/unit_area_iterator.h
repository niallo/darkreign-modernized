#pragma once

#include "dr_types.h"
#include "unit_state.h"

// Shared MapgridUnit / UnitAreaIterator declarations matching Iterate.c
// (UnitAreaIterator_Start at RVA 0x6b820, UnitAreaIterator_Next at RVA 0x6ba70).
// MapgridUnit extends SquadMember (0x21c bytes) with intrusive team and mapgrid cell links.
struct MapgridUnit {
    SquadMember base;


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_540_0[24];
#endif
    MapgridUnit *nextInTeam; // +0x21c
    MapgridUnit *prevInCell; // +0x220
    MapgridUnit *nextInCell; // +0x224
};

struct UnitAreaIterator {
    int mode;                                             // +0x00 (IT_MAPGRIDUNIT == 3)
    int firstColumn, firstRow, lastColumn, lastRow;       // +0x04..+0x13
    int minX, minY, maxX, maxY;                           // +0x14..+0x23
    int team, relationshipMask, movementType;             // +0x24..+0x2f
    int currentTeam, column, row;                         // +0x30..+0x3b
    MapgridUnit *current;                                 // +0x3c
};

DR_I386_SIZE_CHECK(DrMapgridUnitSizeCheck, sizeof(MapgridUnit) == 0x228);
DR_I386_SIZE_CHECK(DrUnitAreaIteratorSizeCheck, sizeof(UnitAreaIterator) == 0x40);

extern "C" {
void __fastcall UnitAreaIterator_Start(
    UnitAreaIterator *iterator,
    int team,
    int relationshipMask,
    int movementType,
    int minX,
    int minY,
    int maxX,
    int maxY);
MapgridUnit *__fastcall UnitAreaIterator_Next(UnitAreaIterator *iterator);
}
