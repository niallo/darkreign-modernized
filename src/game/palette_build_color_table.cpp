// Reconstructed Tile.c routine for GOG 2.1.0.46 DKREIGN.EXE RVA [0x18580, 0x189bf).
// Queue/provisional binding name: @provisional_sub_18580@12.
// Downsamples a 4-plane 24x24 8-bit tile blend mask by 2^mipLevel, normalizing
// the 4 channel weights per output pixel so they sum to 63 (0x3f).
// Called from Tile_BuildMipLevels (src/tile_build_mip_levels.cpp, RVA 0x189c0).

#include <math.h>

extern "C" {
// .rdata float/double constants in GOG 2.1.0.46 DKREIGN.EXE:
//   0x1b2118 -> 31.0f (max per-pixel weight scale for area normalization)
//   0x1b211c -> 1.0f  (reciprocal numerator for weight normalization)
//   0x1b2120 -> 63.0f (quantization scale to [0, 63])
//   0x1b2128 -> 0.5   (double rounding bias before floor)
extern const float g_tileMaskMaxWeight;
extern const float g_tileMaskUnitScale;
extern const float g_tileMaskQuantizeScale;
extern const double g_tileMaskRoundBias;
}

#define TILE_CLAMP_MAX(a, b) ((a) > (b) ? (b) : (a))
#define TILE_CLAMP_MIN(a, b) ((a) < (b) ? (b) : (a))
#define TILE_CLAMP_MASK(val) TILE_CLAMP_MIN(TILE_CLAMP_MAX((val), 63), 0)

extern "C" void __fastcall Tile_DownsampleMask(
    unsigned char *dst,
    const unsigned char *src,
    int mipLevel) {
    int y;
    int x;
    int step;
    int dim;
    int planeSize;
    int area;
    float maxSum;
    int dy;
    int dx;
    int sum0;
    int sum1;
    int sum2;
    int sum3;
    float w[4];
    unsigned char out[4];
    const unsigned char *row;

    step = 1 << mipLevel;
    dim = 24 >> mipLevel;
    planeSize = dim * dim;
    area = step * step;
    maxSum = (float)area * g_tileMaskMaxWeight;

    for (y = 0; y < 24; y += step, src += step * 24) {
        for (x = 0; x < 24; x += step) {
            float invTotal;

            row = src + x;
            sum0 = 0;
            sum1 = 0;
            sum2 = 0;
            sum3 = 0;
            for (dy = 0; dy < step; ++dy) {
                for (dx = 0; dx < step; ++dx) {
                    sum0 += row[dx];
                    sum1 += row[dx + 24 * 24];
                    sum2 += row[dx + 24 * 24 * 2];
                    sum3 += row[dx + 24 * 24 * 3];
                }
                row += 24;
            }

            w[0] = (float)sum0 / maxSum;
            w[1] = (float)sum1 / maxSum;
            w[2] = (float)sum2 / maxSum;
            w[3] = (float)sum3 / maxSum;

            invTotal = g_tileMaskUnitScale / (w[0] + w[1] + w[2] + w[3]);
            w[0] *= invTotal;
            w[1] *= invTotal;
            w[2] *= invTotal;
            w[3] *= invTotal;

            out[0] = (unsigned char)TILE_CLAMP_MASK((int)floor(w[0] * g_tileMaskQuantizeScale + g_tileMaskRoundBias));
            out[1] = (unsigned char)TILE_CLAMP_MASK((int)floor(w[1] * g_tileMaskQuantizeScale + g_tileMaskRoundBias));
            out[2] = (unsigned char)TILE_CLAMP_MASK((int)floor(w[2] * g_tileMaskQuantizeScale + g_tileMaskRoundBias));
            out[3] = (unsigned char)TILE_CLAMP_MASK((int)floor(w[3] * g_tileMaskQuantizeScale + g_tileMaskRoundBias));

            while (out[0] + out[1] + out[2] + out[3] > 63) {
                int maxIdx = 0;
                int maxVal = out[0];
                int i;
                for (i = 1; i < 4; ++i) {
                    if (out[i] > maxVal) {
                        maxVal = out[i];
                        maxIdx = i;
                    }
                }
                out[maxIdx]--;
            }

            while (out[0] + out[1] + out[2] + out[3] < 63) {
                int minIdx = 0;
                int minVal = out[0];
                int i;
                for (i = 1; i < 4; ++i) {
                    if (out[i] < minVal) {
                        minVal = out[i];
                        minIdx = i;
                    }
                }
                out[minIdx]++;
            }

            dst[0] = out[0];
            dst[planeSize] = out[1];
            dst[planeSize * 2] = out[2];
            dst[planeSize * 3] = out[3];
            dst++;
        }
    }
}
