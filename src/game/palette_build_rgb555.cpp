// Reconstructed Tile.c routine for GOG 2.1.0.46 DKREIGN.EXE RVA [0x18480, 0x18574).
// Queue/provisional binding name: @provisional_sub_18480@12.
// Downsamples a 24x24 8-bit tile texture by 2^mipLevel (box-averaging RGB555
// components from g_paletteBaseRgb0/1/2 and mapping back via g_paletteRgb555).
// Called from Tile_BuildMipLevels (src/tile_build_mip_levels.cpp, RVA 0x189c0).

extern "C" {
extern unsigned char g_paletteBaseRgb0[256];
extern unsigned char g_paletteBaseRgb1[256];
extern unsigned char g_paletteBaseRgb2[256];
extern unsigned char g_paletteRgb555[0x8000];
}

extern "C" void __fastcall Tile_DownsampleTexture(
    unsigned char *dst,
    const unsigned char *src,
    int mipLevel) {
    int y;
    int x;
    int step;
    int area;
    int dy;
    int dx;
    int sum0;
    int sum1;
    int sum2;
    const unsigned char *row;

    y = 0;
    step = 1 << mipLevel;
    area = step * step;

    for (; y < 24; y += step, src += step * 24) {
        for (x = 0; x < 24; x += step) {
            row = src + x;
            sum0 = 0;
            sum1 = 0;
            sum2 = 0;
            for (dy = 0; dy < step; ++dy) {
                for (dx = 0; dx < step; ++dx) {
                    unsigned char pixel = row[dx];
                    sum0 += g_paletteBaseRgb0[pixel];
                    sum1 += g_paletteBaseRgb1[pixel];
                    sum2 += g_paletteBaseRgb2[pixel];
                }
                row += 24;
            }
            sum0 /= area;
            sum1 /= area;
            sum2 /= area;
            *dst++ = g_paletteRgb555[(((sum0 << 5) + sum1) << 5) + sum2];
        }
    }
}
