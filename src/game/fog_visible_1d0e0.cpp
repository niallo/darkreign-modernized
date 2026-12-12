// Fog.c rectangular tile-visibility query at RVA 0x1d0e0 ([0x1d0e0, 0x1d192), 178 bytes).
// Provenance: queue symbol @visible@20, promoted to semantic symbol @Fog_IsTileRectVisible@20.
// Callers (e.g. Weapon.c RVA 0x52446, Build.c RVA 0xa60a5, Unitact.c RVA 0xc9259) pass
// half-open tile bounds [x0, x1) x [y0, y1) and team index via __fastcall.

extern "C" {
extern unsigned char g_bypassTileVisibility;
extern unsigned char g_fogHighEnabled;
extern unsigned char g_fogLowEnabled;
extern int g_mapWidth;
extern int g_mapHeight;
extern unsigned short **g_teamVisibleTiles[9];
}

extern "C" int __fastcall Fog_IsTileRectVisible(int x0, int y0, int x1, int y1, int team) {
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
