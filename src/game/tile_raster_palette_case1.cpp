#include <stdint.h>
extern "C" {
extern unsigned char g_paletteRgb555[0x8000];
extern unsigned char g_paletteBlend0[0x10000];

void __cdecl Tile_RasterPaletteCase1(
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

    for (i = 0; i < 0x90; ++i) {
        uint32_t idx0 = ((uint32_t)weights[i] << 8) | src0[i];
        uint32_t idx1 = ((uint32_t)weights[i + 0x90] << 8) | src1[i];
        uint32_t idx2 = ((uint32_t)weights[i + 0x120] << 8) | src2[i];
        uint32_t idx3 = ((uint32_t)weights[i + 0x1b0] << 8) | src3[i];
        uint32_t sum = blend[idx0] + blend[idx1] + blend[idx2] + blend[idx3];
        uint32_t rgb555 = ((sum >> 5) & 0x7c1fUL) | ((sum & 0xf8000000UL) >> 22);
        dst[i] = g_paletteRgb555[rgb555];
    }

    in = dst + 0x8f;
    out = dst + 0x23f;
    for (row = 0; row < 12; ++row) {
        for (col = 0; col < 12; ++col) {
            unsigned char pixel = *in--;
            out[0] = pixel;
            out[-1] = pixel;
            out[-24] = pixel;
            out[-25] = pixel;
            out -= 2;
        }
        out -= 24;
    }
}
}
