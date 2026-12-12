// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA [0x54d0, 0x551f) (79 bytes).
// Queue symbol: @meterrain_helper_07@0 (legacy alias: @provisional_sub_54d0@0).
// Interleaves the three 256-entry RGB channel arrays (g_paletteEffectRgb0/1/2)
// into a 768-byte stack palette buffer and applies it via Graph_SetPalette.

extern "C" {
extern unsigned char g_paletteEffectRgb0[256]; // 0x3a8440
extern unsigned char g_paletteEffectRgb1[256]; // 0x3a8544
extern unsigned char g_paletteEffectRgb2[256]; // 0x3a8668

void __fastcall Graph_SetPalette(const void *palette, int startIndex, int count); // 0x9ceb0

void __fastcall Palette_ApplyEffectPalette(void) {
    unsigned char palette[768];
    int i;
    unsigned char *dst = palette;
    for (i = 0; i < 256; ++i) {
        *dst++ = g_paletteEffectRgb0[i];
        *dst++ = g_paletteEffectRgb1[i];
        *dst++ = g_paletteEffectRgb2[i];
    }
    Graph_SetPalette(palette, 0, 256);
}
}
