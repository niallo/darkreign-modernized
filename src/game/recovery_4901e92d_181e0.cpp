// GOG 2.1.0.46 DKREIGN.EXE RVA [0x181e0, 0x18309) (297-byte body; 316 bytes
// including alignment pad and 4-entry switch jump table at [0x1830c, 0x1831c)).
// Queue symbol: provisional_sub_181e0. Reconstructed as @Pixmap_LoadBmp@12.
// Source file anchor: D:\Dev\Projects\DarkReign\Pixmap.c (lines 44, 47, 50, 53, 59).
// Adjacent to Pixmap_Init (0x181d0) and Pixmap_SaveBmp (0x18320).

#include "game_error.h"
#include "retail_strings.h"

// Layout agrees with Pixmap_Init (0x181d0) and Pixmap_SaveBmp (0x18320);
// no shared Pixmap header exists in include/.
struct Pixmap {
    unsigned char *pixels;
    int width;
    int height;
    unsigned char *palette;
};

extern "C" {
int __fastcall Bmp_Load(const char *path, unsigned char **pixels,
                        unsigned char **palette, int *width, int *height,
                        int *depth);

extern const char retail_source_path_001c98ac[];
extern const char retail_source_path_001c98e4[];
extern const char retail_source_path_001c9924[];
extern const char retail_source_path_001c9974[];
extern const char retail_source_path_001c99c4[];

extern const char g_pixmapLoadFileMessage[];
extern const char g_pixmapLoadInvalidMessage[];
extern const char g_pixmapLoadUnsupportedMessage[];
extern const char g_pixmapLoadUnhandledMessage[];
extern const char g_pixmapLoadNot8BitMessage[];

int __fastcall Pixmap_LoadBmp(Pixmap *pixmap, const char *path, int loadPalette)
{
    unsigned char *palette;
    int height;
    int width;
    unsigned char *pixels;
    int depth;

    palette = 0;

    // Deliberate fallthrough: Game_Error is allowed to return in retail.
    switch (Bmp_Load(path, &pixels, loadPalette ? &palette : 0,
                     &width, &height, &depth)) {
    case 0:
        break;
    case 1:
        g_errorFile = DR_STR(retail_source_path_001c98ac, "D:\\Dev\\Projects\\DarkReign\\Pixmap.c");
        g_errorLine = 44;
        Game_Error(0, DR_STR(g_pixmapLoadFileMessage, "Bitmap file [%s]"), path);
    case 2:
        g_errorFile = DR_STR(retail_source_path_001c98e4, "D:\\Dev\\Projects\\DarkReign\\Pixmap.c");
        g_errorLine = 47;
        Game_Error(4, DR_STR(g_pixmapLoadInvalidMessage, "Invalid bitmap file [%s]"), path);
    case 3:
        g_errorFile = DR_STR(retail_source_path_001c9924, "D:\\Dev\\Projects\\DarkReign\\Pixmap.c");
        g_errorLine = 50;
        Game_Error(4, DR_STR(g_pixmapLoadUnsupportedMessage, "Invalid bitmap file (not supported) [%s]"), path);
    default:
        g_errorFile = DR_STR(retail_source_path_001c9974, "D:\\Dev\\Projects\\DarkReign\\Pixmap.c");
        g_errorLine = 53;
        Game_Error(4, DR_STR(g_pixmapLoadUnhandledMessage, "Invalid bitmap file (unhandled error) [%s]"), path);
    }

    if (depth != 8) {
        g_errorFile = DR_STR(retail_source_path_001c99c4, "D:\\Dev\\Projects\\DarkReign\\Pixmap.c");
        g_errorLine = 59;
        Game_Error(4, DR_STR(g_pixmapLoadNot8BitMessage, "Invalid bitmap file (must be 8bit) [%s]"), path);
    }

    pixmap->pixels = pixels;
    pixmap->palette = palette;
    pixmap->width = width;
    pixmap->height = height;
    return 1;
}
}
