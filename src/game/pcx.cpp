#include <string.h>

#include "game_error.h"
#include "pcx.h"

extern "C" {
void __fastcall Path_JoinParts(char *out, const char *root, const char *first, const char *second,
    const char *third, const char *suffix);

extern const char g_pcxNoSubdir[] = "";
extern const char g_pcxNoComponent[] = "";
extern const char g_pcxNoExtension[] = "";
extern const char g_pcxReadSizeFile[] = "D:\\Dev\\Projects\\DarkReign\\Pcx.c";
extern const char g_pcxReadSizeFormat[] = "pcx file [%s]";
extern const char g_pcxWrongSizeFile[] = "D:\\Dev\\Projects\\DarkReign\\Pcx.c";
extern const char g_pcxWrongSizeFormat[] = "Bad size for PCX [%s] (Expect: %dx%d) (Found: %dx%d)";
extern const char g_pcxAllocateFile[] = "D:\\Dev\\Projects\\DarkReign\\Pcx.c";
extern const char g_pcxAllocateFormat[] = "PCX [%s]";
}

extern "C" unsigned __fastcall Pcx_LoadBitmap(const char *root, const char *name, GraphBitmap *bitmap,
    int expectedWidth, int expectedHeight) {
    char path[260];
    int width, height;
    Path_JoinParts(path, root, name, g_pcxNoSubdir, g_pcxNoComponent, g_pcxNoExtension);
    if (!Graph_ReadPcxSize(path, &width, &height)) {
        g_errorFile = g_pcxReadSizeFile;
        g_errorLine = 42;
        Game_Error(0, g_pcxReadSizeFormat, path);
    }
    if (expectedWidth && expectedHeight && (width != expectedWidth || height != expectedHeight)) {
        g_errorFile = g_pcxWrongSizeFile;
        g_errorLine = 51;
        // The retail diagnostic passes only the four dimensions to this format.
        Game_Error(4, g_pcxWrongSizeFormat, expectedWidth, expectedHeight, width, height);
    }
    if (!Graph_InitBitmap(bitmap, width, height, 0)) {
        g_errorFile = g_pcxAllocateFile;
        g_errorLine = 58;
        Game_Error(3, g_pcxAllocateFormat, path);
    }
    Graph_ReadPcxPixels(path, bitmap);
    return 1;
}

extern "C" {
extern const char g_pcxScreenNoSecond[] = "";
extern const char g_pcxScreenNoThird[] = "";
extern const char g_pcxScreenNoSuffix[] = "";
extern const char g_pcxScreenReadSizeFile[] = "D:\\Dev\\Projects\\DarkReign\\Pcx.c";
extern const char g_pcxScreenReadSizeFormat[] = "pcx file [%s]";
extern const char g_pcxScreenWrongSizeFile[] = "D:\\Dev\\Projects\\DarkReign\\Pcx.c";
extern const char g_pcxScreenWrongSizeFormat[] = "Bad size for PCX [%s] (Expect: 640x480) (Found: %dx%d)";
unsigned __fastcall Graph_ReadPcxPalette(const char *path, GraphRgb *palette);
void __fastcall Graph_SetPalette(const GraphRgb *palette, int first, int count);
GraphBitmap *__fastcall Graph_GetDrawBitmap();
void __fastcall BackBuffer_Present();
}

extern "C" unsigned __fastcall Pcx_ShowFullscreen(const char *root, const char *name) {
    char path[260];
    int width, height;
    Path_JoinParts(path, root, name, g_pcxScreenNoSecond, g_pcxScreenNoThird, g_pcxScreenNoSuffix);
    if (!Graph_ReadPcxSize(path, &width, &height)) {
        g_errorFile = g_pcxScreenReadSizeFile;
        g_errorLine = 87;
        Game_Error(0, g_pcxScreenReadSizeFormat, path);
    }
    if (width != 640 || height != 480) {
        g_errorFile = g_pcxScreenWrongSizeFile;
        g_errorLine = 93;
        // The retail diagnostic passes only the two dimensions to this format.
        Game_Error(4, g_pcxScreenWrongSizeFormat, width, height);
    }
    GraphRgb palette[256];
    memset(palette, 0, sizeof(palette));
    Graph_SetPalette(palette, 0, 256);
    Graph_ReadPcxPalette(path, palette);
    Graph_ReadPcxPixels(path, Graph_GetDrawBitmap());
    BackBuffer_Present();
    Graph_SetPalette(palette, 0, 256);
    return 1;
}

extern "C" {
extern const char g_pcxUnspecifiedNoSecond[] = "";
extern const char g_pcxUnspecifiedNoThird[] = "";
extern const char g_pcxUnspecifiedNoSuffix[] = "";
extern const char g_pcxUnspecifiedReadSizeFile[] = "D:\\Dev\\Projects\\DarkReign\\Pcx.c";
extern const char g_pcxUnspecifiedReadSizeFormat[] = "pcx file [%s]";
}

extern "C" unsigned __fastcall Pcx_LoadBitmapAnySize(const char *root, const char *name, GraphBitmap *bitmap) {
    char path[260];
    int width, height;
    Path_JoinParts(path, root, name, g_pcxUnspecifiedNoSecond, g_pcxUnspecifiedNoThird, g_pcxUnspecifiedNoSuffix);
    if (!Graph_ReadPcxSize(path, &width, &height)) {
        g_errorFile = g_pcxUnspecifiedReadSizeFile;
        g_errorLine = 120;
        Game_Error(0, g_pcxUnspecifiedReadSizeFormat, path);
    }
    Graph_InitBitmap(bitmap, width, height, 0);
    Graph_ReadPcxPixels(path, bitmap);
    return 1;
}
