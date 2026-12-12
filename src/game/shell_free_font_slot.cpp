#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x188990, 0x1889c5) (53 bytes).
// Reconstructed RedWin font-slot release helper (@Shell_FreeFontSlot@4).
// Frees a loaded single-byte font allocation in g_redwinFonts[fontIndex]
// when single-byte text mode is active.

struct RedwinFont {
    int loaded;
    unsigned char *pixels;
    unsigned short width;
    unsigned short height;
    unsigned short glyphWidths[256];
    unsigned short glyphOffsets[256];
};

DR_I386_SIZE_CHECK(RedwinFontSizeCheck, sizeof(RedwinFont) == 0x40c);

extern "C" {
void __fastcall Game_FreeSlot(void *slot); // RVA 0x262e0 (@Game_FreeSlot@4)
extern int g_singleByteText;               // RVA 0x32bfe0 (_g_singleByteText)
extern RedwinFont g_redwinFonts[20];       // RVA 0x362810 (_g_redwinFonts)

void __fastcall Shell_FreeFontSlot(int fontIndex) {
    if (g_singleByteText != 0) {
        if (g_redwinFonts[fontIndex].loaded != 0) {
            Game_FreeSlot(&g_redwinFonts[fontIndex].loaded);
            g_redwinFonts[fontIndex].loaded = 0;
        }
    }
}
}
