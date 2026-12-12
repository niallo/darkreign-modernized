// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA 0x5670, 411 retail bytes.
// Queue placeholder: @provisional_sub_5670@0; retail diagnostic names Path_Shutdown() in Path.c.
#include "path.h"
#include "retail_strings.h"
#include <string.h>

extern "C" {
extern int g_pathInitialized;
extern const char *g_reportFile;
extern int g_reportLine;
extern PathNode *g_freePathNodes;
extern unsigned g_pathPeakNodes;
extern unsigned g_allocatedPathNodeCount;
extern int g_freePathNodeCount;

extern const char g_pathShutdownNotInitFile[];
extern const char g_pathShutdownNotInitMsg[];
extern const char g_pathShutdownHeaderFile[];
extern const char g_pathShutdownHeaderMsg[];
extern const char g_pathShutdownTotalNodesFile[];
extern const char g_pathShutdownTotalNodesFmt[];
extern const char g_pathShutdownMaxUsedFile[];
extern const char g_pathShutdownMaxUsedFmt[];
extern const char g_pathShutdownLeakWarnFile[];
extern const char g_pathShutdownLeakWarnMsg[];
extern const char g_pathShutdownLeakDetailFile[];
extern const char g_pathShutdownLeakDetailFmt[];

void __cdecl Game_Report(unsigned category, const char *format, ...);
void __fastcall Game_FreeSlot(void *slot);

static inline PathNode *popFreePathNode(void) {
    PathNode *node = g_freePathNodes;
    g_freePathNodes = node->previous;
    memset(node, 0, sizeof(PathNode));
    --g_freePathNodeCount;
    return node;
}

void __fastcall Path_Shutdown(void) {
    if (!g_pathInitialized) {
        g_reportFile = DR_STR(g_pathShutdownNotInitFile, "D:\\Dev\\Projects\\DarkReign\\Path.c");
        g_reportLine = 141;
        Game_Report(2, DR_STR(g_pathShutdownNotInitMsg, "Path_Shutdown() called? Path system is not initilised!"));
        return;
    }

    g_reportFile = DR_STR(g_pathShutdownHeaderFile, "D:\\Dev\\Projects\\DarkReign\\Path.c");
    g_reportLine = 148;
    Game_Report(128, DR_STR(g_pathShutdownHeaderMsg, "Path System:"));

    g_reportFile = DR_STR(g_pathShutdownTotalNodesFile, "D:\\Dev\\Projects\\DarkReign\\Path.c");
    g_reportLine = 149;
    Game_Report(
        128,
        DR_STR(g_pathShutdownTotalNodesFmt, "- Total Nodes Allocated : %u (%u bytes)"),
        g_allocatedPathNodeCount,
        g_allocatedPathNodeCount * sizeof(PathNode));

    g_reportFile = DR_STR(g_pathShutdownMaxUsedFile, "D:\\Dev\\Projects\\DarkReign\\Path.c");
    g_reportLine = 150;
    Game_Report(
        128,
        DR_STR(g_pathShutdownMaxUsedFmt, "- Max Size Used         : %u (%u bytes)"),
        g_pathPeakNodes,
        g_pathPeakNodes * sizeof(PathNode));

    if (g_freePathNodeCount != (int)g_allocatedPathNodeCount) {
        g_reportFile = DR_STR(g_pathShutdownLeakWarnFile, "D:\\Dev\\Projects\\DarkReign\\Path.c");
        g_reportLine = 155;
        Game_Report(1, DR_STR(g_pathShutdownLeakWarnMsg, "Not all path nodes were accounted for!"));

        g_reportFile = DR_STR(g_pathShutdownLeakDetailFile, "D:\\Dev\\Projects\\DarkReign\\Path.c");
        g_reportLine = 156;
        Game_Report(
            1,
            DR_STR(g_pathShutdownLeakDetailFmt, "Total = %u  Dead = %u  Remaining = %d"),
            g_allocatedPathNodeCount,
            g_freePathNodeCount,
            (int)(g_allocatedPathNodeCount - g_freePathNodeCount));
    }

    while (g_freePathNodes) {
        PathNode *node = popFreePathNode();
        Game_FreeSlot(&node);
        --g_allocatedPathNodeCount;
    }

    g_pathInitialized = 0;
}
}
