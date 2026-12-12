// LP64 override for src/mapgrid_1def0.cpp (Mapgrid_MarkDirtyRect).
// Places dirtyMask at offset 4092 inside the 4096B LP64 MapgridCell stride.

struct MapgridDirtyCell {
#ifdef DR_PORT_LP64
    unsigned char unknown00[4092];
    unsigned char dirtyMask;
    unsigned char unknownTail[3];
#else
    char unknown00[0x98];
    unsigned char dirtyMask;
    char unknown99[0x75c - 0x99];
#endif
};

extern "C" {
extern MapgridDirtyCell **g_mapgridRows;
extern int g_mapgridWidth;
extern int g_mapgridHeight;
extern int g_mapgridOriginX;
extern int g_mapgridOriginY;
}

extern "C" void __fastcall Mapgrid_MarkDirtyRect(
    int x0,
    int y0,
    int x1,
    int y1,
    unsigned char mask) {
    int xStart = (x0 - g_mapgridOriginX) / 16;
    xStart = (xStart > 0) ? xStart : 0;

    int xEnd = (x1 + 15) / 16;
    xEnd = (xEnd < g_mapgridWidth) ? xEnd : g_mapgridWidth;

    int yEnd = (y1 + 15) / 16;
    yEnd = (yEnd < g_mapgridHeight) ? yEnd : g_mapgridHeight;

    int yStart = (y0 - g_mapgridOriginY) / 16;
    yStart = (yStart > 0) ? yStart : 0;

    for (int y = yStart; y < yEnd; ++y) {
        for (int x = xStart; x < xEnd; ++x) {
            g_mapgridRows[y][x].dirtyMask |= mask;
        }
    }
}
