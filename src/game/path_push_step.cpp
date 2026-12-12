// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA 0x5890, 503 retail bytes.
// Independent behavioral reconstruction; original extended Path type is unknown.
#include "path.h"
#include <string.h>
struct PathWithEnd : Path { int x, y; };
extern "C" {
extern PathNode *g_freePathNodes;
extern int g_freePathNodeCount;
extern unsigned g_pathPeakNodes, g_allocatedPathNodeCount;
extern int g_mapWidth, g_mapHeight;
extern const char g_pathPushMinXCondition[], g_pathPushMinXFile[];
extern const char g_pathPushMinYCondition[], g_pathPushMinYFile[];
extern const char g_pathPushMaxXCondition[], g_pathPushMaxXFile[];
extern const char g_pathPushMaxYCondition[], g_pathPushMaxYFile[];
extern const char g_pathPushDeltaFile[], g_pathPushDeltaFmt[];
extern const char g_pathAllocCondition[], g_pathAllocFile[];
extern const char *g_reportFile;
extern int g_reportLine;
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void *__fastcall Game_Allocate(unsigned bytes);
void __cdecl Game_Report(int category, const char *format, ...);
int __fastcall Path_PushStep(Path *path, int x, int y) {
    if (x <= 0) Game_Assert(187, g_pathPushMinXFile, g_pathPushMinXCondition);
    if (y <= 0) Game_Assert(188, g_pathPushMinYFile, g_pathPushMinYCondition);
    if (x >= g_mapWidth) Game_Assert(189, g_pathPushMaxXFile, g_pathPushMaxXCondition);
    if (y >= g_mapHeight) Game_Assert(190, g_pathPushMaxYFile, g_pathPushMaxYCondition);
    unsigned count = path->count;
    unsigned index = count & 31;
    int dx = 0, dy = 0;
    if (count) {
        // Retail wraps 32-bit subtraction; pinned VC4.2 converts this result
        // to signed two's-complement before the signed range checks below.
        dx = (int)((unsigned)x - (unsigned)static_cast<PathWithEnd *>(path)->x);
        dy = (int)((unsigned)y - (unsigned)static_cast<PathWithEnd *>(path)->y);
    }
    if (dx < -1 || dx > 1 || dy < -1 || dy > 1 || (!dx && !dy && count)) {
        g_reportFile = g_pathPushDeltaFile;
        g_reportLine = 210;
        Game_Report(2, g_pathPushDeltaFmt, dx, dy);
    }
    if (!index) {
        PathNode *node;
        if (g_freePathNodes) {
            node = g_freePathNodes;
            g_freePathNodes = node->previous;
            memset(node, 0, sizeof(PathNode));
            --g_freePathNodeCount;
        } else {
            node = (PathNode *)Game_Allocate(sizeof(PathNode));
            if (!node) Game_Assert(45, g_pathAllocFile, g_pathAllocCondition);
            memset(node, 0, sizeof(PathNode));
            ++g_allocatedPathNodeCount;
        }
        node->previous = 0;
        node->next = path->tail;
        if (path->tail) path->tail->previous = node;
        if (!path->head) path->head = node;
        path->tail = node;
        unsigned nodes = (path->count >> 5) + 1;
        if (g_pathPeakNodes < nodes) g_pathPeakNodes = nodes;
    }
    // Two byte read/modify/write operations, preserving the upper nibble.
    // Reload tail for the Y operation as retail does (alias-sensitive).
    path->tail->unknown08[index] = (unsigned char)
        ((path->tail->unknown08[index] & ~3) | ((unsigned)dx & 3));
    path->tail->unknown08[index] = (unsigned char)
        ((path->tail->unknown08[index] & ~12) | (((unsigned)dy << 2) & 12));
    count = path->count + 1;
    static_cast<PathWithEnd *>(path)->x = x;
    static_cast<PathWithEnd *>(path)->y = y;
    path->count = count;
    return 1;
}
}
