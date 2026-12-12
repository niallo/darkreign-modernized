// Reconstructed Tile.c routine for GOG 2.1.0.46 DKREIGN.EXE RVA [0x18ef0, 0x19045).
// Provisional binding name: @provisional_sub_18ef0@0.
// Releases all allocated tile texture, extra texture, non-standard texture,
// tile mask, and mask pixmap buffers via Game_FreeSlot and clears their slots.

extern "C" {
void __fastcall Game_FreeSlot(void *slot);

extern void *g_tileTextures[4][8][16];
extern void *g_extraTextures[8][8];
extern void *g_nsTextures[4][64];
extern void *g_tileMasks[4][64];
extern void *g_maskPixmaps[4];
}

extern "C" void __fastcall Tile_Shutdown() {
    int mip;
    int i;
    int j;
    int index;

    for (mip = 0; mip < 4; ++mip) {
        for (i = 0; i < 16; ++i) {
            for (j = 0; j < 8; ++j) {
                if (g_tileTextures[mip][j][i]) {
                    Game_FreeSlot(&g_tileTextures[mip][j][i]);
                    g_tileTextures[mip][j][i] = 0;
                }
            }
        }
        for (i = 0; i < 8; ++i) {
            for (j = 0; j < 8; ++j) {
                if (g_extraTextures[j][i]) {
                    Game_FreeSlot(&g_extraTextures[j][i]);
                    g_extraTextures[j][i] = 0;
                }
            }
        }
        for (i = 0; i < 4; ++i) {
            for (j = 0; j < 16; ++j) {
                if (g_nsTextures[mip][i * 16 + j]) {
                    Game_FreeSlot(&g_nsTextures[mip][i * 16 + j]);
                    g_nsTextures[mip][i * 16 + j] = 0;
                }
            }
        }
        index = 0;
        for (i = 0; i < 4; ++i) {
            for (j = 0; j < 16; ++j, ++index) {
                if (g_tileMasks[mip][index]) {
                    Game_FreeSlot(&g_tileMasks[mip][index]);
                    g_tileMasks[mip][index] = 0;
                }
            }
        }
    }

    // Retail retains a trailing pass over g_extraTextures[i][0..7] using the
    // loop-exit value of i (4) from the preceding tile-mask loop.
    for (j = 0; j < 8; ++j) {
        if (g_extraTextures[i][j]) {
            Game_FreeSlot(&g_extraTextures[i][j]);
            g_extraTextures[i][j] = 0;
        }
    }

    for (i = 0; i < 4; ++i) {
        if (g_maskPixmaps[i]) {
            Game_FreeSlot(&g_maskPixmaps[i]);
            g_maskPixmaps[i] = 0;
        }
    }
}
