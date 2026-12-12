#include "dr_types.h"
// Retail routine at decoded GOG 2.1.0.46 DKREIGN.EXE RVA 0x18ad10..0x18ae6f (351 bytes).
// Provisional symbol: provisional_sub_18ad10.
// Palette callee legacy binding @provisional_sub_188670@12 is retained in
// operand-review.json as provenance; its semantic alias awaits parent adoption.
// Shuts down the RedWin windowing subsystem: fades the palette out to black,
// frees all registered RedWin control classes, frees the four scrollbar .FLT
// graphics, and frees loaded single-byte font resources.

struct RedwinFont {
    // Canonical local layout from src/redwin_text.cpp and redwin_initialize.cpp.
    // This 32-bit loaded word also holds the single-byte font allocation.
    int loaded;
    unsigned char *pixels;
    unsigned short width;
    unsigned short height;
    unsigned short glyphWidths[256];
    unsigned short glyphOffsets[256];
};

DR_I386_SIZE_CHECK(RedwinFontSizeCheck, sizeof(RedwinFont) == 0x40c);

typedef int (__fastcall *RedwinControlProc)(void *control,
    unsigned short message, unsigned long param1, unsigned long param2,
    unsigned long param3, unsigned long param4);

struct RedwinControlClass {
    RedwinControlClass *next;
    unsigned long tag;
    RedwinControlProc handler;
    unsigned int instanceSize;
};

DR_I386_SIZE_CHECK(RedwinControlClassSizeCheck, sizeof(RedwinControlClass) == 0x10);

extern "C" {
void __fastcall Game_FreeSlot(void *slot);                                       // RVA 0x262e0 (@Game_FreeSlot@4)
void __fastcall BackBuffer_Present();                                            // RVA 0x9cd80 (@BackBuffer_Present@0)
void __fastcall Graph_ClearScreens();                                            // RVA 0xa0cd0 (@Graph_ClearScreens@0)
void __fastcall provisional_sub_188670(unsigned char *rgb, int start, int count); // RVA 0x188670 (@Redwin_ApplyScaledPalette@12)

RedwinControlClass *g_redwinControlClasses = {};   // RVA 0x20f06c (_g_redwinControlClasses)
extern int g_redwinPaletteScale;                     // RVA 0x20f07c (_g_redwinPaletteScale)
extern int g_redwinPaletteFadeStep;                  // RVA 0x20f080 (_g_redwinPaletteFadeStep)
extern void *g_redwinScrollGraphic;                  // RVA 0x20f08c (_g_redwinScrollGraphic)
extern void *g_redwinScrollBarGraphic;               // RVA 0x20f090 (_g_redwinScrollBarGraphic)
extern void *g_redwinScrollBtnXGraphic;              // RVA 0x20f094 (_g_redwinScrollBtnXGraphic)
extern void *g_redwinScrollBtnSGraphic;              // RVA 0x20f098 (_g_redwinScrollBtnSGraphic)
extern int g_singleByteText;                         // RVA 0x32bfe0 (_g_singleByteText)
RedwinFont g_redwinFonts[20] = {};                 // RVA 0x362810 (_g_redwinFonts)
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

extern "C" int __fastcall Redwin_Shutdown() {
    g_redwinPaletteFadeStep = -16;
    do {
        BackBuffer_Present();
        Redwin_StepPaletteFade();
    } while (g_redwinPaletteFadeStep != 0);

    RedwinControlClass *node = g_redwinControlClasses;
    while (node != 0) {
        g_redwinControlClasses = node->next;
        Game_FreeSlot(&node);
        node = g_redwinControlClasses;
    }

    if (g_redwinScrollGraphic != 0) {
        Game_FreeSlot(&g_redwinScrollGraphic);
    }
    g_redwinScrollGraphic = 0;

    if (g_redwinScrollBarGraphic != 0) {
        Game_FreeSlot(&g_redwinScrollBarGraphic);
    }
    g_redwinScrollBarGraphic = 0;

    // Retail preserves a copy-paste bug here: after freeing the X and S
    // scrollbar button graphics, it zeroes g_redwinScrollBarGraphic instead
    // of g_redwinScrollBtnXGraphic / g_redwinScrollBtnSGraphic.
    if (g_redwinScrollBtnXGraphic != 0) {
        Game_FreeSlot(&g_redwinScrollBtnXGraphic);
    }
    g_redwinScrollBarGraphic = 0;

    if (g_redwinScrollBtnSGraphic != 0) {
        Game_FreeSlot(&g_redwinScrollBtnSGraphic);
    }
    g_redwinScrollBarGraphic = 0;

    for (int i = 0; i < 20; ++i) {
        if (g_singleByteText != 0) {
            if (g_redwinFonts[i].loaded != 0) {
                Game_FreeSlot(&g_redwinFonts[i].loaded);
                g_redwinFonts[i].loaded = 0;
            }
        }
    }

    return 0;
}
