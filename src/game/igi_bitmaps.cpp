#include "game_error.h"
#include "graph_fill.h"

extern "C" {
GraphBitmap g_igiStaticBitmaps[8] = {};
extern char g_igiStaticName[];
extern char g_runLoadingRoot[], g_igiDirectory[];
extern const char g_igiEmptySuffix[], g_igiEmptyName[];
extern const char retail_source_path_001d1550[], retail_source_path_001d15b4[];
extern const char g_igiInvalidBitmap[], g_igiBitmapError[];

void __fastcall Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);
int __fastcall Bmp_Load(const char *path, unsigned char **pixels, void *palette,
                                     int *width, int *height, int *depth);
void *__fastcall Game_Allocate(unsigned size);
unsigned __fastcall Random_NextClockSeeded(unsigned limit);
}

extern "C" void __fastcall Igi_LoadStaticBitmaps() {
    char path[260];
    unsigned char *pixels;
    int width, height, depth;
    int index = 0;
    for (GraphBitmap *bitmap = g_igiStaticBitmaps; bitmap < g_igiStaticBitmaps + 8; ++bitmap, ++index) {
        g_igiStaticName[6] = '0' + index / 10;
        g_igiStaticName[7] = '0' + index % 10;
        Path_JoinParts(path, g_runLoadingRoot, g_igiDirectory, g_igiStaticName,
                       g_igiEmptyName, g_igiEmptySuffix);
        if (!Bmp_Load(path, &pixels, 0, &width, &height, &depth)) {
            if (depth == 8 && width == 130 && height == 127) {
                if (!Graph_InitBitmap(bitmap, width, height, pixels)) {
                    g_errorFile = retail_source_path_001d15b4;
                    g_errorLine = 5832;
                    Game_Error(3, g_igiBitmapError, path);
                }
            } else {
                g_errorFile = retail_source_path_001d1550;
                g_errorLine = 5825;
                Game_Error(4, g_igiInvalidBitmap, path, 130, 127);
            }
        } else {
            pixels = (unsigned char *) Game_Allocate(130 * 127);
            Graph_InitBitmap(bitmap, 130, 127, pixels);
            Graph_FillBitmap(bitmap, 0, 0, Random_NextClockSeeded(256));
        }
    }
}
