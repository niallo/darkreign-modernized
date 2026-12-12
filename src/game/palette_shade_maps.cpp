#include <string.h>

extern "C" {
extern unsigned char g_paletteShadeRow0[256];
extern unsigned char g_paletteShadeRow1[264];
extern unsigned char g_paletteRemaps[25 * 256];
extern unsigned char g_paletteBaseRgb0[256];
extern unsigned char g_paletteBaseRgb1[256];
extern unsigned char g_paletteBaseRgb2[256];
extern unsigned char g_paletteRgb555[0x8000];
}

extern "C" void __fastcall Palette_BuildShadeMaps() {
    memset(g_paletteShadeRow0, 0x11, sizeof(g_paletteShadeRow0));
    memset(g_paletteShadeRow1, 0x13, sizeof(g_paletteShadeRow1));

    int i;
    for (i = 0; i < 8; ++i)
        g_paletteShadeRow1[i] = static_cast<unsigned char>(0x11 + i);
    g_paletteShadeRow1[i] = 0x15;
    g_paletteShadeRow1[i + 1] = 0x13;

    for (i = 0; i < 256; ++i)
        g_paletteRemaps[17 * 256 + i] = static_cast<unsigned char>(i);

    for (i = 0; i < 256; ++i) {
        int lum = ((g_paletteBaseRgb1[i] + g_paletteBaseRgb0[i]) * 2 + g_paletteBaseRgb2[i]) * 2 / 10;
        lum = (lum > 0) ? lum : 0;
        lum = (lum < 31) ? lum : 31;

        int delta = 31 - lum;
        int acc = delta;
        unsigned char *dst = &g_paletteRemaps[18 * 256 + i];
        int count = 7;
        do {
            int c = acc / 7 + lum;
            acc += delta;
            *dst = g_paletteRgb555[(c << 10) + (c << 5) + c];
            dst += 256;
        } while (--count);
    }
}
