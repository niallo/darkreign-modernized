#include "path.h"

extern "C" {
PathNode *g_freePathNodes;
int g_freePathNodeCount;
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_pathTailCondition[] = "p->tail";
extern const char g_pathTailFile[] = "D:\\Dev\\Projects\\DarkReign\\Path.c";
}

extern "C" void __fastcall Path_Init(Path *path) {
    path->head = 0;
    path->tail = 0;
    path->count = 0;
}

static inline void recyclePathTail(Path *path) {
    if (!path->tail)
        Game_Assert(81, g_pathTailFile, g_pathTailCondition);
    PathNode *node = path->tail;
    path->tail = node->next;
    if (node == path->head)
        path->head = 0;
    if (path->tail)
        path->tail->previous = 0;
    node->previous = g_freePathNodes;
    g_freePathNodes = node;
    ++g_freePathNodeCount;
}

extern "C" void __fastcall Path_Clear(Path *path) {
    while (path->tail)
        recyclePathTail(path);
    path->count = 0;
}

// Compile the candidate in the same TU as the recovered Path.c tail helper.

struct PathWithEnd : Path {
    int x, y;
};

struct PathDelta {
    signed char x : 2;
    signed char y : 2;
};

extern "C" {
extern int g_mapWidth, g_mapHeight;
extern const char pathXPositive[], pathXPositiveFile[];
extern const char pathYPositive[], pathYPositiveFile[];
extern const char pathXInBounds[], pathXInBoundsFile[];
extern const char pathYInBounds[], pathYInBoundsFile[];

int __fastcall provisional_sub_5d40(PathWithEnd *path, int *x, int *y) {
    if (path->count) {
        unsigned index = --path->count & 31;
        *x = path->x;
        *y = path->y;
        path->x -= reinterpret_cast<const PathDelta *>(path->tail->unknown08)[index].x;
        path->y -= reinterpret_cast<const PathDelta *>(path->tail->unknown08)[index].y;
        if (!index)
            recyclePathTail(path);
        if (*x <= 0)
            Game_Assert(308, pathXPositiveFile, pathXPositive);
        if (*y <= 0)
            Game_Assert(309, pathYPositiveFile, pathYPositive);
        if (*x >= g_mapWidth)
            Game_Assert(310, pathXInBoundsFile, pathXInBounds);
        if (*y >= g_mapHeight)
            Game_Assert(311, pathYInBoundsFile, pathYInBounds);
        return 1;
    }
    return 0;
}
}

extern "C" unsigned __fastcall Path_GetLength(const Path *path) {
    return path->count;
}
