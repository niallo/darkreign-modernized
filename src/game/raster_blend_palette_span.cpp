#include <stdint.h>
#include "tile_raster.h"

// Recovered from GOG 2.1.0.46 DKREIGN.EXE .text RVA 0xd8064 (278 B,
// [0xd8064, 0xd817a), queue symbol provisional_sub_d8064).
// Retail body is hand-written MASM (ENTER 0,0 / LEAVE), paired with
// Tile_RasterPaletteCase1 (12x12 -> 2x2 upscale) and
// Tile_RasterPaletteCase2 (6x6 -> 4x4 upscale): blends a 3x3 palette grid
// from 4 weighted source layers and upscales each pixel 8x8 into a 24x24
// (0x240-byte) destination tile.
extern "C" void __cdecl Raster_BlendPaletteSpan(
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

    for (i = 0; i < 0x9; ++i) {
        uint32_t idx0 = ((uint32_t)weights[i] << 8) | src0[i];
        uint32_t idx1 = ((uint32_t)weights[i + 0x9] << 8) | src1[i];
        uint32_t idx2 = ((uint32_t)weights[i + 0x12] << 8) | src2[i];
        uint32_t idx3 = ((uint32_t)weights[i + 0x1b] << 8) | src3[i];
        uint32_t sum = blend[idx0] + blend[idx1] + blend[idx2] + blend[idx3];
        uint32_t rgb555 = ((sum >> 5) & 0x7c1fUL) | ((sum & 0xf8000000UL) >> 22);
        dst[i] = g_paletteRgb555[rgb555];
    }

    in = dst + 0x8;
    out = dst + 0x238;
    for (row = 0; row < 3; ++row) {
        for (col = 0; col < 3; ++col) {
            unsigned char pixel = *in--;
            uint32_t packed = (uint32_t)pixel * 0x01010101UL;
            *(uint32_t *)(out) = packed;
            *(uint32_t *)(out + 0x4) = packed;
            *(uint32_t *)(out - 0x18) = packed;
            *(uint32_t *)(out - 0x14) = packed;
            *(uint32_t *)(out - 0x30) = packed;
            *(uint32_t *)(out - 0x2c) = packed;
            *(uint32_t *)(out - 0x48) = packed;
            *(uint32_t *)(out - 0x44) = packed;
            *(uint32_t *)(out - 0x60) = packed;
            *(uint32_t *)(out - 0x5c) = packed;
            *(uint32_t *)(out - 0x78) = packed;
            *(uint32_t *)(out - 0x74) = packed;
            *(uint32_t *)(out - 0x90) = packed;
            *(uint32_t *)(out - 0x8c) = packed;
            *(uint32_t *)(out - 0xa8) = packed;
            *(uint32_t *)(out - 0xa4) = packed;
            out -= 8;
        }
        out -= 0xa8;
    }
}
