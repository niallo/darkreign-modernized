#include "font_draw.h"
#include "graph.h"
#include "game_error.h"

#include <limits.h>
#include "win32_shims/windows.h"

struct FontBytePair {
    unsigned char first;
    unsigned char second;
};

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

extern "C" {
const unsigned char *__fastcall Text_LookUp(const char *key, int reportMissing, const char *fallback);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);
GraphBitmap g_fontDigitBitmap;
int g_singleByteText;
unsigned g_fontWorkCapacity;
unsigned char *g_fontWorkBuffer;
BitmapFontSlot g_bitmapFontSlots[20];
FontBytePair g_fontLineBreakLists[2][200];

extern const char g_fontImeLibrary[] = "winnls32.dll";
extern const char g_fontImeProc[] = "WINNLSEnableIME";
extern const char g_fontEmptyLineBreakList[] = "";

extern const char g_fontColorIndexLowerCondition[] = "fontidx >= 0";
extern const char g_fontColorIndexLowerFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern const char g_fontColorIndexUpperCondition[] = "fontidx < MAXFONTS";
extern const char g_fontColorIndexUpperFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";

extern const char g_fontDigitSizeFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern const char g_fontDigitSizeFormat[] = "Font file [%s]";
extern const char g_fontDigitAllocateFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern const char g_fontDigitAllocateFormat[] = "Font file [%s]";
extern const char g_fontDigitLoadFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern const char g_fontDigitLoadFormat[] = "Font file [%s]";
extern const char g_fontCacheAllocateFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern const char g_fontCacheAllocateFormat[] = "font buffer";
}

static inline int isDoubleByteLead(unsigned char first) {
    return first > 0x7f && (first < 0xa0 || first > 0xdf);
}

static inline unsigned short normalizeFontByte(unsigned char code) {
    if ((code < 0x20 || code > 0x7e) && (code < 0xa1 || code > 0xdf) && code)
        return '?';
    return code;
}

extern "C" const char g_fontExpandWidthCondition[] = "x_drawsize";
extern "C" const char g_fontExpandWidthFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern "C" const unsigned char g_fontBitMasks[] = {
    0x80, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x01,
};

extern "C" void __fastcall Font_ExpandGlyphMask(unsigned char *dst, int dstStride,
    const unsigned char *src, int srcStride, int height, unsigned bitOffset, int width, unsigned char color) {
    if (!width)
        Game_Assert(871, g_fontExpandWidthFile, g_fontExpandWidthCondition);
    unsigned byteOffset = bitOffset >> 3;
    unsigned firstBit = bitOffset & 7;
    do {
        const unsigned char *input;
        unsigned char *output;
        int remaining;
        unsigned char bits;
        unsigned bit;
        input = src + byteOffset;
        bit = firstBit;
        remaining = width;
        bits = *input++;
        output = dst;
        do {
            *output = color;
            if (!(g_fontBitMasks[bit] & bits))
                *output = 0;
            ++output;
            --remaining;
            bit = (bit + 1) & 7;
            if (!bit)
                bits = *input++;
        } while (remaining);
        dst += dstStride;
        src += srcStride;
    } while (--height);
}

extern "C" void __fastcall Font_LoadDigitBitmap(const char *path) {
    int width;
    int height;
    if (!Graph_ReadPcxSize(path, &width, &height)) {
        g_errorFile = g_fontDigitSizeFile;
        g_errorLine = 128;
        Game_Error(0, g_fontDigitSizeFormat, path);
    }
    if (!Graph_InitBitmap(&g_fontDigitBitmap, width, height, 0)) {
        g_errorFile = g_fontDigitAllocateFile;
        g_errorLine = 134;
        Game_Error(0, g_fontDigitAllocateFormat, path);
    }
    if (!Graph_ReadPcxPixels(path, &g_fontDigitBitmap)) {
        g_errorFile = g_fontDigitLoadFile;
        g_errorLine = 140;
        Game_Error(0, g_fontDigitLoadFormat, path);
    }
}

extern "C" void __fastcall Font_FreeDigitBitmap() {
    Graph_FreeBitmap(&g_fontDigitBitmap);
}

