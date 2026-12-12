#include "game_report.h"

extern "C" {
extern unsigned g_savePointerPageBytes;
extern int g_savePointerCount;
extern int g_savePointerPageCount;
extern unsigned g_savePointerPointCollisions;

extern const char saveptr_file_110[];
extern const char saveptr_memory_format[];
extern const char saveptr_file_112[];
extern const char saveptr_collisions_format[];
}

extern "C" void __fastcall SavePtr_Report() {
    g_reportFile = saveptr_file_110;
    g_reportLine = 110;
    Game_Report(128,
                saveptr_memory_format,
                g_savePointerCount,
                g_savePointerPageCount,
                g_savePointerPageBytes);
    if (g_savePointerPointCollisions != 0) {
        g_reportFile = saveptr_file_112;
        g_reportLine = 112;
        Game_Report(1, saveptr_collisions_format, g_savePointerPointCollisions);
    }
}
