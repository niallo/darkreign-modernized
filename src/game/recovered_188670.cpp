// GOG 2.1.0.46 DKREIGN.EXE, RVA 0x188670. All names provisional.
// ECX is optional packed RGB input; EDX is a palette index, not a receiver.
extern "C" {
extern unsigned char g_redwinPalette[1024];
extern int g_redwinPaletteScale;
void __fastcall provisional_apply_14b20(unsigned char *, int, int);
}
extern "C" void __fastcall provisional_sub_188670(unsigned char *rgb, int start, int count)
{
    unsigned char scaled[1024];
    if (rgb) {
        int end = start + count;
        for (int i = start; i < end; ++i) {
            g_redwinPalette[i*4] = *rgb++;
            g_redwinPalette[i*4+1] = *rgb++;
            g_redwinPalette[i*4+2] = *rgb++;
            g_redwinPalette[i*4+3] = 0;
        }
    }
    if (g_redwinPaletteScale < 0)
        g_redwinPaletteScale = 0;
    else if (g_redwinPaletteScale > 256)
        g_redwinPaletteScale = 256;
    for (int j = 0; j < 256; ++j) {
        scaled[j*4] = (g_redwinPalette[j*4] * g_redwinPaletteScale) >> 8;
        scaled[j*4+1] = (g_redwinPalette[j*4+1] * g_redwinPaletteScale) >> 8;
        scaled[j*4+2] = (g_redwinPalette[j*4+2] * g_redwinPaletteScale) >> 8;
        scaled[j*4+3] = 0;
    }
    provisional_apply_14b20(scaled, 0, 256);
}
