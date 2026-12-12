// GOG 2.1.0.46 DKREIGN.EXE (decoded sha256
// c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA 0x188750 (VA 0x588750), 107 bytes, profile vc42-squad.
// Semantic symbol: Redwin_StepPaletteFade (@Redwin_StepPaletteFade@0).
//
// Steps g_redwinPaletteScale (RVA 0x20f07c) by g_redwinPaletteFadeStep (RVA 0x20f080)
// and applies the scaled palette via Redwin_ApplyScaledPalette (RVA 0x188670).
// Stops fading when scale reaches 256 (fade-in) or 0 (fade-out, also calling
// Graph_ClearScreens at RVA 0xa0cd0).

extern "C" {

extern int g_redwinPaletteScale;    // RVA 0x20f07c
extern int g_redwinPaletteFadeStep; // RVA 0x20f080

void __fastcall provisional_sub_188670(int startIndex, int count, int flags); // RVA 0x188670
void __fastcall Graph_ClearScreens(void);                                        // RVA 0xa0cd0

void __fastcall Redwin_StepPaletteFade(void) {
    if (g_redwinPaletteFadeStep > 0) {
        g_redwinPaletteScale += g_redwinPaletteFadeStep;
        provisional_sub_188670(0, 0, 0);
        if (g_redwinPaletteScale == 256) {
            g_redwinPaletteFadeStep = 0;
        }
    }
    if (g_redwinPaletteFadeStep < 0) {
        g_redwinPaletteScale += g_redwinPaletteFadeStep;
        provisional_sub_188670(0, 0, 0);
        if (g_redwinPaletteScale == 0) {
            g_redwinPaletteFadeStep = 0;
            Graph_ClearScreens();
        }
    }
}

}
