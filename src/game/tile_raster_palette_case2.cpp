#include <stdint.h>
#include "tile_raster.h"

// Recovered from GOG 2.1.0.46 DKREIGN.EXE .text RVA 0xd7f81 (227 B,
// [0xd7f81, 0xd8064)); retail body is hand-written MASM (ENTER 0,0 / LEAVE).
// Paired with Tile_RasterPaletteCase1 (src/tile_raster_palette_case1.cpp).
void __cdecl Tile_RasterPaletteCase2(
    unsigned char *dst,
    const unsigned char *weights,
    const unsigned char *src0,
    const unsigned char *src1,
    const unsigned char *src2,
    const unsigned char *src3)
{
    const uint32_t *blend = (const uint32_t *)g_paletteBlend0;
    int i;
    const unsigned char *in;
    unsigned char *out;
    int row;
    int col;

    for (i = 0; i < 0x24; ++i) {
        uint32_t idx0 = ((uint32_t)weights[i] << 8) | src0[i];
        uint32_t idx1 = ((uint32_t)weights[i + 0x24] << 8) | src1[i];
        uint32_t idx2 = ((uint32_t)weights[i + 0x48] << 8) | src2[i];
        uint32_t idx3 = ((uint32_t)weights[i + 0x6c] << 8) | src3[i];
        uint32_t sum = blend[idx0] + blend[idx1] + blend[idx2] + blend[idx3];
        uint32_t rgb555 = ((sum >> 5) & 0x7c1fUL) | ((sum & 0xf8000000UL) >> 22);
        dst[i] = g_paletteRgb555[rgb555];
    }

    in = dst + 0x23;
    out = dst + 0x23c;
    for (row = 0; row < 6; ++row) {
        for (col = 0; col < 6; ++col) {
            unsigned char pixel = *in--;
            uint32_t packed = (uint32_t)pixel * 0x01010101UL;
            *(uint32_t *)(out) = packed;
            *(uint32_t *)(out - 0x18) = packed;
            *(uint32_t *)(out - 0x30) = packed;
            *(uint32_t *)(out - 0x48) = packed;
            out -= 4;
        }
        out -= 0x48;
    }
}
