#include "dr_types.h"
// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA [0xa2690, 0xa2780) (240 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Unitact.c (line 2557 / 0x9fd; queue symbol: provisional_sub_a2690).
// Semantic name: UnitAct_SetCornerSpan (descriptive name; original spelling unproven).
//
// Updates tile corner values across a clipped horizontal span [xStart, xEnd] on row y
// for tiles whose existing corner code is in [1, 9], destroys any destructible overlay
// (OverlayType::flags & 2) centered on each modified tile, and invalidates the tile span.

#include <stddef.h>

#include "map_element.h"
#include "overlay_type.h"
#include "retail_strings.h"

struct UnitActOverlay {
    unsigned char unknown00[0x4c];
    int typeIndex;
    unsigned char unknown50[0x20];
    int health;
};

DR_I386_SIZE_CHECK(UnitActOverlayTypeIndexOffset, offsetof(UnitActOverlay, typeIndex) == 0x4c);
DR_I386_SIZE_CHECK(UnitActOverlayHealthOffset, offsetof(UnitActOverlay, health) == 0x70);
DR_I386_SIZE_CHECK(UnitActOverlayTypeSize, sizeof(OverlayType) == 0x180);
DR_I386_SIZE_CHECK(UnitActOverlayTypeFlagsOffset, offsetof(OverlayType, flags) == 0x17c);

extern "C" {
extern int g_mapWidth;                          // RVA 0x1e5a7c
extern int g_mapHeight;                         // RVA 0x1e5a80
extern const char retail_source_path_001f65c4[]; // RVA 0x1f65c4 ("D:\\Dev\\Projects\\DarkReign\\Unitact.c")
extern OverlayType g_overlayTypes[];            // RVA 0x319260 (+0x17c flags -> 0x3193dc)

MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line); // RVA 0x6c9c0
void __fastcall Map_SetCorner(int x, int y, int corner);                             // RVA 0x3c560
UnitActOverlay *__fastcall Ovl_FindAtPoint(int pixelX, int pixelY);                     // RVA 0x76a70
void __fastcall Ovl_Damage(UnitActOverlay *overlay, int damage);                   // RVA 0x76aa0
void __fastcall MapView_InvalidateTileRect(int left, int top, int right, int bottom); // RVA 0x3e7c0
}

extern "C" void __fastcall UnitAct_SetCornerSpan(int y, int xStart, int xEnd, int corner) {
    if (y < 0 || xEnd < 0 || y >= g_mapHeight || xStart >= g_mapWidth)
        return;
    if (xStart < 0)
        xStart = 0;
    if (xEnd >= g_mapWidth)
        xEnd = g_mapWidth - 1;

    for (int x = xStart; x <= xEnd; ++x) {
        unsigned short cornerType = Line_MapElementAt(
            x,
            y,
            DR_STR(retail_source_path_001f65c4, "D:\\Dev\\Projects\\DarkReign\\Unitact.c"),
            2557)->words[2] & 0xf;
        if (cornerType != 0 && cornerType < 10) {
            Map_SetCorner(x, y, corner);
            UnitActOverlay *overlay = Ovl_FindAtPoint(x * 24 + 12, y * 24 + 12);
            if (overlay && (g_overlayTypes[overlay->typeIndex].flags & 2)) {
                Ovl_Damage(overlay, overlay->health);
            }
        }
    }

    MapView_InvalidateTileRect(xStart, y, xEnd, y);
}
