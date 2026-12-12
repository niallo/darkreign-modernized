// GOG 2.1.0.46 DKREIGN.EXE RVA [0x70930, 0x70962) (50 bytes).
// Retail source unit clue: Unitmisc.c region (immediately before
// Unit_HighlightParts at 0x70970).
// Queue / provisional symbol provenance: provisional_sub_70930.
// Called by MeBrushBuild (0x11e493, 0x11e4b7) and MeBrushUnit (0x11f0b7) to
// restore a unit's parts to its team palette and normal display state.

#include "sortdisp.h"
#include "unit_full.h"
#include "unit_part.h"

extern "C" void __fastcall Unit_UnhighlightParts(Unit *unit)
{
    UnitPart *part;

    for (part = unit->parts; part != 0; part = part->next) {
        SortDisplay_SetPalette(part->display, unit->teamIndex);
        SortDisplay_SetState(part->display, 0);
    }
}
