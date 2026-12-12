// Retail routine at decoded GOG 2.1.0.46 DKREIGN.EXE RVA 0x188830..0x188947 (279 bytes).
// Provisional queue symbol: provisional_sub_188830 (Video_PresentScreenFrame).
// Lives in the RedWin palette fade module immediately after Redwin_ApplyScaledPalette
// (0x188670), Redwin_StepPaletteFade (0x188750), and Redwin_PresentAndStepPaletteFade
// (0x1887c0). Applies a new RGB palette range: when currently faded out
// (g_redwinPaletteScale == 0), loads the palette directly and starts a fade-in (+32);
// otherwise compares the requested RGB range against the staged RGBX palette table
// (g_redwinPalette at 0x367900), and if any entry differs, fades out to black (-16),
// clears screens, applies the new palette, and starts a fade-in (+16).

struct RedwinPaletteEntry {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char pad;
};

typedef char RedwinPaletteEntrySizeCheck[sizeof(RedwinPaletteEntry) == 4 ? 1 : -1];

extern "C" {
void __fastcall BackBuffer_Present();                                                // RVA 0x9cd80 (@BackBuffer_Present@0)
void __fastcall Graph_ClearScreens();                                                // RVA 0xa0cd0 (@Graph_ClearScreens@0)
void __fastcall provisional_sub_188670(unsigned char *rgb, int start, int count); // RVA 0x188670 (@Redwin_ApplyScaledPalette@12)

extern int g_redwinPaletteScale;                  // RVA 0x20f07c (_g_redwinPaletteScale)
extern int g_redwinPaletteFadeStep;               // RVA 0x20f080 (_g_redwinPaletteFadeStep)
extern RedwinPaletteEntry g_redwinPalette[256];   // RVA 0x367900 (_g_redwinPalette, legacy _provisional_palette_367900)
}

static inline void Redwin_StepPaletteFade() {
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

extern "C" void __fastcall Video_PresentScreenFrame(unsigned char *rgb, int start, int count) {
    if (g_redwinPaletteScale == 0) {
        provisional_sub_188670(rgb, start, count);
        g_redwinPaletteFadeStep = 32;
        return;
    }

    // Retail indexes g_redwinPalette[start + i] while looping i from start to count
    // (initial base offset start * 8, advancing by 4 bytes per entry).
    int index;
    unsigned char *src = rgb;
    for (index = start; index < count; ++index) {
        if (g_redwinPalette[start + index].red != *src++) {
            break;
        }
        if (g_redwinPalette[start + index].green != *src++) {
            break;
        }
        if (g_redwinPalette[start + index].blue != *src++) {
            break;
        }
    }

    if (index == count) {
        return;
    }

    g_redwinPaletteFadeStep = -16;
    do {
        BackBuffer_Present();
        Redwin_StepPaletteFade();
    } while (g_redwinPaletteFadeStep != 0);

    provisional_sub_188670(rgb, start, count);
    g_redwinPaletteFadeStep = 16;
}
