// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x188960, 0x18898b) (43 bytes).
// Queue symbol: provisional_sub_188960 (RedWin palette module).
// Resets the RedWin palette scale to full brightness (256) and fade step to 16,
// then re-applies the stored current RGB palette (if set) via Video_PresentScreenFrame.

extern "C" {
void __fastcall Video_PresentScreenFrame(unsigned char *rgb, int start, int count); // RVA 0x188830 (@Video_PresentScreenFrame@12)

extern unsigned char *g_redwinCurrentPalette; // RVA 0x20f078 (unbound; proposed binding)
extern int g_redwinPaletteScale;              // RVA 0x20f07c (_g_redwinPaletteScale)
extern int g_redwinPaletteFadeStep;           // RVA 0x20f080 (_g_redwinPaletteFadeStep)

void __fastcall Redwin_RestorePalette(void) {
    g_redwinPaletteScale = 256;
    g_redwinPaletteFadeStep = 16;
    if (g_redwinCurrentPalette) {
        Video_PresentScreenFrame(g_redwinCurrentPalette, 0, 256);
    }
}
}
