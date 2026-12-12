// GOG 2.1.0.46 DKREIGN.EXE RVA 0xc46b0, 70 retail bytes ([0xc46b0, 0xc46f6)).
// Source unit: Build.c (between UpdateBuilding at 0xc44c0 and Build_CompleteConstruction at 0xc47a0).
// Existing binding reused: @Build_SetOverlayPalette@12.

#include "building_full.h"

extern "C" {

void __fastcall Ovl_SetPaletteMode(Overlay *overlay, unsigned mode, unsigned palette);  // RVA 0x754e0

void __fastcall Build_SetOverlayPalette(Building *building, unsigned mode, unsigned palette) {
    Ovl_SetPaletteMode(building->primaryOverlay, mode, palette);
    Ovl_SetPaletteMode(building->secondaryOverlay, mode, palette);
    if (building->animOverlay) {
        Ovl_SetPaletteMode(building->animOverlay, mode, palette);
    }
    if (building->statusOverlay) {
        Ovl_SetPaletteMode(building->statusOverlay, mode, palette);
    }
}

}  // extern "C"
