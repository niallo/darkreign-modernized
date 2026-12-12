// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0x771b0..0x771dd (45 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c (queue symbol: provisional_sub_771b0).
// Semantic name: Ovl_SetHighlightDisplay (@Ovl_SetHighlightDisplay@4).
//
// Reads the current display state of overlay->display, applies highlight palette 16
// and display state 8, and returns the previous display state.

#include "sortdisp.h"

struct Overlay {
    unsigned unknown00;
    SortDisplayElement *display;
};

extern "C" {
unsigned __fastcall SortDisplay_GetState(SortDisplayElement *element); // RVA 0x7ce70

unsigned __fastcall Ovl_SetHighlightDisplay(Overlay *overlay) {
    unsigned previousState = SortDisplay_GetState(overlay->display);
    SortDisplay_SetPalette(overlay->display, 16);
    SortDisplay_SetState(overlay->display, 8);
    return previousState;
}
}
