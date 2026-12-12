#include <stdint.h>
#include "tile_raster.h"

// Recovered from GOG 2.1.0.46 DKREIGN.EXE .text RVA 0xd7de4 (180 B,
// [0xd7de4, 0xd7e98)); retail body is hand-written MASM (ENTER 0,0 / LEAVE).
// Paired with Tile_RasterPaletteCase1 (src/tile_raster_palette_case1.cpp) and
// Tile_RasterPaletteCase2 (src/tile_raster_palette_case2.cpp).
void __cdecl Tile_RasterPaletteCase0(
    unsigned char *dst,
    const unsigned char *weights,
    const unsigned char *src0,
    const unsigned char *src1,
    const unsigned char *src2,
    const unsigned char *src3)
{
    const uint32_t *blend = (const uint32_t *)g_paletteBlend0;
    int i;

    for (i = 0; i < 0x240; ++i) {
        uint32_t idx0 = ((uint32_t)weights[i] << 8) | src0[i];
        uint32_t idx1 = ((uint32_t)weights[i + 0x240] << 8) | src1[i];
        uint32_t idx2 = ((uint32_t)weights[i + 0x480] << 8) | src2[i];
        uint32_t idx3 = ((uint32_t)weights[i + 0x6c0] << 8) | src3[i];
        uint32_t sum = blend[idx0] + blend[idx1] + blend[idx2] + blend[idx3];
        uint32_t rgb555 = ((sum >> 5) & 0x7c1fUL) | ((sum & 0xf8000000UL) >> 22);
        dst[i] = g_paletteRgb555[rgb555];
    }
}
