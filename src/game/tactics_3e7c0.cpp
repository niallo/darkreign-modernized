// Dark Reign GOG 2.1.0.46 DKREIGN.EXE [0x3e7c0, 0x3e86a) (170 bytes)
// Queue symbol: @helper_3e7c0@16
// Semantic name: MapView_InvalidateTileRect (inferred from MapView_ResetDrawState at 0x3dc70
// and MapView tile-cache flag updates at 0x3e400).

extern "C" {
extern int g_mapViewTileX;                       // RVA 0x1d3df8
extern int g_mapViewTileY;                       // RVA 0x1d3dfc
extern unsigned char g_mapViewTileFlags[20][20]; // RVA 0x219200
}

static inline int clampViewTile(int value, int minTile, int maxTile) {
    int clamped = maxTile < value ? maxTile : value;
    return clamped > minTile ? clamped : minTile;
}

extern "C" void __fastcall MapView_InvalidateTileRect(int left, int top, int right, int bottom) {
    int x0 = clampViewTile(left, g_mapViewTileX, g_mapViewTileX + 19);
    int x1 = clampViewTile(right, g_mapViewTileX, g_mapViewTileX + 19);
    int y0 = clampViewTile(top, g_mapViewTileY, g_mapViewTileY + 19);
    int y1 = clampViewTile(bottom, g_mapViewTileY, g_mapViewTileY + 19);

    for (int y = y0; y <= y1; ++y) {
        for (int x = x0; x <= x1; ++x) {
            g_mapViewTileFlags[y % 20][x % 20] = 0x80;
        }
    }
}