extern "C" unsigned short __fastcall Font_MapDoubleByte(unsigned char first, unsigned char second) {
    unsigned char leadBytes[] = {
        0x81, 0x82, 0x83, 0x84, 0x87, 0x88, 0x89, 0x8a,
        0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x92,
        0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a,
        0x9b, 0x9c, 0x9d, 0x9e, 0x9f, 0xe0, 0xe1, 0xe2,
        0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9, 0xea,
        0xec, 0xed, 0xee, 0xef, 0xfa, 0xfb, 0xfc, 0,
    };

    int index = 0;
    if (first != leadBytes[0]) {
        while (leadBytes[index]) {
            ++index;
            if (leadBytes[index] == first)
                break;
        }
    }
    if (leadBytes[index] && second >= 0x40)
        return index * 192 + second + 176;
    return '?';
}

extern "C" unsigned short __fastcall Font_NormalizeByte(unsigned char code) {
    return normalizeFontByte(code);
}

extern "C" unsigned short __fastcall Font_ReadCharacter(const unsigned char **text) {
    const unsigned char *cursor = *text;
    unsigned char first = *cursor++;
    *text = cursor;
    if (isDoubleByteLead(first)) {
        unsigned char second = *cursor++;
        *text = cursor;
        return Font_MapDoubleByte(first, second);
    }
    return normalizeFontByte(first);
}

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

extern "C" {
AlternateFontInfo g_fontAlternateInfo;
}

extern "C" void __fastcall Font_FreeAlternateFonts() {
    if (!g_singleByteText) {
        Graph_FreeBitmap(&g_fontDigitBitmap);
        if (g_fontAlternateInfo.pixels)
            Game_FreeSlot(&g_fontAlternateInfo.pixels);
        Game_FreeSlot(&g_fontWorkBuffer);
    }
}

extern "C" unsigned __fastcall Font_InitBitmapCache(unsigned capacity) {
    if (g_singleByteText) {
        g_fontWorkCapacity = capacity;
        g_fontWorkBuffer = static_cast<unsigned char *>(Game_Allocate(capacity));
        if (!g_fontWorkBuffer) {
            g_errorFile = g_fontCacheAllocateFile;
            g_errorLine = 1245;
            Game_Error(3, g_fontCacheAllocateFormat);
        }
        for (int i = 0; i < 20; ++i)
            g_bitmapFontSlots[i].pixels = 0;
    }
    return 1;
}

extern "C" void __fastcall Font_FreeBitmapCache() {
    if (g_singleByteText) {
        for (int i = 0; i < 20; ++i) {
            if (g_bitmapFontSlots[i].pixels) {
                Game_FreeSlot(&g_bitmapFontSlots[i].pixels);
                g_bitmapFontSlots[i].pixels = 0;
            }
        }
        Game_FreeSlot(&g_fontWorkBuffer);
    }
}

static inline unsigned prohibitsLineBreak(const FontBytePair *table, unsigned char first, unsigned char second) {
    if (table[0].first) {
        const FontBytePair *entry = table;
        do {
            if (entry->first == first && entry->second == second)
                return 1;
            ++entry;
        } while (entry->first);
    }
    return 0;
}

extern "C" unsigned __fastcall Font_ProhibitsLineEnd(unsigned char first, unsigned char second) {
    return prohibitsLineBreak(g_fontLineBreakLists[0], first, second);
}

static inline unsigned prohibitsLineStart(const unsigned char *next) {
    unsigned char first = *next++;
    if (first == 0)
        return 0;
    unsigned char second = isDoubleByteLead(first) ? *next : 0;
    return prohibitsLineBreak(g_fontLineBreakLists[1], first, second);
}

extern "C" unsigned __fastcall Font_ProhibitsLineStart(const unsigned char *next) {
    return prohibitsLineStart(next);
}

extern "C" void __fastcall Font_LoadLineBreakList(int list, const char *key) {
    const unsigned char *text = Text_LookUp(key, 1, g_fontEmptyLineBreakList);
    int count = 0;
    if (*text) {
        FontBytePair *entry = g_fontLineBreakLists[list];
        do {
            if (count >= 199)
                break;
            unsigned char first = *text++;
            unsigned char second = isDoubleByteLead(first) ? *text++ : 0;
            entry->first = first;
            entry->second = second;
            ++entry;
            ++count;
        } while (*text);
    }
    g_fontLineBreakLists[list][count].first = 0;
}

