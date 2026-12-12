// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA [0x1ee40, 0x1ef6a) (298 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Mapgrid.c.
// Semantic name: Mapgrid_FindOverlayAtTile (bound in config/bindings.json as @Mapgrid_FindOverlayAtTile@8).

struct Overlay {
    int partId;
#ifdef DR_PORT_LP64
    char unknown04[128 - 4];
    int tileX;
    int tileY;
    char unknown5c[192 - 136];
#else
    char unknown04[0x54 - 0x04];
    int tileX;
    int tileY;
    char unknown5c[0x8c - 0x5c];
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

extern "C" {
extern MapgridCell **g_mapgridRows;
extern int g_mapgridWidth;
extern int g_mapgridHeight;
extern int g_mapgridOriginX;
extern int g_mapgridOriginY;
}

#define lesser(a, b) ((a) < (b) ? (a) : (b))
#define greater(a, b) ((a) > (b) ? (a) : (b))

extern "C" Overlay * __fastcall Mapgrid_FindOverlayAtTile(int tileX, int tileY) {
    int found = 0;
    Overlay *overlay;
    int cellYMax = lesser((tileY + 16) / 16, g_mapgridHeight);
    int cellXMin = greater((tileX - g_mapgridOriginX) / 16, 0);
    int cellXMax = lesser((tileX + 16) / 16, g_mapgridWidth);
    int cellYMin = greater((tileY - g_mapgridOriginY) / 16, 0);
    int cellX;
    int cellY;

    for (cellY = cellYMin; cellY < cellYMax && !found; cellY++) {
        for (cellX = cellXMin; cellX < cellXMax && !found; cellX++) {
            overlay = g_mapgridRows[cellY][cellX].overlays;
            while (overlay && !found) {
                if (overlay->tileX == tileX && overlay->tileY == tileY && overlay->partId != -1) {
                    found = 1;
                } else {
                    overlay = overlay->cellNext;
                }
            }
        }
    }

    return found ? overlay : 0;
}
