// GOG 2.1.0.46 DKREIGN.EXE RVA [0x75ce0, 0x75d1f) (63 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c.
// Queue provenance: @Ovl_UpdateVisibleOverlayCallback@8.
// Advances primary and optional secondary animation iterators for unpaused
// overlays with a valid typeIndex, then refreshes their display sprites.

#include "anim.h"
#include "overlay_type.h"
#include "sortdisp.h"

struct Overlay {
    unsigned flags;                      // +0x00
    SortDisplayElement *display;         // +0x04
    SortDisplayElement *secondaryDisplay;// +0x08
    AnimIterator primaryAnim;            // +0x0c .. +0x2b
    AnimIterator secondaryAnim;          // +0x2c .. +0x4b
    int typeIndex;                       // +0x4c
    unsigned pad50[12];                  // +0x50 .. +0x7f
    unsigned char hiddenByFog;           // +0x80
    unsigned char paused;                // +0x81
};

extern "C" {
extern OverlayType g_overlayTypes[]; // RVA 0x319260 (_g_overlayTypes)
void __fastcall AnimIterator_Advance(AnimIterator *iter); // RVA 0x984a0
void __fastcall Ovl_UpdateDisplaySprites(Overlay *overlay); // RVA 0x753d0

void __fastcall Ovl_UpdateVisibleOverlayCallback(Overlay *overlay, int)
{
    if (!overlay->paused) {
        if (overlay->typeIndex != -1) {
            AnimIterator_Advance(&overlay->primaryAnim);
            if (g_overlayTypes[overlay->typeIndex].unknown154[1]) {
                AnimIterator_Advance(&overlay->secondaryAnim);
            }
        }
    }
    Ovl_UpdateDisplaySprites(overlay);
}
}