extern "C" void __fastcall Font_SetAlternateColor(int index, unsigned char color) {
    if (index < 0)
        Game_Assert(1109, g_fontColorIndexLowerFile, g_fontColorIndexLowerCondition);
    if (index >= 20)
        Game_Assert(1110, g_fontColorIndexUpperFile, g_fontColorIndexUpperCondition);
    g_bitmapFontSlots[index].alternateColor = color;
}

extern "C" void __fastcall Font_DisableIme() {
    HMODULE module = LoadLibraryA(g_fontImeLibrary);
    if (module) {
        typedef BOOL (WINAPI *EnableIme)(HWND, BOOL);
        EnableIme enable = reinterpret_cast<EnableIme>(GetProcAddress(module, g_fontImeProc));
        if (enable)
            enable(0, 0);
        FreeLibrary(module);
    }
}

static inline int alternateFontAvailable(int index) {
    // The retail measurement guard accepts index 20. Cache initialization covers 0 through 19.
    return !(index < 0 || index > 20 || !g_fontAlternateInfo.pixels);
}

static inline int measureAlternate(const unsigned char *input, int index, int remaining, int checkFont = 1) {
    if (checkFont && !alternateFontAvailable(index))
        return 0;
    int total = 0;
    const unsigned char *text = input;
    unsigned short glyph;
    do {
        const unsigned char first = *text++;
        if (isDoubleByteLead(first)) {
            const unsigned char second = *text++;
            glyph = Font_MapDoubleByte(first, second);
        } else {
            glyph = normalizeFontByte(first);
        }
        if (glyph && remaining) {
            --remaining;
            unsigned char width = g_fontAlternateInfo.xDrawSize[glyph];
            total += width + (width > 7) + 1;
        }
    } while (glyph);
    return total;
}

extern "C" int __fastcall Font_MeasureAlternatePrefix(const unsigned char *text, int index, int limit) {
    if (!alternateFontAvailable(index))
        return 0;
    return measureAlternate(text, index, limit, 0);
}

extern "C" int __fastcall Font_MeasureAlternateText(const unsigned char *text, int index) {
    return measureAlternate(text, index, INT_MAX);
}

extern "C" int __fastcall Font_MeasureText(const unsigned char *text, int index) {
    if (!g_singleByteText)
        return measureAlternate(text, index, INT_MAX);
    if (index < 0 || index > 20 || !g_bitmapFontSlots[index].pixels)
        return 0;
    const BitmapFontSlot *slot = &g_bitmapFontSlots[index];
    int total = 0;
    if (*text) {
        do {
            unsigned char code = *text;
            if (code <= 0xff)
                total += slot->glyphWidths[code];
        } while (*++text);
    }
    return total;
}

extern "C" int __fastcall Font_MeasureTextPrefix(const unsigned char *text, int index, int remaining) {
    if (!g_singleByteText)
        return measureAlternate(text, index, remaining);
    if (index < 0 || index > 20 || !g_bitmapFontSlots[index].pixels)
        return 0;
    const BitmapFontSlot *slot = &g_bitmapFontSlots[index];
    int total = 0;
    if (*text) {
        do {
            if (!remaining--)
                break;
            unsigned char code = *text;
            if (code <= 0xff)
                total += slot->glyphWidths[code];
        } while (*++text);
    }
    return total;
}

extern "C" const char g_fontLoadAlternateFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern "C" const char g_fontLoadAlternateFormat[] = "Japanese Font file is not valid [%s]";
#include <stdio.h>
extern "C" const char g_fontBinaryReadMode[] = "rb";

struct AlternateFontHeader {
    unsigned char signature[8];
    unsigned rowBytes;
    unsigned fullWidth;
    unsigned height;
    unsigned glyphCount;
};

extern "C" void __fastcall Font_MeasureGlyphInk(AlternateFontInfo *font, unsigned short character);

