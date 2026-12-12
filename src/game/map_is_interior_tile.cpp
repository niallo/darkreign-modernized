// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x3e790, 0x3e7b3) (35 bytes).
// Existing binding: @Map_IsInteriorTile@8.
// Returns 1 if (tileX, tileY) lies strictly inside (0, g_mapWidth) x (0, g_mapHeight),
// otherwise returns 0.

extern "C" {

extern int g_mapWidth;  // 0x1e5a7c
extern int g_mapHeight; // 0x1e5a80

int __fastcall Map_IsInteriorTile(int tileX, int tileY) {
    if (tileX > 0 && tileY > 0 && g_mapWidth > tileX && g_mapHeight > tileY) {
        return 1;
    }
    return 0;
}

}
