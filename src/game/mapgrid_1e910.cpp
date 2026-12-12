// Retail provenance: GOG 2.1.0.46 DKREIGN.EXE, Mapgrid.c
// RVA 0x1e910..0x1ea11 (257 bytes), provisional_sub_1e910 -> Mapgrid_AddOverlay
// Profile: vc42-squad

#include "overlay.h"
#include "sortdisp.h"

struct MapgridOverlayCell {
    char unknown00[224];
    Overlay *overlayHead;
    char unknown94[4096 - 232];
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern MapgridOverlayCell **g_mapgridRows;
extern int g_mapgridOriginX;
extern int g_mapgridOriginY;

void __fastcall SortDisplay_GetBounds(SortDisplayElement *element, int *xmin, int *ymin, int *xmax, int *ymax);
}

#define lesser(a, b) ((a) < (b) ? (a) : (b))
#define greater(a, b) ((a) > (b) ? (a) : (b))

extern "C" void __fastcall Mapgrid_AddOverlay(Overlay *overlay) {
    int xmin, ymin, xmax, ymax;
    SortDisplay_GetBounds(overlay->display, &xmin, &ymin, &xmax, &ymax);

    int tileX = xmin / 24;
    int tileY = ymin / 24;
    int widthTiles = (xmax + 23) / 24 - tileX;
    int heightTiles = (ymax + 23) / 24 - tileY;

    tileX = greater(tileX, 0);
    tileX = lesser(g_mapWidth - 1, tileX);
    tileY = greater(tileY, 0);
    tileY = lesser(g_mapHeight - 1, tileY);

    MapgridOverlayCell *cell = &g_mapgridRows[tileY / 16][tileX / 16];

    g_mapgridOriginX = greater(widthTiles, g_mapgridOriginX);
    g_mapgridOriginY = greater(heightTiles, g_mapgridOriginY);

    Overlay *oldHead = cell->overlayHead;
    overlay->cellNext = oldHead;
    overlay->cellPrevious = 0;
    if (oldHead) {
        oldHead->cellPrevious = overlay;
    }
    cell->overlayHead = overlay;
}
