// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x2be00, 0x2be28) (40 bytes).
// Queue symbol: @Minimap_ScreenToTileY@4 (config/bindings.json: @Minimap_ScreenToTileY@4).
// Converts a screen Y coordinate to a clamped minimap tile Y coordinate in [1, g_mapHeight - 1].

struct MinimapBounds {
    unsigned short x, y, width, height;
};

extern "C" {
extern int g_mapHeight;             // RVA 0x1e5a80 (_g_mapHeight)
extern MinimapBounds minimapBounds; // RVA 0x34713c (_minimapBounds; .y at 0x34713e)
extern int minimapOffsetY;          // RVA 0x347138 (_minimapOffsetY)
}

extern "C" int __fastcall Minimap_ScreenToTileY(int screenY) {
    int tileY = minimapOffsetY + (screenY - minimapBounds.y);
    if (tileY <= 0) {
        tileY = 1;
    }
    if (tileY >= g_mapHeight) {
        tileY = g_mapHeight - 1;
    }
    return tileY;
}