extern "C" unsigned __fastcall Font_ReadAlternateFont(AlternateFontInfo *font, const char *path) {
    FILE *stream = fopen(path, g_fontBinaryReadMode);
    if (!stream)
        return 0;
    AlternateFontHeader header;
    if (fread(&header, sizeof(header), 1, stream) != 1) {
        fclose(stream);
        return 0;
    }
    const unsigned char signature = header.signature[0];
    // The retail condition tests every character against the first header byte.
    if (signature != 'F' && signature == 'N'
        && signature == 'J' && signature == 0
        && (header.glyphCount == 0x22c0 || header.glyphCount == 0x22b0)) {
        fclose(stream);
        return 0;
    }
    font->rowBytes = header.rowBytes;
    font->fullWidth = header.fullWidth;
    font->height = header.height;
    font->glyphCount = header.glyphCount;

    font->pixels = static_cast<unsigned char *>(Game_Allocate(font->rowBytes * font->height * font->glyphCount));
    if (fread(font->pixels, font->rowBytes * font->height, 0xf0, stream) != 0xf0) {
        Game_FreeSlot(&font->pixels);
        fclose(stream);
        return 0;
    }
    if (font->glyphCount == 0x22c0) {
        if (fseek(stream, 16 * (font->rowBytes * font->height), SEEK_CUR)) {
            Game_FreeSlot(&font->pixels);
            fclose(stream);
            return 0;
        }
        font->glyphCount = 0x22b0;
    }
    if (fread(font->pixels + 0xf0 * (font->rowBytes * font->height),
              font->rowBytes * font->height, 0x21c0, stream) != 0x21c0) {
        Game_FreeSlot(&font->pixels);
        fclose(stream);
        return 0;
    }
    for (unsigned short i = 0; i < font->glyphCount; ++i)
        Font_MeasureGlyphInk(font, i);
    fclose(stream);
    return 1;
}

extern "C" unsigned __fastcall Font_LoadAlternateFont(const char *path) {
    if (!Font_ReadAlternateFont(&g_fontAlternateInfo, path)) {
        g_errorFile = g_fontLoadAlternateFile;
        g_errorLine = 746;
        Game_Error(0, g_fontLoadAlternateFormat, path);
    }
    return 1;
}

extern "C" const char g_wrapStringCondition[] = "string";
extern "C" const char g_wrapStringFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern "C" const char g_wrapCursorCondition[] = "*string";
extern "C" const char g_wrapCursorFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern "C" const char g_wrapBufferCondition[] = "output";
extern "C" const char g_wrapBufferFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern "C" const char g_wrapCapacityCondition[] = "output_size > 10";
extern "C" const char g_wrapCapacityFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern "C" const char g_wrapWidthCondition[] = "max_pixels_x >= 16";
extern "C" const char g_wrapWidthFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";

static inline int alternateCharacterAdvance(unsigned char first, unsigned char second) {
    unsigned short glyph;
    if (isDoubleByteLead(first))
        glyph = Font_MapDoubleByte(first, second);
    else
        glyph = normalizeFontByte(first);
    unsigned char glyphWidth = g_fontAlternateInfo.xDrawSize[glyph];
    return glyphWidth + (glyphWidth > 7) + 1;
}

