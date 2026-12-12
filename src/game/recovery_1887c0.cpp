// GOG 2.1.0.46 DKREIGN.EXE (decoded sha256
// c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA 0x1887c0 (VA 0x5887c0), 112 bytes, profile vc42-squad.
// Semantic symbol: Redwin_PresentAndStepPaletteFade (@Redwin_PresentAndStepPaletteFade@0).
//
// Calls BackBuffer_Present (RVA 0x9cd80) and then executes the same palette fade
// step as Redwin_StepPaletteFade (RVA 0x188750).

extern "C" {

extern int g_redwinPaletteScale;    // RVA 0x20f07c
extern int g_redwinPaletteFadeStep; // RVA 0x20f080

void __fastcall BackBuffer_Present(void);                                        // RVA 0x9cd80
void __fastcall provisional_sub_188670(int startIndex, int count, int flags); // RVA 0x188670
void __fastcall Graph_ClearScreens(void);                                        // RVA 0xa0cd0

void __fastcall Redwin_PresentAndStepPaletteFade(void) {
    BackBuffer_Present();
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
