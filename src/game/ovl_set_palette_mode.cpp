#include "overlay.h"
#include "sortdisp.h"

static inline SortDisplayElement *overlayDisplay(Overlay *overlay) {
    return overlay->display;
}

extern "C" void __fastcall Ovl_SetPaletteMode(Overlay *overlay, unsigned state, unsigned palette) {
    SortDisplay_SetState(overlayDisplay(overlay), state);
    SortDisplay_SetPalette(overlayDisplay(overlay), palette);
}
