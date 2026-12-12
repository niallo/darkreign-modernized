// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0x76f90..0x76fc5 (53 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c (queue symbol: sub_76f90).
// Semantic name: Ovl_RevealAllOverlays (original symbol name unresolved).

#include "sortdisp.h"

struct Overlay {
    unsigned unknown00;
    SortDisplayElement *display;
    SortDisplayElement *secondaryDisplay;
    unsigned unknown0c[29];
    unsigned char hiddenByFog;
    unsigned char markedForRemoval;
    unsigned short unknown82;
    Overlay *next;
};

extern "C" {
// Bound in config/bindings.json as _statsEntryHead (RVA 0x1e8158);
// in Ovl.c this global holds the head of the active Overlay linked list.
extern Overlay *statsEntryHead;

void __fastcall SortDisplay_Show(SortDisplayElement *element);
}

extern "C" void __fastcall Ovl_RevealAllOverlays() {
    for (Overlay *overlay = statsEntryHead; overlay; overlay = overlay->next) {
        SortDisplay_Show(overlay->display);
        if (overlay->secondaryDisplay) {
            SortDisplay_Show(overlay->secondaryDisplay);
        }
        overlay->hiddenByFog = 0;
    }
}
