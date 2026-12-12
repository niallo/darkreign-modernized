#include "game_error.h"
#include "graph.h"
#include "retail_strings.h"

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
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Path_JoinParts(char *output, const char *root, const char *first,
    const char *second, const char *name, const char *extension);
const unsigned char *__fastcall Text_LookUp(const char *key, int reportMissing, const char *fallback);
unsigned __fastcall Font_ReadAlternateFont(AlternateFontInfo *font, const char *path);

extern unsigned g_fontWorkCapacity;
extern unsigned char *g_fontWorkBuffer;
extern GraphBitmap g_fontDigitBitmap;
extern AlternateFontInfo g_fontAlternateInfo;
extern BitmapFontSlot g_bitmapFontSlots[20];
extern FontBytePair g_fontLineBreakLists[2][200];
extern char g_graphicsPath[];

extern const char fontInitFile[];
extern const char fontInitBuffer[];
extern const char alternateExtension[];
extern const char alternateName[];
extern const char alternateSecond[];
extern const char alternateFirst[];
extern const char digitExtension[];
extern const char digitName[];
extern const char digitSecond[];
extern const char digitFirst[];
extern const char wrapLeft[];
extern const char wrapRight[];

extern const char g_fontEmptyLineBreakList[];
extern const char g_fontColorIndexLowerCondition[];
extern const char g_fontColorIndexLowerFile[];
extern const char g_fontColorIndexUpperCondition[];
extern const char g_fontColorIndexUpperFile[];
extern const char g_fontLoadAlternateFile[];
extern const char g_fontLoadAlternateFormat[];
extern const char g_fontDigitSizeFile[];
extern const char g_fontDigitSizeFormat[];
extern const char g_fontDigitAllocateFile[];
extern const char g_fontDigitAllocateFormat[];
extern const char g_fontDigitLoadFile[];
extern const char g_fontDigitLoadFormat[];
}

static inline int isDoubleByteLead(unsigned char first) {
    return first > 0x7f && (first < 0xa0 || first > 0xdf);
}

static inline void setAlternateColor(int index, unsigned char color) {
    if (index < 0)
        DR_ASSERT_AT(1109, g_fontColorIndexLowerFile, g_fontColorIndexLowerCondition, "fontidx >= 0");
    if (index >= 20)
        DR_ASSERT_AT(1110, g_fontColorIndexUpperFile, g_fontColorIndexUpperCondition, "fontidx < MAXFONTS");
    g_bitmapFontSlots[index].alternateColor = color;
}

static inline unsigned loadAlternateFont(const char *path) {
    if (!Font_ReadAlternateFont(&g_fontAlternateInfo, path)) {
        g_errorFile = DR_STR(g_fontLoadAlternateFile, "D:\\Dev\\Projects\\DarkReign\\Font.c");
        g_errorLine = 746;
        Game_Error(0, DR_STR(g_fontLoadAlternateFormat, "Japanese Font file is not valid [%s]"), path);
    }
    return 1;
}

static inline void loadDigitBitmap(const char *path) {
    int width;
    int height;
    if (!Graph_ReadPcxSize(path, &width, &height)) {
        g_errorFile = DR_STR(g_fontDigitSizeFile, "D:\\Dev\\Projects\\DarkReign\\Font.c");
        g_errorLine = 128;
        Game_Error(0, DR_STR(g_fontDigitSizeFormat, "Font file [%s]"), path);
    }
    if (!Graph_InitBitmap(&g_fontDigitBitmap, width, height, 0)) {
        g_errorFile = DR_STR(g_fontDigitAllocateFile, "D:\\Dev\\Projects\\DarkReign\\Font.c");
        g_errorLine = 134;
        Game_Error(0, DR_STR(g_fontDigitAllocateFormat, "Font file [%s]"), path);
    }
    if (!Graph_ReadPcxPixels(path, &g_fontDigitBitmap)) {
        g_errorFile = DR_STR(g_fontDigitLoadFile, "D:\\Dev\\Projects\\DarkReign\\Font.c");
        g_errorLine = 140;
        Game_Error(0, DR_STR(g_fontDigitLoadFormat, "Font file [%s]"), path);
    }
}

static inline void loadLineBreakList(int list, const char *key) {
    const unsigned char *text = Text_LookUp(key, 1, DR_STR(g_fontEmptyLineBreakList, ""));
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

// Semantic recovery of Font.c routine at RVA 0x59e20 (provisional_sub_59e20).
// Allocates the font work buffer, clears alternate font slot colors, loads the
// Japanese/alternate font (.fnj), digit PCX bitmap, and line-break lock lists.
// Original function name is not present in retail strings; no direct callers found.
extern "C" unsigned __fastcall Font_InitAlternate() {
    char assetPath[260];
    g_fontWorkCapacity = 0x5000;
    g_fontWorkBuffer = static_cast<unsigned char *>(Game_Allocate(g_fontWorkCapacity));
    if (!g_fontWorkBuffer) {
        g_errorFile = DR_STR(fontInitFile, "D:\\Dev\\Projects\\DarkReign\\Font.c");
        g_errorLine = 1132;
        Game_Error(3, DR_STR(fontInitBuffer, "font buffer"));
    }
    for (int i = 0; i < 20; ++i)
        setAlternateColor(i, 0);
    g_fontAlternateInfo.pixels = 0;
    Path_JoinParts(
        assetPath,
        g_graphicsPath,
        DR_STR(alternateFirst, ""),
        DR_STR(alternateSecond, ""),
        DR_STR(alternateName, "font12"),
        DR_STR(alternateExtension, ".fnj"));
    loadAlternateFont(assetPath);
    Path_JoinParts(
        assetPath,
        g_graphicsPath,
        DR_STR(digitFirst, ""),
        DR_STR(digitSecond, ""),
        DR_STR(digitName, "fontdigi"),
        DR_STR(digitExtension, ".pcx"));
    loadDigitBitmap(assetPath);
    loadLineBreakList(0, DR_STR(wrapLeft, "FONT_WRAP_LOCK_LEFT"));
    loadLineBreakList(1, DR_STR(wrapRight, "FONT_WRAP_LOCK_RIGHT"));
    return 1;
}
