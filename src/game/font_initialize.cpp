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
extern GraphBitmap g_fontDigitBitmap;
extern int g_singleByteText;
extern unsigned g_fontWorkCapacity;
extern unsigned char *g_fontWorkBuffer;
extern BitmapFontSlot g_bitmapFontSlots[20];
extern FontBytePair g_fontLineBreakLists[2][200];

extern const char g_fontImeLibrary[];
extern const char g_fontImeProc[];
extern const char g_fontEmptyLineBreakList[];

extern const char g_fontColorIndexLowerCondition[];
extern const char g_fontColorIndexLowerFile[];
extern const char g_fontColorIndexUpperCondition[];
extern const char g_fontColorIndexUpperFile[];

extern const char g_fontDigitSizeFile[];
extern const char g_fontDigitSizeFormat[];
extern const char g_fontDigitAllocateFile[];
extern const char g_fontDigitAllocateFormat[];
extern const char g_fontDigitLoadFile[];
extern const char g_fontDigitLoadFormat[];
extern const char g_fontCacheAllocateFile[];
extern const char g_fontCacheAllocateFormat[];
}

static inline int isDoubleByteLead(unsigned char first) {
    return first > 0x7f && (first < 0xa0 || first > 0xdf);
}

extern "C" const char g_fontExpandWidthCondition[];
extern "C" const char g_fontExpandWidthFile[];
extern "C" const unsigned char g_fontBitMasks[];

extern "C" void __fastcall Font_ExpandGlyphMask(unsigned char *dst, int dstStride,
    const unsigned char *src, int srcStride, int height, unsigned bitOffset, int width, unsigned char color) ;

static inline void loadDigitBitmap(const char *path) {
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

extern "C" void __fastcall Font_LoadDigitBitmap(const char *path) ;

extern "C" void __fastcall Font_FreeDigitBitmap() ;

extern "C" unsigned short __fastcall Font_MapDoubleByte(unsigned char first, unsigned char second) ;

extern "C" unsigned short __fastcall Font_NormalizeByte(unsigned char code) ;

extern "C" unsigned short __fastcall Font_ReadCharacter(const unsigned char **text) ;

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
extern AlternateFontInfo g_fontAlternateInfo;
}

extern "C" void __fastcall Font_FreeAlternateFonts() ;

extern "C" unsigned __fastcall Font_InitBitmapCache(unsigned capacity) ;

extern "C" void __fastcall Font_FreeBitmapCache() ;

extern "C" unsigned __fastcall Font_ProhibitsLineEnd(unsigned char first, unsigned char second) ;

extern "C" unsigned __fastcall Font_ProhibitsLineStart(const unsigned char *next) ;

static inline void loadLineBreakList(int list, const char *key) {
    const unsigned char *text = Text_LookUp(key, 1, g_fontEmptyLineBreakList);
    int count = 0;
    if (*text) {
        do {
            if (count >= 199)
                break;
            unsigned char first = *text++;
            unsigned char second = isDoubleByteLead(first) ? *text++ : 0;
            g_fontLineBreakLists[list][count].first = first;
            g_fontLineBreakLists[list][count].second = second;
            ++count;
        } while (*text);
    }
    g_fontLineBreakLists[list][count].first = 0;
}

extern "C" void __fastcall Font_LoadLineBreakList(int list, const char *key) ;

static inline void setAlternateColor(int index, unsigned char color) {
    if (index < 0)
        Game_Assert(1109, g_fontColorIndexLowerFile, g_fontColorIndexLowerCondition);
    if (index >= 20)
        Game_Assert(1110, g_fontColorIndexUpperFile, g_fontColorIndexUpperCondition);
    g_bitmapFontSlots[index].alternateColor = color;
}

extern "C" void __fastcall Font_SetAlternateColor(int index, unsigned char color) ;

extern "C" void __fastcall Font_DisableIme() ;

extern "C" int __fastcall Font_MeasureAlternatePrefix(const unsigned char *text, int index, int limit) ;

extern "C" int __fastcall Font_MeasureAlternateText(const unsigned char *text, int index) ;

extern "C" int __fastcall Font_MeasureText(const unsigned char *text, int index) ;

extern "C" int __fastcall Font_MeasureTextPrefix(const unsigned char *text, int index, int remaining) ;

extern "C" const char g_fontLoadAlternateFile[];
extern "C" const char g_fontLoadAlternateFormat[];
#include <stdio.h>
extern "C" const char g_fontBinaryReadMode[];

struct AlternateFontHeader {
    unsigned char signature[8];
    unsigned rowBytes;
    unsigned fullWidth;
    unsigned height;
    unsigned glyphCount;
};

extern "C" void __fastcall Font_MeasureGlyphInk(AlternateFontInfo *font, unsigned short character);

extern "C" unsigned __fastcall Font_ReadAlternateFont(AlternateFontInfo *font, const char *path) ;

