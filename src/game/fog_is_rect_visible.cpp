// Fog.c rectangular pixel-bounds visibility query at RVA 0x1d1a0 ([0x1d1a0, 0x1d28e), 238 bytes).
// Queue symbol: @Fog_IsRectVisible@20.
// Converts pixel bounds [left, top, right, bottom] into half-open 24x24 tile bounds
// [left / 24, (right + 23) / 24) x [top / 24, (bottom + 23) / 24), clamps to [0, g_mapWidth) x [0, g_mapHeight),
// and checks whether any tile in g_teamVisibleTiles[team] has visibility > 0x8000.

extern "C" {
extern unsigned char g_bypassTileVisibility; // RVA 0x1c9eac
extern unsigned char g_fogHighEnabled;       // RVA 0x1c9ea8
extern unsigned char g_fogLowEnabled;        // RVA 0x1c9ea4
extern int g_mapWidth;                       // RVA 0x1e5a7c
extern int g_mapHeight;                      // RVA 0x1e5a80
extern unsigned short **g_teamVisibleTiles[9]; // RVA 0x3425c0
}

static inline int __fastcall Fog_IsTileRectVisibleInline(int x0, int y0, int x1, int y1, int team) {
    if (g_bypassTileVisibility)
        return 1;
    if (!g_fogHighEnabled && !g_fogLowEnabled)
        return 1;

    x0 = (x0 > 0) ? x0 : 0;
    x1 = (x1 < g_mapWidth) ? x1 : g_mapWidth;
    y0 = (y0 > 0) ? y0 : 0;
    y1 = (y1 < g_mapHeight) ? y1 : g_mapHeight;

    for (int y = y0; y < y1; ++y) {
        for (int x = x0; x < x1; ++x) {
            if (g_teamVisibleTiles[team][y][x] > 0x8000)
                return 1;
        }
    }
    return 0;
}

extern "C" int __fastcall Fog_IsRectVisible(int left, int top, int right, int bottom, int team) {
    return Fog_IsTileRectVisibleInline(left / 24, top / 24, (right + 23) / 24, (bottom + 23) / 24, team);
}
