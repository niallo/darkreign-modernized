// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x70970, 0x709a1) (49 bytes).
// Original source unit clue: Unitmisc.c region (adjacent to Unit_GetRegion at 0x707c0).
// Queue / provisional symbol provenance: provisional_sub_70970.
// Called by MeBrushBuild (0x11e3fd, 0x11e421) and MeBrushUnit (0x11f0a7) to highlight a unit's parts.

#include "sortdisp.h"
#include "unit_full.h"
#include "unit_part.h"

extern "C" void __fastcall Unit_HighlightParts(Unit *unit) {
    for (UnitPart *part = unit->parts; part != 0; part = part->next) {
        SortDisplay_SetPalette(part->display, 16);
        SortDisplay_SetState(part->display, 8);
    }
}