static inline unsigned loadAlternateFont(const char *path) {
    if (!Font_ReadAlternateFont(&g_fontAlternateInfo, path)) {
        g_errorFile = g_fontLoadAlternateFile;
        g_errorLine = 746;
        Game_Error(0, g_fontLoadAlternateFormat, path);
    }
    return 1;
}

extern "C" unsigned __fastcall Font_LoadAlternateFont(const char *path) ;

extern "C" const char g_wrapStringCondition[];
extern "C" const char g_wrapStringFile[];
extern "C" const char g_wrapCursorCondition[];
extern "C" const char g_wrapCursorFile[];
extern "C" const char g_wrapBufferCondition[];
extern "C" const char g_wrapBufferFile[];
extern "C" const char g_wrapCapacityCondition[];
extern "C" const char g_wrapCapacityFile[];
extern "C" const char g_wrapWidthCondition[];
extern "C" const char g_wrapWidthFile[];

extern "C" const char g_fontInkSpanCondition[];
extern "C" const char g_fontInkSpanFile[];
extern "C" const char g_fontInkWidthCondition[];
extern "C" const char g_fontInkWidthFile[];
extern "C" const char g_fontInkEdgeCondition[];
extern "C" const char g_fontInkEdgeFile[];
extern "C" void __fastcall Font_MeasureGlyphInk(AlternateFontInfo *font, unsigned short character) ;

#include "graph_blit.h"

extern "C" {
extern GraphClipRect g_fontDefaultClip;
}

#include "game_report.h"
#include <string.h>

extern "C" {
extern unsigned char g_paletteRemaps[];
}
extern "C" const char g_fontDigitOverflowFile[];
extern "C" const char g_fontDigitOverflowFormat[];

extern "C" {
extern const char g_fontSlotIndexCondition[];
extern const char g_fontSlotIndexFile[];
extern const char g_fontSlotSizeFile[];
extern const char g_fontSlotSizeFormat[];
extern const char g_fontSlotAllocateFile[];
extern const char g_fontSlotAllocateFormat[];
extern const char g_fontGlyphLimitFile[];
extern const char g_fontGlyphLimitFormat[];
}

extern "C" void __fastcall Font_WrapAlternateLine(int, const unsigned char **string,
    unsigned char *buffer, int outputSize, int maxPixels, int *width) ;

extern "C" int __fastcall Font_GetHeight(int index) ;

extern "C" unsigned __fastcall Font_SetDefaultClip(int x, int y, int width, int height) ;

extern "C" void __fastcall Font_DrawDigits(int x, int y, const unsigned char *text) ;

extern "C" unsigned __fastcall Font_LoadBitmapSlot(const char *path, int index) ;

#include "win32_shims/io.h"

extern "C" {
extern char g_graphicsPath[];
void __fastcall Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);
extern const char fontInitFile[] = "D:\\Dev\\Projects\\DarkReign\\Font.c";
extern const char fontInitBuffer[] = "font buffer";
extern const char probeExtension[] = ".fnj";
extern const char probeName[] = "font12";
extern const char probeSecond[] = "";
extern const char probeFirst[] = "";
extern const char alternateExtension[] = ".fnj";
extern const char alternateName[] = "font12";
extern const char alternateSecond[] = "";
extern const char alternateFirst[] = "";
extern const char digitExtension[] = ".pcx";
extern const char digitName[] = "fontdigi";
extern const char digitSecond[] = "";
extern const char digitFirst[] = "";
extern const char wrapLeft[] = "FONT_WRAP_LOCK_LEFT";
extern const char wrapRight[] = "FONT_WRAP_LOCK_RIGHT";
}

extern "C" void __fastcall provisional_sub_5a0d0() {
    char probePath[260];
    char assetPath[260];
    g_singleByteText = 1;
    Path_JoinParts(probePath, g_graphicsPath, probeFirst, probeSecond, probeName, probeExtension);
    if (_access(probePath, 0) != -1)
        g_singleByteText = 0;
    if (!g_singleByteText) {
        g_fontWorkCapacity = 0x5000;
        g_fontWorkBuffer = static_cast<unsigned char *>(Game_Allocate(g_fontWorkCapacity));
        if (!g_fontWorkBuffer) {
            g_errorFile = fontInitFile;
            g_errorLine = 1132;
            Game_Error(3, fontInitBuffer);
        }
        for (int i = 0; i < 20; ++i)
            setAlternateColor(i, 0);
        g_fontAlternateInfo.pixels = 0;
        Path_JoinParts(assetPath, g_graphicsPath, alternateFirst, alternateSecond, alternateName, alternateExtension);
        loadAlternateFont(assetPath);
        Path_JoinParts(assetPath, g_graphicsPath, digitFirst, digitSecond, digitName, digitExtension);
        loadDigitBitmap(assetPath);
        loadLineBreakList(0, wrapLeft);
        loadLineBreakList(1, wrapRight);
    }
}