extern "C" const char g_fontInkSpanCondition[] = "min_left <= max_right";
extern "C" const char g_fontInkSpanFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern "C" const char g_fontInkWidthCondition[] = "fp->x_draw_size[character]";
extern "C" const char g_fontInkWidthFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern "C" const char g_fontInkEdgeCondition[] = "(unsigned) (fp->x_draw_size[character] + fp->x_draw_start[character]) <= fp->x_size";
extern "C" const char g_fontInkEdgeFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern "C" void __fastcall Font_MeasureGlyphInk(AlternateFontInfo *font, unsigned short character) {
    unsigned width = font->fullWidth;
    int rightEdge = width - 1;
    int minLeft = rightEdge;
    int maxRight = 0;
    int foundInk = 0;
    unsigned height = font->height;
    if (height) {
        for (unsigned y = 0; y < font->height; ++y) {
            const unsigned char *row = font->pixels + ((character * height + y) * font->rowBytes);
            unsigned byte = 0;
            int nonempty = 0;
            const unsigned char *scan = row;
            do {
                if (*scan++)
                    nonempty = 1;
                ++byte;
            } while (byte < font->rowBytes && !nonempty);
            if (nonempty) {
                int left;
                unsigned bit;
                int foundLeft;
                const unsigned char *leftScan;
                left = 0;
                leftScan = row;
                foundInk = 1;
                bit = 0;
                foundLeft = 0;
                do {
                    if (*leftScan & g_fontBitMasks[bit]) {
                        foundLeft = 1;
                    } else {
                        ++left;
                        bit = (bit + 1) & 7;
                        if (!bit)
                            ++leftScan;
                    }
                } while (!foundLeft && width - left != 1);
                int right = rightEdge;
                int foundRight = 0;
                const unsigned char *rightScan = row + font->rowBytes - 1;
                // The retail right scan uses a remainder of seven here.
                bit = 7 - (width - 1) % 7;
                do {
                    if (*rightScan & g_fontBitMasks[bit]) {
                        foundRight = 1;
                    } else {
                        --right;
                        if (bit)
                            --bit;
                        else {
                            bit = 7;
                            --rightScan;
                        }
                    }
                } while (!foundRight && right);
                if (left < minLeft)
                    minLeft = left;
                if (maxRight < right)
                    maxRight = right;
            }
        }
    }
    if (maxRight < minLeft && foundInk)
        foundInk = 0;
    if (!foundInk) {
        font->xDrawStart[character] = 0;
        font->xDrawSize[character] = 6;
    } else {
        if (minLeft > maxRight)
            Game_Assert(598, g_fontInkSpanFile, g_fontInkSpanCondition);
        font->xDrawStart[character] = minLeft;
        font->xDrawSize[character] = maxRight - minLeft + 1;
        if (!font->xDrawSize[character])
            Game_Assert(615, g_fontInkWidthFile, g_fontInkWidthCondition);
        if (static_cast<unsigned>(font->xDrawSize[character] + font->xDrawStart[character]) > font->fullWidth)
            Game_Assert(616, g_fontInkEdgeFile, g_fontInkEdgeCondition);
    }
}

#include "graph_blit.h"

extern "C" {
GraphClipRect g_fontDefaultClip = {0, 0, 640, 480};
}

#include "game_report.h"
#include <string.h>

extern "C" {
extern unsigned char g_paletteRemaps[];
}
extern "C" const char g_fontDigitOverflowFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern "C" const char g_fontDigitOverflowFormat[] = "Requested string exceeded work buffer";

extern "C" {
extern const char g_fontSlotIndexCondition[] = "fontidx >= 0 && fontidx < MAXFONTS";
extern const char g_fontSlotIndexFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern const char g_fontSlotSizeFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern const char g_fontSlotSizeFormat[] = "Font file [%s]";
extern const char g_fontSlotAllocateFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern const char g_fontSlotAllocateFormat[] = "font";
extern const char g_fontGlyphLimitFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern const char g_fontGlyphLimitFormat[] = "Too many letters in font file %s";
}

extern "C" void __fastcall Font_WrapAlternateLine(int, const unsigned char **string,
    unsigned char *buffer, int outputSize, int maxPixels, int *width) {
    if (!string)
        Game_Assert(377, g_wrapStringFile, g_wrapStringCondition);
    if (!*string)
        Game_Assert(378, g_wrapCursorFile, g_wrapCursorCondition);
    unsigned char *output = buffer;
    if (!output)
        Game_Assert(379, g_wrapBufferFile, g_wrapBufferCondition);
    if (outputSize <= 10)
        Game_Assert(380, g_wrapCapacityFile, g_wrapCapacityCondition);
    if (maxPixels < 16)
        Game_Assert(381, g_wrapWidthFile, g_wrapWidthCondition);

    int done = 0;
    int pixels = 0;
    // The retail routine records the width on the first accepted break.
    int committedPixels;
    const unsigned char *scan = *string;
    const unsigned char *consumed = scan;
    do {
        int allowBreak = 0;
        const unsigned char *start = scan;
        unsigned char first = *scan++;
        unsigned char second = isDoubleByteLead(first) ? *scan++ : 0;
        if (!first) {
            scan = start;
            allowBreak = 1;
            done = 1;
        } else {
            int advance = alternateCharacterAdvance(first, second);
            if (pixels + advance > maxPixels) {
                if (!committedPixels)
                    allowBreak = 1;
                done = 1;
                scan = start;
            } else {
                pixels += advance;
                if (!prohibitsLineBreak(g_fontLineBreakLists[0], first, second) && !prohibitsLineStart(scan))
                    allowBreak = 1;
            }
        }
        if (allowBreak) {
            committedPixels = pixels;
            while (consumed != scan && outputSize > 2) {
                *output++ = *consumed++;
                --outputSize;
            }
        }
    } while (!done);
    output[0] = 0;
    output[1] = 0;
    *string = consumed;
    if (width)
        *width = committedPixels;
}

