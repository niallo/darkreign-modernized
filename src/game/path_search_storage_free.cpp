#include "player_path.h"
// LP64 override for src/path_search_storage_free.cpp (provisional_sub_6f50).
// Clears g_pathSearchTraceState.revPath at its LP64 offset (+96) instead of the
// i386 data-alias retail_360f60 (+88).
#include "path.h"
#include <stddef.h>

struct TraceArmShutdown {
    unsigned char active;
    unsigned char pad01[3];
    int dir;
    int x;
    int y;
    int steps;
};

struct TraceStateShutdown {
    void *effects;
    int startX;
    int startY;
    int destX;
    int destY;
    TraceArmShutdown arms[2];
    int hitX;
    int hitY;
    unsigned minX;
    unsigned minY;
    unsigned maxX;
    unsigned maxY;
    int unknown54;
    Path revPath;
};

#ifdef DR_PORT_LP64
static_assert(offsetof(TraceStateShutdown, revPath) == 96, "LP64 TraceState::revPath");
#endif

extern "C" {
void __fastcall Game_FreeSlot(void *slot);
void __cdecl Game_Report(int category, const char *format, ...);
extern void *g_searchOpenHeap;
extern void *g_pathSearchRows;
extern void *g_searchDebugGenerations;
extern int pathGMax, pathGMin, pathFMax, pathFMin;
extern char retail_1c3798[], pathStatsFormat[];
extern TraceStateShutdown g_pathSearchTraceState;
extern const char *g_reportFile;
extern int g_reportLine;

void __fastcall provisional_sub_6f50()
{
    PlayerPath::reset();
    if (g_searchOpenHeap) {
        void *first = g_searchOpenHeap;
        Game_FreeSlot((char *)first + 8);
        Game_FreeSlot(&first);
    }
    if (g_pathSearchRows) {
        Game_FreeSlot(g_pathSearchRows);
        Game_FreeSlot(&g_pathSearchRows);
        g_pathSearchRows = 0;
    }
    if (g_searchDebugGenerations) {
        Game_FreeSlot(&g_searchDebugGenerations);
        g_searchDebugGenerations = 0;
    }
    g_reportFile = retail_1c3798;
    g_reportLine = 120;
    Game_Report(64, pathStatsFormat, pathGMin, pathGMax,
                pathFMin, pathFMax);
    Path_Clear(&g_pathSearchTraceState.revPath);
}
}
