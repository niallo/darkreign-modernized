/*
 * Recovery of 0xcf90 (130 B, [0xcf90, 0xd012))
 * Legacy queue symbol: @provisional_sub_cf90@4
 * Retail source clue: D:\Dev\Projects\DarkReign\Tactics.c (line 264)
 */

#include "graph.h"
#include "retail_strings.h"

typedef GraphBitmap LoadingBarBitmap;

extern "C" {
    extern const char *g_reportFile;
    extern int g_reportLine;
    extern const char retail_source_path_001c55d4[];
    extern const char provisional_loading_progress_format[];
    extern int g_loadingBarStep;
    extern int g_loadingBarSteps;
    extern int g_loadingBarX;
    extern int g_loadingBarY;
    extern int g_loadingBarReady;
    extern LoadingBarBitmap g_loadingBarBitmap;

    void __cdecl Game_Report(int flags, const char *fmt, ...);
    void *__fastcall Graph_GetDrawBitmap(void);
    void __fastcall Graph_BlitBitmap(
        void *drawBitmap,
        int mode,
        int srcX,
        int dstX,
        int dstY,
        LoadingBarBitmap *bitmap,
        int srcY,
        int clipFlag,
        int width,
        int height);
    void __fastcall BackBuffer_Present(void);
}

extern "C" void __fastcall Tactics_ReportLoadingProgress(const char *message) {
    g_reportFile = DR_STR(retail_source_path_001c55d4, "D:\\Dev\\Projects\\DarkReign\\Tactics.c");
    g_reportLine = 264;
    Game_Report(0x1000, DR_STR(provisional_loading_progress_format, "PROGRESS : %s"), message);

    if (g_loadingBarReady != 0) {
        g_loadingBarStep++;
        Graph_BlitBitmap(
            Graph_GetDrawBitmap(),
            0,
            0,
            g_loadingBarX,
            g_loadingBarY,
            &g_loadingBarBitmap,
            0,
            0,
            (g_loadingBarBitmap.width * g_loadingBarStep) / g_loadingBarSteps,
            g_loadingBarBitmap.height);
        BackBuffer_Present();
    }
}