extern "C" int __fastcall Font_GetHeight(int index) {
    if (index < 0 || index > 20)
        return 0;
    if (g_singleByteText && g_bitmapFontSlots[index].pixels)
        return g_bitmapFontSlots[index].height;
    if (!g_singleByteText && g_fontAlternateInfo.pixels)
        return g_fontAlternateInfo.height;
    return 0;
}

extern "C" unsigned __fastcall Font_SetDefaultClip(int x, int y, int width, int height) {
    if (g_singleByteText) {
        g_fontDefaultClip.x = x;
        g_fontDefaultClip.y = y;
        g_fontDefaultClip.width = width;
        g_fontDefaultClip.height = height;
    }
    return 1;
}

extern "C" void __fastcall Font_DrawDigits(int x, int y, const unsigned char *text) {
    if (!*text)
        return;
    unsigned width = strlen(reinterpret_cast<const char *>(text)) * 10;
    if (width * g_fontDigitBitmap.height >= g_fontWorkCapacity) {
        g_reportFile = g_fontDigitOverflowFile;
        g_reportLine = 172;
        Game_Report(1, g_fontDigitOverflowFormat);
        return;
    }
    memset(g_fontWorkBuffer, 0, width * g_fontDigitBitmap.height);
    GraphBitmap raster;
    Graph_InitBitmap(&raster, width, g_fontDigitBitmap.height, g_fontWorkBuffer);

    unsigned position = 0;
    unsigned short code = *text++;
    while (code) {
        unsigned next = position + 10;
        if (next > width)
            break;
        Graph_BlitBitmap(&raster, 0, 0, position, 0, &g_fontDigitBitmap,
                         code * 11 - 244, 0, 10, g_fontDigitBitmap.height);
        position = next;
        code = *text++;
    }
    Graph_BlitRemapped(Graph_GetDrawBitmap(), 0, 0, x, y, &raster,
                       0, 0, width, g_fontDigitBitmap.height, g_paletteRemaps);
}

extern "C" unsigned __fastcall Font_LoadBitmapSlot(const char *path, int index) {
    if (index < 0 || index >= 20)
        Game_Assert(1293, g_fontSlotIndexFile, g_fontSlotIndexCondition);

    if (g_singleByteText) {
        int color;
        int marker;
        int glyphWidth;
        int glyph;
        int column;
        const unsigned char *pixel;
        BitmapFontSlot *slot = &g_bitmapFontSlots[index];
        if (!Graph_ReadPcxSize(path, &slot->width, &slot->height)) {
            g_errorFile = g_fontSlotSizeFile;
            g_errorLine = 1303;
            Game_Error(0, g_fontSlotSizeFormat, path);
        }
        slot->pixels = static_cast<unsigned char *>(Game_Allocate(slot->width * slot->height));
        if (!slot->pixels) {
            g_errorFile = g_fontSlotAllocateFile;
            g_errorLine = 1308;
            Game_Error(3, g_fontSlotAllocateFormat);
        }
        GraphBitmap bitmap;
        Graph_InitBitmap(&bitmap, slot->width, slot->height, slot->pixels);
        Graph_ReadPcxPixels(path, &bitmap);

        pixel = slot->pixels;
        glyphWidth = 0;
        marker = *pixel++;
        glyph = 0;
        column = 1;
        slot->glyphOffsets[0] = 1;
        for (; column < slot->width; ++column) {
            if (glyph >= 256)
                break;
            const unsigned char *next = pixel++;
            color = *next;
            if (static_cast<unsigned char>(color) == marker) {
                slot->glyphWidths[glyph++] = glyphWidth;
                if (glyph < 256)
                    slot->glyphOffsets[glyph] = column + 1;
                glyphWidth = 0;
            } else {
                ++glyphWidth;
            }
        }
        if (glyph > 256) {
            g_reportFile = g_fontGlyphLimitFile;
            g_reportLine = 1338;
            Game_Report(1, g_fontGlyphLimitFormat, path);
        }
    }
    return 1;
}

