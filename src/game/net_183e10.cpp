// GOG 2.1.0.46 DKREIGN.EXE RVA [0x183e10, 0x184119) (777 bytes).
// Queue symbol: sub_183e10.
// Proposed semantic name: Shell_DrawCredits (@Shell_DrawCredits@8).
// Renders the shell credits text (either single-column alternate credits when
// g_shellCreditsAlternateMode is set, or two-column secondary/expansion credits
// followed by centered primary credits) into the given clip rectangle starting
// at startY, returning the total vertical height rendered (or -1 if primary
// credits are absent in normal mode).

#include "graph_draw.h"

// Provisional local view matching src/redwin_text.cpp (1036 bytes; height at +0x0a).
struct RedwinFont {
    int loaded;
    unsigned char *pixels;
    unsigned short width;
    unsigned short height;
    unsigned short glyphWidths[256];
    unsigned short glyphOffsets[256];
};

extern "C" {
int __fastcall Font_GetHeight(int fontIndex); // RVA 0x5abf0
void __fastcall sub_188bb0(int font, int x, int y, const unsigned char *text,
                           const GraphClipRect *clip); // RVA 0x188bb0
int __fastcall Shell_ReadCreditsLine(const char **cursor, char *line,
                                               int *lineWidth, RedwinFont **fontRecord,
                                               int *fontIndex); // RVA 0x183b70
int __fastcall Shell_ReadCreditsLine_183cf0(const char **cursor, char *line,
                                              int *lineWidth, int *fontIndex); // RVA 0x183cf0

extern int g_singleByteText;              // RVA 0x32bfe0
extern RedwinFont g_redwinFonts[];        // RVA 0x362810
extern int g_shellCreditsAlternateMode;   // RVA 0x20bfd0
extern int g_creditsTitleFont;            // RVA 0x20bfe0
extern int g_shellCreditsExpansionColumnX;// RVA 0x20c164
extern int g_shellCreditsSecondaryColumnX;// RVA 0x20c168
extern const char *g_shellCreditsPrimary;   // RVA 0x20c778
extern const char *g_shellCreditsSecondary; // RVA 0x20c77c
extern const char *g_shellCreditsExpansion; // RVA 0x20c780
extern const char *g_shellCreditsAlternate; // RVA 0x20c784
}

extern "C" int __fastcall Shell_DrawCredits(const GraphClipRect *clip, int startY) {
    char line[256];
    const char *expansionCursor;
    int secondaryMore;
    int expansionMore;
    RedwinFont *fontRecord;
    const char *cursor;
    int lineWidth;
    int fontIndex;

    if (g_singleByteText) {
        fontRecord = &g_redwinFonts[g_creditsTitleFont];
        fontIndex = g_creditsTitleFont;
    }

    int y = startY;
    int expansionY = y;

    if (g_shellCreditsAlternateMode) {
        cursor = g_shellCreditsAlternate;
        if (cursor) {
            int more;
            do {
                if (g_singleByteText) {
                    more = Shell_ReadCreditsLine(&cursor, line, &lineWidth, &fontRecord, &fontIndex);
                } else {
                    more = Shell_ReadCreditsLine_183cf0(&cursor, line, &lineWidth, &fontIndex);
                }
                sub_188bb0(fontIndex, (clip->width / 2 - lineWidth / 2) + clip->x, y,
                           reinterpret_cast<const unsigned char *>(line), clip);
                if (g_singleByteText) {
                    y += fontRecord->height;
                } else {
                    y += Font_GetHeight(fontIndex);
                }
            } while (more);
        }
        return y - startY;
    }

    if (!g_shellCreditsPrimary) {
        return -1;
    }

    cursor = g_shellCreditsSecondary;
    expansionCursor = g_shellCreditsExpansion;
    expansionMore = 1;
    secondaryMore = 1;
    do {
        if (cursor && secondaryMore) {
            if (g_singleByteText) {
                secondaryMore = Shell_ReadCreditsLine(&cursor, line, &lineWidth, &fontRecord, &fontIndex);
            } else {
                secondaryMore = Shell_ReadCreditsLine_183cf0(&cursor, line, &lineWidth, &fontIndex);
            }
            sub_188bb0(fontIndex, g_shellCreditsSecondaryColumnX - lineWidth / 2, y,
                       reinterpret_cast<const unsigned char *>(line), clip);
            if (g_singleByteText) {
                y += fontRecord->height;
            } else {
                y += Font_GetHeight(fontIndex);
            }
        }
        if (expansionCursor && expansionMore) {
            if (g_singleByteText) {
                expansionMore = Shell_ReadCreditsLine(&expansionCursor, line, &lineWidth, &fontRecord, &fontIndex);
            } else {
                expansionMore = Shell_ReadCreditsLine_183cf0(&expansionCursor, line, &lineWidth, &fontIndex);
            }
            sub_188bb0(fontIndex, g_shellCreditsExpansionColumnX - lineWidth / 2, expansionY,
                       reinterpret_cast<const unsigned char *>(line), clip);
            expansionY += g_singleByteText ? fontRecord->height : Font_GetHeight(fontIndex);
        }
    } while (secondaryMore || expansionMore);

    if (expansionY > y) {
        y = expansionY;
    }

    cursor = g_shellCreditsPrimary;
    if (cursor) {
        int more;
        do {
            if (g_singleByteText) {
                more = Shell_ReadCreditsLine(&cursor, line, &lineWidth, &fontRecord, &fontIndex);
            } else {
                more = Shell_ReadCreditsLine_183cf0(&cursor, line, &lineWidth, &fontIndex);
            }
            sub_188bb0(fontIndex, (clip->width / 2 - lineWidth / 2) + clip->x, y,
                       reinterpret_cast<const unsigned char *>(line), clip);
            if (g_singleByteText) {
                y += fontRecord->height;
            } else {
                y += Font_GetHeight(fontIndex);
            }
        } while (more);
    }

    return y - startY;
}
