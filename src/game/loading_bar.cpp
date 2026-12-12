#include "graph.h"
#include "game_report.h"

extern "C" {
extern int g_loadingBarSteps, g_loadingBarX, g_loadingBarY;
extern int g_loadingBarStep, g_loadingBarReady;
extern GraphBitmap g_loadingBarBitmap;
extern char g_runLoadingRoot[];
char loadingBarExtension[] = "";
char loadingBarNamePart[] = "";
char loadingBarSecondPart[] = "";
char loadingBarReadError[] = "Error loading bitmap [%s] (%d)";
char loadingBarDepthError[] = "Bitmap must be 8 bit [%s]";
char loadingBarMemoryError[] = "Unable to alloc memory for [%s]";
extern char retail_source_path_001c550c[], retail_source_path_001c5550[];
extern char retail_source_path_001c5590[];

void __fastcall Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);
int __fastcall Bmp_Load(const char *, unsigned char **, void *, int *, int *, int *);

void __fastcall Tactics_InitLoadingBar(int steps, int x, int y, const char *name)
{
    char path[260];
    int width, height;
    unsigned char *pixels;
    int depth;
    g_loadingBarSteps = steps;
    g_loadingBarX = x;
    g_loadingBarStep = 0;
    g_loadingBarY = y;
    g_loadingBarReady = 0;
    Path_JoinParts(path, g_runLoadingRoot, name, loadingBarSecondPart,
                   loadingBarNamePart, loadingBarExtension);
    int error = Bmp_Load(path, &pixels, 0, &width, &height, &depth);
    if (error) {
        g_reportFile = retail_source_path_001c550c;
        g_reportLine = 228;
        Game_Report(1, loadingBarReadError, path, error);
        return;
    }
    if (depth != 8) {
        g_reportFile = retail_source_path_001c5550;
        g_reportLine = 235;
        Game_Report(1, loadingBarDepthError, path);
        return;
    }
    if (!Graph_InitBitmap(&g_loadingBarBitmap, width, height, pixels)) {
        g_reportFile = retail_source_path_001c5590;
        g_reportLine = 242;
        Game_Report(1, loadingBarMemoryError, path);
        return;
    }
    g_loadingBarBitmap.externalPixels = 0;
    g_loadingBarReady = 1;
}
}