extern "C" {
extern GraphDirtyGrid *g_graphActiveDirtyGrid;
void __fastcall provisional_sub_59930(int x, int y, const unsigned char *text, int limit,
    int index, const unsigned char *remap, const GraphClipRect *clip, GraphBitmap *dest);
extern const char g_fontTextOverflowFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern const char g_fontTextOverflowFormat[] = "Requested string exceeded work buffer";
}

static inline int measureBitmapText(const unsigned char *input, int index) {
    const BitmapFontSlot *slot = &g_bitmapFontSlots[index];
    int total = 0;
    const unsigned char *text = input;
    if (*text) {
        do {
            unsigned char code = *text;
            if (code <= 0xff)
                total += slot->glyphWidths[code];
        } while (*++text);
    }
    return total;
}

extern "C" void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text, int limit,
    int index, const unsigned char *remap, const GraphClipRect *clip, GraphBitmap *dest) {
    if (!g_singleByteText) {
        provisional_sub_59930(x, y, text, limit, index, remap, clip, dest);
        return;
    }
    if (!clip)
        clip = &g_fontDefaultClip;
    if (!dest)
        dest = Graph_GetDrawBitmap();
    if (index < 0 || index > 20)
        return;
    const BitmapFontSlot *slot = &g_bitmapFontSlots[index];
    if (!slot->pixels || !strlen(reinterpret_cast<const char *>(text)))
        return;
    int width;
    if (!g_singleByteText)
        width = measureAlternate(text, index, INT_MAX);
    else if (index < 0 || index > 20 || !g_bitmapFontSlots[index].pixels)
        width = 0;
    else
        width = measureBitmapText(text, index);
    int size = slot->height * width;
    if (size >= static_cast<int>(g_fontWorkCapacity)) {
        g_reportFile = g_fontTextOverflowFile;
        g_reportLine = 1464;
        Game_Report(1, g_fontTextOverflowFormat);
        return;
    }
    memset(g_fontWorkBuffer, 0, size);
    GraphBitmap atlas;
    GraphBitmap raster;
    Graph_InitBitmap(&atlas, slot->width, slot->height, slot->pixels);
    Graph_InitBitmap(&raster, width, slot->height, g_fontWorkBuffer);
    if (limit)
        limit = limit < width ? limit : width;
    else
        limit = width;
    int position = 0;
    const unsigned char *cursor = text;
    while (*cursor) {
        unsigned char code = *cursor;
        if (code <= 0xff) {
            int advance = slot->glyphWidths[code];
            int next = position + advance;
            if (limit < next)
                break;
            Graph_BlitBitmap(&raster, 0, 0, position, 0, &atlas,
                static_cast<short>(slot->glyphOffsets[code]), 0, advance, slot->height - 1);
            position = next;
        }
        ++cursor;
    }
    if (remap)
        Graph_BlitRemapped(dest, clip, g_graphActiveDirtyGrid, x, y, &raster,
            0, 0, width, slot->height, remap);
}

// Provisional name: original spelling and meaning of the unused first argument are unknown.
// The retail caller at RVA 0x2a840 passes ECX=1, the character in EDX,
// and a zero trail byte on the stack. The target consumes that stack slot.
int __fastcall provisional_font_596a0(int fontIndex, unsigned char first, unsigned char second) {
    return alternateCharacterAdvance(first, second);
}

