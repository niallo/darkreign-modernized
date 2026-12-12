#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x188b00, 0x188ba1) (161 bytes).
// Measures the pixel width and height of a NUL-terminated string using the
// specified RedWin font slot (or delegates to Font_GetHeight / Font_MeasureText
// when multi-byte text mode is active).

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
extern int g_singleByteText;        // RVA 0x32bfe0 (_g_singleByteText)
extern RedwinFont g_redwinFonts[];  // RVA 0x362810 (_g_redwinFonts)

int __fastcall Font_MeasureText(const unsigned char *text, int fontIndex); // RVA 0x5a6b0 (@Font_MeasureText@8)
int __fastcall Font_GetHeight(int fontIndex);                              // RVA 0x5abf0 (@Font_GetHeight@4)

void __fastcall Redwin_MeasureText(int fontIndex, const unsigned char *text,
                                   int *outWidth, int *outHeight) {
    RedwinFont *slot = &g_redwinFonts[fontIndex];
    int height = 0;
    int width = 0;

    if (g_singleByteText) {
        if (text && slot->loaded) {
            height = slot->height;
            unsigned char code;
            while ((code = *text++) != 0) {
                width += slot->glyphWidths[code];
            }
        }
        if (outWidth) {
            *outWidth = width;
        }
        if (outHeight) {
            *outHeight = height;
        }
    } else {
        if (outHeight) {
            *outHeight = Font_GetHeight(fontIndex);
        }
        width = Font_MeasureText(text, fontIndex);
        if (outWidth) {
            *outWidth = width;
        }
    }
}
}
