// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0x1eb00..0x1ec85 (389 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Mapgrid.c.
// Semantic name: MapGrid_ForEachOverlayInRect (bound in config/bindings.json as @MapGrid_ForEachOverlayInRect@24).

#include "sortdisp.h"

struct Overlay {
    unsigned unknown00;
    SortDisplayElement *display;
    char unknown08[0x8c - 0x08];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_140_0[40];
#endif
    Overlay *cellNext;
    Overlay *cellPrevious;
};

struct MapgridCell {
#ifdef DR_PORT_LP64
    unsigned char unknown00[224];
    Overlay *overlays;
    unsigned char unknown94[4096 - 232];
#else
    char unknown00[0x90];
    Overlay *overlays;
    char unknown94[0x75c - 0x94];
#endif
};

typedef void (__fastcall *MapgridOverlayCallback)(Overlay *overlay, void *context);

extern "C" {
extern MapgridCell **g_mapgridRows;
extern int g_mapgridWidth;
extern int g_mapgridHeight;
extern int g_mapgridOriginX;
extern int g_mapgridOriginY;

void __fastcall SortDisplay_GetBounds(SortDisplayElement *element, int *xmin, int *ymin, int *xmax, int *ymax);
}

#define lesser(a, b) ((a) < (b) ? (a) : (b))
#define greater(a, b) ((a) > (b) ? (a) : (b))

extern "C" void __fastcall MapGrid_ForEachOverlayInRect(
    MapgridOverlayCallback callback,
    void *context,
    int xmin,
    int ymin,
    int xmax,
    int ymax) {
    int cellYMax = lesser(((ymax + 23) / 24 + 15) / 16, g_mapgridHeight);
    int cellXMin = greater((xmin / 24 - g_mapgridOriginX) / 16, 0);
    int cellXMax = lesser(((xmax + 23) / 24 + 15) / 16, g_mapgridWidth);
    int cellYMin = greater((ymin / 24 - g_mapgridOriginY) / 16, 0);

    for (int y = cellYMin; y < cellYMax; y++) {
        for (int x = cellXMin; x < cellXMax; x++) {
            Overlay *overlay = g_mapgridRows[y][x].overlays;
            while (overlay) {
                Overlay *next = overlay->cellNext;
                int oxmin, oymin, oxmax, oymax;
                SortDisplay_GetBounds(overlay->display, &oxmin, &oymin, &oxmax, &oymax);
                if (oxmin < xmax && oymin < ymax && oxmax > xmin && oymax > ymin) {
                    callback(overlay, context);
                }
                overlay = next;
            }
        }
    }
}
