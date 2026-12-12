// Reconstructed Tile.c routine for GOG 2.1.0.46 DKREIGN.EXE RVA [0x189c0, 0x18b6f).
// Provisional binding name: @provisional_sub_189c0@0.
// Builds mip levels 1..3 for tile textures, non-standard tile textures, and tile masks
// from their base (mip 0) buffers loaded by Tile.c (caller at RVA 0x18e6a).

#include "game_error.h"
#include "retail_strings.h"

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
// Legacy bound externs from config/bindings.json (Tile.c downsample helpers):
//   0x18480 -> @provisional_sub_18480@12 (8-bit texture mip downsample)
//   0x18580 -> @provisional_sub_18580@12 (32-bit mask mip downsample)
void __fastcall Tile_DownsampleTexture(void *dst, const void *src, int mipLevel);
void __fastcall Tile_DownsampleMask(void *dst, const void *src, int mipLevel);

extern void *g_tileTextures[4][8][16];
extern void *g_nsTextures[4][64];
extern void *g_tileMasks[4][64];

extern char retail_source_path_001c9b70[];
extern char tile_text_001c9b94[];
extern char retail_source_path_001c9ba4[];
extern char tile_text_001c9bc8[];
extern char retail_source_path_001c9bd8[];
extern char tile_text_001c9bfc[];
}

static inline void setErrorLocation(const char *file, int line) {
    g_errorFile = file;
    g_errorLine = line;
}

extern "C" void __fastcall Tile_BuildMipLevels() {
    int mip;
    int col;
    int row;
    int group;
    int slot;

    for (mip = 1; mip < 4; ++mip) {
        int dim = 24 >> mip;
        int pixelCount = dim * dim;

        for (col = 0; col < 16; ++col) {
            for (row = 0; row < 8; ++row) {
                g_tileTextures[mip][row][col] = Game_Allocate(pixelCount);
                if (!g_tileTextures[mip][row][col]) {
                    setErrorLocation(
                        DR_STR(retail_source_path_001c9b70, "D:\\Dev\\Projects\\DarkReign\\Tile.c"),
                        285);
                    Game_Error(3, DR_STR(tile_text_001c9b94, "tile texture"));
                }
                Tile_DownsampleTexture(
                    g_tileTextures[mip][row][col],
                    g_tileTextures[0][row][col],
                    mip);
            }
        }

        for (group = 0; group < 4; ++group) {
            for (slot = 0; slot < 16; ++slot) {
                g_nsTextures[mip][group * 16 + slot] = Game_Allocate(pixelCount);
                if (!g_nsTextures[mip][group * 16 + slot]) {
                    setErrorLocation(
                        DR_STR(retail_source_path_001c9ba4, "D:\\Dev\\Projects\\DarkReign\\Tile.c"),
                        297);
                    Game_Error(3, DR_STR(tile_text_001c9bc8, "tile nstexture"));
                }
                Tile_DownsampleTexture(
                    g_nsTextures[mip][group * 16 + slot],
                    g_nsTextures[0][group * 16 + slot],
                    mip);
            }
        }

        for (group = 0; group < 4; ++group) {
            for (slot = 0; slot < 16; ++slot) {
                g_tileMasks[mip][group * 16 + slot] = Game_Allocate(pixelCount * 4);
                if (!g_tileMasks[mip][group * 16 + slot]) {
                    setErrorLocation(
                        DR_STR(retail_source_path_001c9bd8, "D:\\Dev\\Projects\\DarkReign\\Tile.c"),
                        309);
                    Game_Error(3, DR_STR(tile_text_001c9bfc, "tile mask"));
                }
                Tile_DownsampleMask(
                    g_tileMasks[mip][group * 16 + slot],
                    g_tileMasks[0][group * 16 + slot],
                    mip);
            }
        }
    }
}
