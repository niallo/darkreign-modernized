#include <string.h>

#include "../include/graph.h"
#include "../include/retail_strings.h"
#include "../include/tile_raster.h"

#define TILEXSIZE 24
#define TILEYSIZE 24

extern "C" {

void __fastcall Game_Assert(int line, const char *file, const char *condition);

void __cdecl Raster_BlendPaletteSpan(
    unsigned char *dst,
    const unsigned char *weights,
    const unsigned char *src0,
    const unsigned char *src1,
    const unsigned char *src2,
    const unsigned char *src3);

extern const char retail_source_path_001c9de8[];
extern const char retail_source_path_001c9e28[];
extern const char g_tileAssertBitmapXSize[];
extern const char g_tileAssertBitmapYSize[];

extern unsigned char *g_tileTextures[4][8][16];
extern unsigned char *g_extraTextures[8][8];
extern unsigned char *g_nsTextures[4][4][16];
extern unsigned char *g_tileMasks[4][4][16];

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x19070 (650 B, [0x19070, 0x192fa))
// Original source: D:\Dev\Projects\DarkReign\Tile.c (lines 513-514)
int __fastcall Tile_RenderTileBitmap(
    GraphBitmap *bitmap,
    unsigned int mipLevel,
    unsigned int tileCode)
{
    if (bitmap->width != TILEXSIZE) {
        DR_ASSERT_AT(513, retail_source_path_001c9de8, g_tileAssertBitmapXSize, "bitmap->x_size == TILEXSIZE");
    }
    if (bitmap->height != TILEYSIZE) {
        DR_ASSERT_AT(514, retail_source_path_001c9e28, g_tileAssertBitmapYSize, "bitmap->y_size == TILEYSIZE");
    }

    unsigned int maskVariant = (tileCode & 0x30000) >> 16;
    unsigned int tileSet = (tileCode & 0x1c0000) >> 18;
    unsigned int corner0 = tileCode & 0xf;
    unsigned int corner1 = (tileCode & 0xf0) >> 4;
    unsigned int corner2 = (tileCode & 0xf00) >> 8;
    unsigned int corner3 = (tileCode & 0xf000) >> 12;

    unsigned char *tex0 = g_tileTextures[mipLevel][tileSet][corner0];
    unsigned char *tex1 = g_tileTextures[mipLevel][tileSet][corner1];
    unsigned char *tex2 = g_tileTextures[mipLevel][tileSet][corner2];
    unsigned char *tex3 = g_tileTextures[mipLevel][tileSet][corner3];

    unsigned int maskBits = 0;
    if (corner0 == 0) {
        maskBits += 1;
    }
    if (corner1 == 0) {
        maskBits += 2;
    }
    if (corner2 == 0) {
        maskBits += 4;
    }
    if (corner3 == 0) {
        maskBits += 8;
    }

    if (corner0 == corner1 && corner0 == corner2 && corner0 == corner3) {
        mipLevel = 4;
        unsigned char *src;
        if (corner0 == 0) {
            src = g_extraTextures[tileSet][(tileCode & 0xe00000) >> 21];
        } else {
            src = g_tileTextures[0][tileSet][corner0];
        }
        memmove(bitmap->pixels, src, TILEXSIZE * TILEYSIZE);
        return mipLevel;
    }

    if (maskBits != 0 && maskBits != 15) {
        unsigned char *nsTex = g_nsTextures[mipLevel][tileSet & 3][maskBits];
        if (maskBits & 1) {
            tex0 = nsTex;
        }
        if (maskBits & 2) {
            tex1 = nsTex;
        }
        if (maskBits & 4) {
            tex2 = nsTex;
        }
        if (maskBits & 8) {
            tex3 = nsTex;
        }
    }

    switch (mipLevel) {
    case 0:
        Tile_RasterPaletteCase0(bitmap->pixels, g_tileMasks[mipLevel][maskVariant][maskBits], tex0, tex1, tex2, tex3);
        break;
    case 1:
        Tile_RasterPaletteCase1(bitmap->pixels, g_tileMasks[mipLevel][maskVariant][maskBits], tex0, tex1, tex2, tex3);
        break;
    case 2:
        Tile_RasterPaletteCase2(bitmap->pixels, g_tileMasks[mipLevel][maskVariant][maskBits], tex0, tex1, tex2, tex3);
        break;
    case 3:
        Raster_BlendPaletteSpan(bitmap->pixels, g_tileMasks[mipLevel][maskVariant][maskBits], tex0, tex1, tex2, tex3);
        break;
    }

    return mipLevel;
}

}
