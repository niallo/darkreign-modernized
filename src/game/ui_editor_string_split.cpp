// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a6a50, 0x1a6c15) (453 bytes body;
// 503 bytes full VC4.2 /GX COMDAT [0x1a6a50, 0x1a6c47) including 50-byte EH unwind funclets).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue provenance: provisional_sub_1a6a50.
//
// UiFont::SplitLine(EditorString &text, int maxWidth, const EditorString &delimiters)
// Splits `text` in-place to the prefix that fits within `maxWidth` pixels (preferring the
// last character present in `delimiters.text` when wrapping), and returns the remaining
// suffix as a new EditorString.

#include <string.h>
#include "editor_string.h"

extern "C" {
extern int g_singleByteText; // .data RVA 0x32bfe0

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
extern BitmapFontSlot g_bitmapFontSlots[20]; // .data RVA 0x32bff0 (+0x1c = 0x32c00c)

struct AlternateFontInfo {
    unsigned char unknown00[16];
    unsigned glyphCount;
    unsigned char *pixels;
    unsigned rowBytes;
    unsigned fullWidth;
    unsigned height;
    unsigned char xDrawStart[0x22b0];
    unsigned char xDrawSize[0x22b0];
};
extern AlternateFontInfo g_fontAlternateInfo; // .data RVA 0x327730 (+0x22d4 = 0x329a04)
}

inline EditorString::EditorString() {
    text = 0;
    length = 0;
    capacity = 0;
}

struct UiFont {
    const unsigned char *remapBase; // +0x00
    int remapOffset;                // +0x04
    int fontIndex;                  // +0x08

    inline int CharWidth(char ch) const {
        return g_singleByteText
            ? g_bitmapFontSlots[fontIndex].glyphWidths[(unsigned char)ch]
            : g_fontAlternateInfo.xDrawSize[ch];
    }

    EditorString SplitLine(EditorString &text, int maxWidth, const EditorString &delimiters);
};

EditorString UiFont::SplitLine(EditorString &text, int maxWidth, const EditorString &delimiters) {
    char lineBuffer[256];
    EditorString copy;
    copy = text;

    int width = 0;
    char *lastBreakSrc = 0;
    char *lastBreakOut;
    char *src = copy.text;
    char *dst = lineBuffer;

    int charWidth = (unsigned char)CharWidth(*src);
    while (*src != '\0' && width + charWidth <= maxWidth) {
        if (strchr(delimiters.text, *src) != 0) {
            lastBreakOut = dst;
            lastBreakSrc = src;
        }
        width += charWidth;
        *dst++ = *src;
        src++;
        charWidth = (unsigned char)CharWidth(*src);
    }

    if (lastBreakSrc != 0 && width + charWidth > maxWidth) {
        dst = lastBreakOut;
        src = lastBreakSrc + 1;
    }

    *dst = '\0';
    text = lineBuffer;
    return EditorString(src);
}
