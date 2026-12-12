#include "game_error.h"
#include "graph.h"

extern "C" {
extern char g_igiDirectory[13], g_runLoadingRoot[];
extern const char emptyBitmapExtension[], emptyBitmapName[];
extern const char retail_source_path_001d1458[], retail_source_path_001d1490[];
extern const char retail_source_path_001d14cc[], retail_source_path_001d1518[];
extern const char bmpReadError[], bmpDepthError[], bmpSizeError[], bmpInitError[];
void __fastcall Path_JoinParts(char *, const char *, const char *, const char *,
                               const char *, const char *);
int __fastcall Bmp_Load(const char *, unsigned char **, void *, int *, int *, int *);
}

extern "C" void __fastcall Igidisp_LoadBitmap(GraphBitmap *bitmap, const char *name,
                                              int width, int height) {
    char path[260];
    int depth, imageHeight, imageWidth;
    unsigned char *pixels;
    Path_JoinParts(path, g_runLoadingRoot, g_igiDirectory, name,
                   emptyBitmapName, emptyBitmapExtension);
    int error = Bmp_Load(path, &pixels, 0, &imageWidth, &imageHeight, &depth);
    if (error) {
        g_errorFile = retail_source_path_001d1458;
        g_errorLine = 5738;
        Game_Error(0, bmpReadError, error, path);
    }
    if (depth != 8) {
        g_errorFile = retail_source_path_001d1490;
        g_errorLine = 5744;
        Game_Error(4, bmpDepthError, path);
    }
    if (imageWidth != width || imageHeight != height) {
        g_errorFile = retail_source_path_001d14cc;
        g_errorLine = 5750;
        Game_Error(4, bmpSizeError, path, width, height);
    }
    if (!Graph_InitBitmap(bitmap, width, height, pixels)) {
        g_errorFile = retail_source_path_001d1518;
        g_errorLine = 5756;
        Game_Error(3, bmpInitError, path);
    }
}
