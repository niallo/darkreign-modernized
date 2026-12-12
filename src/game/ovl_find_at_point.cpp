// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0x76a70..0x76a9d (45 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c.
// Legacy bindings at RVA 0x76a70: @helper_76a70@8, @provisional_076a70@8.
// Semantic name: Ovl_FindAtPoint (@Ovl_FindAtPoint@8).
//
// Searches the 1x1 world-coordinate rectangle [x, x+1) x [y, y+1) via
// MapGrid_ForEachOverlayInRect using callback Ovl_SelectActiveOverlayCallback (RVA 0x76a50),
// which records any overlay not marked for removal whose id != -1.

struct Overlay;

typedef void (__fastcall *MapgridOverlayCallback)(Overlay *overlay, void *context);

extern "C" {
void __fastcall Ovl_SelectActiveOverlayCallback(Overlay *overlay, void *context); // RVA 0x76a50
void __fastcall MapGrid_ForEachOverlayInRect(
    MapgridOverlayCallback callback,
    void *context,
    int xmin,
    int ymin,
    int xmax,
    int ymax); // RVA 0x1eb00

Overlay *__fastcall Ovl_FindAtPoint(int x, int y) {
    Overlay *found = 0;
    MapGrid_ForEachOverlayInRect(Ovl_SelectActiveOverlayCallback, &found, x, y, x + 1, y + 1);
    return found;
}
}
