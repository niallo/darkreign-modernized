#include "retail_strings.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x18320; queue provisional_sub_18320.
// Layout agrees with Pixmap_Init (0x181d0); no shared Pixmap header exists.
struct Pixmap {
    unsigned char *pixels;
    int width;
    int height;
    unsigned char *palette;
};
extern const char *g_errorFile;
extern int g_errorLine;
extern "C" unsigned __cdecl Game_Error(int category, const char *format, ...);
extern "C" int __fastcall Bitmap_SaveBmp(const char *, const unsigned char *,
    const unsigned char *, int, int, int);
extern "C" {
extern const char retail_source_path_001c9a10[];
extern const char retail_source_path_001c9a48[];
extern const char retail_source_path_001c9a8c[];
extern const char retail_source_path_001c9ae0[];
extern const char g_pixmapBitmapFileMessage[];
extern const char g_pixmapSaveFailureMessage[];
extern const char g_pixmapSaveUnsupportedMessage[];
extern const char g_pixmapSaveUnhandledMessage[];

int __fastcall Pixmap_SaveBmp(Pixmap *pixmap, const char *path, int savePalette)
{
    const unsigned char *palette = 0;
    if (savePalette) palette = pixmap->palette;
    // Deliberate fallthrough: Game_Error is allowed to return in retail.
    switch (Bitmap_SaveBmp(path, pixmap->pixels, palette,
                           pixmap->width, pixmap->height, 8)) {
    case 0: return 1;
    case 1:
        g_errorFile = DR_STR(retail_source_path_001c9a10, "D:\\Dev\\Projects\\DarkReign\\Pixmap.c");
        g_errorLine = 87;
        Game_Error(1, DR_STR(g_pixmapBitmapFileMessage, "bitmap file [%s]"), path);
    case 2:
        g_errorFile = DR_STR(retail_source_path_001c9a48, "D:\\Dev\\Projects\\DarkReign\\Pixmap.c");
        g_errorLine = 90;
        Game_Error(4, DR_STR(g_pixmapSaveFailureMessage, "Unable to save bitmap file [%s]"), path);
    case 3:
        g_errorFile = DR_STR(retail_source_path_001c9a8c, "D:\\Dev\\Projects\\DarkReign\\Pixmap.c");
        g_errorLine = 93;
        Game_Error(4, DR_STR(g_pixmapSaveUnsupportedMessage, "Unable to save bitmap file (not supported) [%s]"), path);
    default:
        g_errorFile = DR_STR(retail_source_path_001c9ae0, "D:\\Dev\\Projects\\DarkReign\\Pixmap.c");
        g_errorLine = 96;
        Game_Error(4, DR_STR(g_pixmapSaveUnhandledMessage, "Unable to save bitmap file (unhandled error) [%s]"), path);
    }
    return 1;
}
}