static inline void inlineFont_ExpandGlyphMask(unsigned char *dst, int dstStride,
    const unsigned char *src, int srcStride, int height, unsigned bitOffset, int width, unsigned char color) {
    if (!width)
        Game_Assert(871, g_fontExpandWidthFile, g_fontExpandWidthCondition);
    unsigned byteOffset = bitOffset >> 3;
    unsigned firstBit = bitOffset & 7;
    do {
        const unsigned char *input;
        unsigned char *output;
        int remaining;
        unsigned char bits;
        unsigned bit;
        input = src + byteOffset;
        bit = firstBit;
        remaining = width;
        bits = *input++;
        output = dst;
        do {
            *output = color;
            if (!(g_fontBitMasks[bit] & bits))
                *output = 0;
            ++output;
            --remaining;
            bit = (bit + 1) & 7;
            if (!bit)
                bits = *input++;
        } while (remaining);
        dst += dstStride;
        src += srcStride;
    } while (--height);
}

static inline int inlineFont_MeasureText(const unsigned char *text, int index) {
    if (!g_singleByteText)
        return measureAlternate(text, index, INT_MAX);
    if (index < 0 || index > 20 || !g_bitmapFontSlots[index].pixels)
        return 0;
    const BitmapFontSlot *slot = &g_bitmapFontSlots[index];
    int total = 0;
    if (*text) {
        do {
            unsigned char code = *text;
            if (code <= 0xff)
                total += slot->glyphWidths[code];
        } while (*++text);
    }
    return total;
}

extern "C" const char g_fontAlternateOverflowFile[];
extern "C" const char g_fontAlternateOverflowFormat[];

static inline unsigned short readDrawCharacter(const unsigned char * volatile *cursor) {
    if (**cursor == '\t') {
        ++*cursor;
        return '\t';
    }
    unsigned char first = *(*cursor)++;
    if (isDoubleByteLead(first)) {
        unsigned char second = *(*cursor)++;
        return Font_MapDoubleByte(first, second);
    }
    return normalizeFontByte(first);
}

// Provisional behavioral recovery of Font.c routine at RVA 0x59930.
extern "C" void __fastcall provisional_sub_59930(int x, int y, const unsigned char *text,
    int limit, int index, const unsigned char *remap, const GraphClipRect *clip,
    GraphBitmap *dest) {
    if (!clip)
        clip = &g_fontDefaultClip;
    if (!dest)
        dest = Graph_GetDrawBitmap();
    if (!alternateFontAvailable(index) || !*text || dest->height < y)
        return;

    unsigned width = inlineFont_MeasureText(text, index);
    unsigned area = width * g_fontAlternateInfo.height;
    if (area >= g_fontWorkCapacity) {
        g_reportFile = g_fontAlternateOverflowFile;
        g_reportLine = 953;
        Game_Report(1, g_fontAlternateOverflowFormat);
        return;
    }
    memset(g_fontWorkBuffer, 0, area);
    GraphBitmap raster;
    Graph_InitBitmap(&raster, width, g_fontAlternateInfo.height, g_fontWorkBuffer);
    if (limit)
        limit = (int)(width < (unsigned)limit ? width : (unsigned)limit);
    else
        limit = (int)width;

    int position = 0;
    const unsigned char * volatile cursor = text;
    unsigned short glyph = readDrawCharacter(&cursor);
    while (glyph) {
        if (glyph >= 0x22b0)
            glyph = '?';
        if (glyph == '\t') {
            position = position - position % 60 + 60;
        } else {
            int ink = g_fontAlternateInfo.xDrawSize[glyph];
            int next = (ink > 7) + position + ink + 1;
            if (next > (int)limit)
                break;
            inlineFont_ExpandGlyphMask(raster.pixels + (g_fontAlternateInfo.xDrawSize[glyph] > 7) + position,
                raster.width, g_fontAlternateInfo.pixels + glyph * g_fontAlternateInfo.rowBytes * g_fontAlternateInfo.height,
                g_fontAlternateInfo.rowBytes, g_fontAlternateInfo.height,
                g_fontAlternateInfo.xDrawStart[glyph], ink, g_bitmapFontSlots[index].alternateColor);
            position = next;
        }
        glyph = readDrawCharacter(&cursor);
    }
    if (remap)
        Graph_BlitRemapped(dest, clip, g_graphActiveDirtyGrid, x, y, &raster, 0, 0, width,
                           g_fontAlternateInfo.height, remap);
}
