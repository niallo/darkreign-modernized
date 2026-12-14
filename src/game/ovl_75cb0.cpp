#include "battle_camera.h"
// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0x75cb0, 0x75cd8) (40 bytes).
// Proposed semantic name: Ovl_UpdateVisibleOverlays (queue symbol: sub_75cb0).
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c (asserts at 0x75c07 and 0x75d39).
// Visits all overlays intersecting the current 456x456-pixel map viewport
// [g_mapViewX, g_mapViewX + 0x1c8] x [g_mapViewY, g_mapViewY + 0x1c8] and
// invokes Ovl_UpdateVisibleOverlayCallback (RVA 0x75ce0) on each.

struct Overlay;

typedef void (__fastcall *MapGridOverlayCallback)(Overlay *overlay, void *context);

extern "C" {
extern int g_mapViewX; // RVA 0x1d3df0 (_g_mapViewX)
extern int g_mapViewY; // RVA 0x1d3df4 (_g_mapViewY)

void __fastcall Ovl_UpdateVisibleOverlayCallback(Overlay *overlay, void *context); // RVA 0x75ce0 (unbound)
void __fastcall MapGrid_ForEachOverlayInRect(
    MapGridOverlayCallback callback,
    void *context,
    int minX,
    int minY,
    int maxX,
    int maxY); // RVA 0x1eb00 (unbound)
}

extern "C" void __fastcall Ovl_UpdateVisibleOverlays() {
    MapGrid_ForEachOverlayInRect(
        Ovl_UpdateVisibleOverlayCallback,
        0,
        g_mapViewX,
        g_mapViewY,
        g_mapViewX + BattleSpanX() + 8,
        g_mapViewY + BattleSpan() + 8);
}
