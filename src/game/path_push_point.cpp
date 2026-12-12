// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA [0x5a90, 0x5d32) (674 bytes).
// Provisional semantic name: Path_PushPoint (Path.c routine at 0x5a90).
// Path base layout comes from include/path.h; extended endpoint fields and
// 2-bit delta packing are local provisional views matching retail accesses
// and adjacent Path.c routines (src/path.cpp).
#include "path.h"
#include "retail_strings.h"
#include <string.h>

struct PathWithEnd : Path {
    int x;
    int y;
};

struct PathDelta {
    signed char x : 2;
    signed char y : 2;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void *__fastcall Game_Allocate(unsigned size);
int __fastcall provisional_sub_5d40(PathWithEnd *path, int *x, int *y);
void __cdecl Game_Report(int level, const char *fmt, ...);

extern int g_mapWidth;
extern int g_mapHeight;
extern PathNode *g_freePathNodes;
extern int g_freePathNodeCount;
extern int g_allocatedPathNodeCount;
extern unsigned g_pathPeakNodes;
extern const char g_pathAllocCondition[];
extern const char g_pathAllocFile[];
extern const char *g_reportFile;
extern int g_reportLine;

// Unbound retail string literals (pending binding review; the 5 Path.c file
// paths have undecorated retail_source_path_001c34* entries in
// config/bindings.json but no COFF-decorated C external bindings yet):
extern const char g_pathPushXPositiveCond[];   // 0x1c3408: "x > 0"
extern const char g_pathPushXPositiveFile[];   // 0x1c3410: "D:\\Dev\\Projects\\DarkReign\\Path.c"
extern const char g_pathPushYPositiveCond[];   // 0x1c3434: "y > 0"
extern const char g_pathPushYPositiveFile[];   // 0x1c343c: "D:\\Dev\\Projects\\DarkReign\\Path.c"
extern const char g_pathPushXInBoundsCond[];   // 0x1c3460: "x < mapsizex"
extern const char g_pathPushXInBoundsFile[];   // 0x1c3470: "D:\\Dev\\Projects\\DarkReign\\Path.c"
extern const char g_pathPushYInBoundsCond[];   // 0x1c3494: "y < mapsizey"
extern const char g_pathPushYInBoundsFile[];   // 0x1c34a4: "D:\\Dev\\Projects\\DarkReign\\Path.c"
extern const char g_pathPushDeltaRangeFile[];  // 0x1c34c8: "D:\\Dev\\Projects\\DarkReign\\Path.c"
extern const char g_pathPushDeltaRangeFmt[];   // 0x1c34ec: "Path x/y pushed not in range \xf11 (dx=%d dy=%d)"
}

static inline int getPreviousPathPosition(PathWithEnd *path, unsigned steps, int *x, int *y) {
    if (path->count <= steps)
        return 0;
    unsigned index = (path->count - 1) & 31;
    PathNode *node = path->tail;
    while (steps) {
        *x -= reinterpret_cast<PathDelta *>(node->unknown08)[index].x;
        *y -= reinterpret_cast<PathDelta *>(node->unknown08)[index].y;
        if (!index) {
            node = node->next;
            index = 32;
        }
        --index;
        --steps;
    }
    return 1;
}

static inline PathNode *allocatePathNode() {
    PathNode *node;
    if (g_freePathNodes) {
        node = g_freePathNodes;
        g_freePathNodes = node->previous;
        memset(node, 0, sizeof(*node));
        --g_freePathNodeCount;
    } else {
        node = (PathNode *)Game_Allocate(sizeof(*node));
        if (!node)
            DR_ASSERT_AT(45, g_pathAllocFile, g_pathAllocCondition, "n");
        memset(node, 0, sizeof(*node));
        ++g_allocatedPathNodeCount;
    }
    return node;
}

extern "C" int __fastcall Path_PushPoint(PathWithEnd *path, int x, int y) {
    if (x <= 0)
        DR_ASSERT_FILE_AT(233, g_pathPushXPositiveFile, "D:\\Dev\\Projects\\DarkReign\\Path.c", g_pathPushXPositiveCond, "x > 0");
    if (y <= 0)
        DR_ASSERT_FILE_AT(234, g_pathPushYPositiveFile, "D:\\Dev\\Projects\\DarkReign\\Path.c", g_pathPushYPositiveCond, "y > 0");
    if (x >= g_mapWidth)
        DR_ASSERT_FILE_AT(235, g_pathPushXInBoundsFile, "D:\\Dev\\Projects\\DarkReign\\Path.c", g_pathPushXInBoundsCond, "x < mapsizex");
    if (y >= g_mapHeight)
        DR_ASSERT_FILE_AT(236, g_pathPushYInBoundsFile, "D:\\Dev\\Projects\\DarkReign\\Path.c", g_pathPushYInBoundsCond, "y < mapsizey");

    int oldX = path->x;
    int oldY = path->y;
    unsigned index = path->count & 31;
    int dx;
    int dy;

    if (path->count) {
        dx = x - oldX;
        dy = y - oldY;
        if (getPreviousPathPosition(path, 1, &oldX, &oldY)) {
            oldX = x - oldX;
            oldY = y - oldY;
            if (oldX >= -1 && oldX <= 1 && oldY >= -1 && oldY <= 1) {
                dx = oldX;
                dy = oldY;
                provisional_sub_5d40(path, &oldX, &oldY);
                index = path->count & 31;
            }
        }
    } else {
        dx = 0;
        dy = 0;
    }

    if (dx < -1 || dx > 1 || dy < -1 || dy > 1 || (!dx && !dy && path->count)) {
        g_reportFile = DR_STR(g_pathPushDeltaRangeFile, "D:\\Dev\\Projects\\DarkReign\\Path.c");
        g_reportLine = 272;
        Game_Report(2, DR_STR(g_pathPushDeltaRangeFmt, "Path x/y pushed not in range \xf1" "1 (dx=%d dy=%d)"), dx, dy);
    }

    if (!index) {
        PathNode *node = allocatePathNode();
        node->previous = 0;
        node->next = path->tail;
        if (path->tail)
            path->tail->previous = node;
        if (!path->head)
            path->head = node;
        path->tail = node;
        unsigned nodeCount = (path->count >> 5) + 1;
        if (g_pathPeakNodes < nodeCount)
            g_pathPeakNodes = nodeCount;
    }

    reinterpret_cast<PathDelta *>(path->tail->unknown08)[index].x = dx;
    reinterpret_cast<PathDelta *>(path->tail->unknown08)[index].y = dy;
    path->x = x;
    path->y = y;
    ++path->count;
    return 1;
}
