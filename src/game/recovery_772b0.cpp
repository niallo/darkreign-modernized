#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x772b0, 0x7734a) (154 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c (queue alias: provisional_sub_772b0).
// Semantic name: Ovl_MirrorAllOverlays (original symbol name unresolved).

#include "sortdisp.h"
#include <stddef.h>

struct Overlay {
    int id;                               // +0x00
    SortDisplayElement *display;          // +0x04
    SortDisplayElement *secondaryDisplay; // +0x08
    unsigned char unknown0c[0x48];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_84_0[32];
#endif
    int tileX;                            // +0x54
    int tileY;                            // +0x58
    unsigned char unknown5c[0x0c];
    int pixelX;                           // +0x68
    int pixelY;                           // +0x6c
    unsigned char unknown70[0x14];
    Overlay *next;                        // +0x84
};

DR_I386_SIZE_CHECK(OverlayDisplayCheck, offsetof(Overlay, display) == 0x04);
DR_I386_SIZE_CHECK(OverlaySecondaryCheck, offsetof(Overlay, secondaryDisplay) == 0x08);
DR_I386_SIZE_CHECK(OverlayTileXCheck, offsetof(Overlay, tileX) == 0x54);
DR_I386_SIZE_CHECK(OverlayPixelXCheck, offsetof(Overlay, pixelX) == 0x68);
DR_I386_SIZE_CHECK(OverlayNextCheck, offsetof(Overlay, next) == 0x84);

extern "C" {
extern int g_mapWidth; // RVA 0x1e5a7c (_data_1e5a7c): map width in tiles
extern int g_mapHeight; // RVA 0x1e5a80 (_data_1e5a80): map height in tiles

void __fastcall Mapgrid_UnlinkOverlay(Overlay *overlay);
void __fastcall Mapgrid_AddOverlay(Overlay *overlay);
void __fastcall SortDisplay_SetPosition(SortDisplayElement *element, int x, int y);
}

extern "C" void __fastcall Ovl_MirrorAllOverlays(Overlay *overlay) {
    while (overlay) {
        if (overlay->id != -1) {
            int dx = g_mapWidth - 2 * overlay->tileX - 1;
            int dy = g_mapHeight - 2 * overlay->tileY - 1;
            if (overlay) {
                int newX = overlay->tileX + dx;
                int newY = overlay->tileY + dy;
                Mapgrid_UnlinkOverlay(overlay);
                overlay->tileX = newX;
                overlay->tileY = newY;
                overlay->pixelX = newX * 24;
                overlay->pixelY = newY * 24;
                SortDisplay_SetPosition(overlay->display, overlay->pixelX, overlay->pixelY);
                if (overlay->secondaryDisplay) {
                    SortDisplay_SetPosition(overlay->secondaryDisplay, overlay->pixelX, overlay->pixelY);
                }
                Mapgrid_AddOverlay(overlay);
            }
        }
        overlay = overlay->next;
    }
}
