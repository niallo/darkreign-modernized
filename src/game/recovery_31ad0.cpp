/*
 * Retail RVA: 0x31ad0 (size 108 B)
 * Queue symbol: provisional_sub_31ad0
 * Semantic name: IgiDisp_LoadFontSlot
 * Source file clue: D:\Dev\Projects\DarkReign\Igidisp.c (line 5717)
 *
 * Builds the bitmap font path from g_interfaceDirectory, g_igiDirectory,
 * fontName, provisional_empty, and provisional_suffix, loads it into fontSlot,
 * and reports a fatal Game_Error if loading fails.
 */

#include "retail_strings.h"

extern const char* g_errorFile;
extern int g_errorLine;

extern "C" {

extern char g_runLoadingRoot[];
extern char g_igiDirectory[];
extern const char provisional_empty[];
extern const char provisional_suffix[];
extern const char provisional_fontFile[];
extern const char provisional_fontError[];

void __fastcall Path_JoinParts(
    char* outPath,
    const char* baseDir,
    const char* subDir,
    const char* fileName,
    const char* middle,
    const char* suffix);
int __fastcall Font_LoadBitmapSlot(const char* path, int fontSlot);
void __cdecl Game_Error(int code, const char* fmt, ...);

void __fastcall IgiDisp_LoadFontSlot(const char* fontName, int fontSlot)
{
    char path[260];

    Path_JoinParts(
        path,
        g_runLoadingRoot,
        g_igiDirectory,
        fontName,
        provisional_empty,
        provisional_suffix);

    if (!Font_LoadBitmapSlot(path, fontSlot)) {
        g_errorFile = DR_STR(provisional_fontFile, "D:\\Dev\\Projects\\DarkReign\\Igidisp.c");
        g_errorLine = 5717;
        Game_Error(0, DR_STR(provisional_fontError, "Font file [%s]"), path);
    }
}

}
