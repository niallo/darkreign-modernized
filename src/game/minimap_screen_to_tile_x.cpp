// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x2bdd0, 0x2bdf8) (40 bytes).
// Queue symbol: @Minimap_ScreenToTileX@4 (config/bindings.json: @Minimap_ScreenToTileX@4).
// Converts a screen X coordinate to a clamped minimap tile X coordinate in [1, g_mapWidth - 1].

struct MinimapBounds {
    unsigned short x, y, width, height;
};

extern "C" {
extern int g_mapWidth;              // RVA 0x1e5a7c (_g_mapWidth)
extern MinimapBounds minimapBounds; // RVA 0x34713c (_minimapBounds; .x at 0x34713c)
extern int minimapOffsetX;          // RVA 0x347134 (_minimapOffsetX)
}

extern "C" int __fastcall Minimap_ScreenToTileX(int screenX) {
    int tileX = minimapOffsetX + (screenX - minimapBounds.x);
    if (tileX <= 0) {
        tileX = 1;
    }
    if (tileX >= g_mapWidth) {
        tileX = g_mapWidth - 1;
    }
    return tileX;
}
