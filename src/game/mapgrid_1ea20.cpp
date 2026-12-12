// LP64 override for src/mapgrid_1ea20.cpp (Mapgrid_UnlinkOverlay).
// Uses canonical Overlay from overlay.h and 4096B MapgridCell matching
// port/overrides/mapgrid_1e910.cpp.

#include "overlay.h"
#include "sortdisp.h"

struct MapgridCell {
    unsigned char unknown00[224];
    Overlay *overlays;
    unsigned char unknown94[4096 - 232];
};

extern "C" {
extern MapgridCell **g_mapgridRows;
extern int g_mapWidth;
extern int g_mapHeight;

void __fastcall SortDisplay_GetBounds(SortDisplayElement *element, int *xmin, int *ymin, int *xmax, int *ymax);
}

extern "C" void __fastcall Mapgrid_UnlinkOverlay(Overlay *overlay) {
    int xmin;
    int ymin;
    int ymax;
    int xmax;

    SortDisplay_GetBounds(overlay->display, &xmin, &ymin, &xmax, &ymax);

    int tileY = ymin / 24;
    if (tileY <= 0) {
        tileY = 0;
    }
    if (tileY >= g_mapHeight - 1) {
        tileY = g_mapHeight - 1;
    }
    MapgridCell *row = g_mapgridRows[tileY / 16];

    int tileX = xmin / 24;
    if (tileX <= 0) {
        tileX = 0;
    }
    if (tileX >= g_mapWidth - 1) {
        tileX = g_mapWidth - 1;
    }

    MapgridCell *cell = &row[tileX / 16];
    if (overlay->cellPrevious) {
        overlay->cellPrevious->cellNext = overlay->cellNext;
    } else {
        cell->overlays = overlay->cellNext;
    }
    if (overlay->cellNext) {
        overlay->cellNext->cellPrevious = overlay->cellPrevious;
    }
    overlay->cellNext = 0;
    overlay->cellPrevious = 0;
}
