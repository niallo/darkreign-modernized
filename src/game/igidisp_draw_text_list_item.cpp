#include "igi_list_draw.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x2a3c0, 0x2a4de) (286 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Symbol: @Igidisp_DrawTextListItem@32 (config/bindings.json).
//
// Draws a single tab-delimited text list item by duplicating the string,
// splitting on '\t' into segments, drawing each segment with Font_DrawText,
// and advancing x to 8-character tab stops measured by the width of 'W'.

#include "retail_strings.h"

extern "C" {

struct BitmapFontSlot {
    unsigned char unknown00[16];
    unsigned char *pixels;
    int width;
    int height;
    unsigned char glyphWidths[256];
    unsigned short glyphOffsets[256];
    unsigned char alternateColor;
    unsigned char unknown31d[3];
};

extern int g_singleByteText;                         // .data RVA 0x32bfe0 (_g_singleByteText)
extern BitmapFontSlot g_bitmapFontSlots[20];         // .data RVA 0x32bff0 (_g_bitmapFontSlots)
extern unsigned char g_paletteRemaps[][256];         // SLIB_DAT RVA 0x36a000 (_g_paletteRemaps)

extern char g_igidispTabWidthSampleW[];              // .data RVA 0x1d0be4 ("W")

char *__fastcall Game_DuplicateString(const char *text); // RVA 0x262a0 (@Game_DuplicateString@4)
void __fastcall Game_FreeSlot(void *slot);               // RVA 0x262e0 (@Game_FreeSlot@4)
int __fastcall Font_MeasureText(const char *text, int fontIndex); // RVA 0x5a6b0 (@Font_MeasureText@8)
void __fastcall provisional_sub_5a900(
    int x,
    int y,
    const char *text,
    int maxWidth,
    int fontIndex,
    const unsigned char *paletteRemap,
    const void *clip,
    void *dest); // RVA 0x5a900 (@Font_DrawText@32)

void __fastcall Igidisp_DrawTextListItem(
    int unusedIndex,
    int x,
    int y,
    char *text,
    void *unusedArg5,
    int unusedArg6,
    int isSelected,
    const GraphClipRect *clip)
{
    int baseX;
    int charWidth;
    int tabCount;
    char *copy;
    char *cursor;
    char *segment;

    (void)unusedIndex;
    (void)unusedArg5;
    (void)unusedArg6;

    if (!text || !*text) {
        return;
    }

    if (!Font_MeasureText(text, !g_singleByteText)) {
        return;
    }

    baseX = x;
    tabCount = 0;
    if (g_singleByteText != 0) {
        charWidth = g_bitmapFontSlots[1].glyphWidths['W'];
    } else {
        charWidth = Font_MeasureText(DR_STR(g_igidispTabWidthSampleW, "W"), 1);
    }

    copy = Game_DuplicateString(text);
    cursor = copy;
    segment = copy;

    while (*cursor != '\0') {
        while (*cursor != '\0') {
            if (*cursor == '\t') {
                tabCount++;
                break;
            }
            cursor++;
        }

        if (*cursor != '\0') {
            *cursor++ = '\0';
        }

        provisional_sub_5a900(
            x,
            y,
            segment,
            700,
            !g_singleByteText,
            g_paletteRemaps[(!g_singleByteText && isSelected) ? 3 : 0],
            clip,
            0);

        if (*cursor != '\0') {
            int col = (cursor - tabCount) - segment;
            if (col == 0 || (col & 7) != 0) {
                col = (col & ~7) + 8;
            }
            segment = cursor;
            x = baseX + charWidth * col;
        }
    }

    Game_FreeSlot(&copy);
}

} // extern "C"
