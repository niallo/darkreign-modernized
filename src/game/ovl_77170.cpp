#include "dr_types.h"
// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0x77170..0x7718e (30 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c (queue symbol: sub_77170).
// Semantic name: Ovl_UnlinkAllOverlays (original symbol name unresolved).
// Caller: 0x48eca4 calls with no arguments during map/overlay teardown.

#include "sortdisp.h"
#include <stddef.h>

// Provisional Overlay layout matching src/ovl_update_visibility.cpp (next at +0x84).
struct Overlay {
    unsigned unknown00;
    SortDisplayElement *display;
    SortDisplayElement *secondaryDisplay;
    unsigned unknown0c[16];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_76_0[32];
#endif
    int typeIndex;
    unsigned unknown50[5];
    int frame;
    unsigned unknown68[6];
    unsigned char hiddenByFog;
    unsigned char markedForRemoval;
    unsigned short unknown82;
    Overlay *next;
    Overlay *previous;
    Overlay *cellNext;
};

DR_I386_SIZE_CHECK(OverlayNextOffset, offsetof(Overlay, next) == 0x84);

extern "C" {
// Bound in config/bindings.json as _statsEntryHead (RVA 0x1e8158);
// Ovl.c line 72 asserts 'overlays' on this list head.
extern Overlay *statsEntryHead;
void __fastcall Mapgrid_UnlinkOverlay(Overlay *overlay);
}

extern "C" void __fastcall Ovl_UnlinkAllOverlays() {
    Overlay *overlay = statsEntryHead;
    while (overlay) {
        Mapgrid_UnlinkOverlay(overlay);
        overlay = overlay->next;
    }
}
