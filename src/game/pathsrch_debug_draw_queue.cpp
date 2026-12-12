extern "C" unsigned char g_paletteRgb555[0x8000];
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x9fc0,0xa372).
// All new names are descriptive, not recovered original spellings.
#include "graph_draw.h"
#include "retail_strings.h"

// Same six-byte storage as SearchCell in pathsrch_7d90.cpp. Trace searches
// interpret the two bytes of the packed g cost as independent arm flags.
#pragma pack(push, 1)
struct SearchDebugCell {
    unsigned char generation;
    union {
        unsigned short cost;
        struct { unsigned char firstArm; unsigned char secondArm; } trace;
    } payload;
    unsigned short priority;
    unsigned char flags;
};
#pragma pack(pop)
struct SearchDebugHeap { unsigned count; unsigned capacity; unsigned *positions; };
struct SearchDebugPoint { int x; int y; };
struct SearchDebugArrow {
    SearchDebugPoint start;
    SearchDebugPoint tip;
    SearchDebugPoint firstWing;
    SearchDebugPoint secondWing;
};
extern "C" {
extern int g_mapWidth, g_mapHeight;
extern int g_mapViewTileX, g_mapViewTileY;
extern int g_mapViewRemainderX, g_mapViewRemainderY;
extern int g_searchDebugType;
extern SearchDebugHeap *g_searchOpenHeap;
extern SearchDebugCell **g_pathSearchRows;
extern unsigned char *g_searchDebugGenerations;
SearchDebugPoint g_searchDebugOrigin{}, g_searchDebugCurrent{};
SearchDebugArrow g_searchDebugArrows[8] = {
    {{0, 0}, {0, -10}, {-5, -5}, {5, -5}},
    {{0, 0}, {10, -10}, {10, -5}, {5, -10}},
    {{0, 0}, {10, 0}, {5, -5}, {5, 5}},
    {{0, 0}, {10, 10}, {10, 5}, {5, 10}},
    {{0, 0}, {0, 10}, {-5, 5}, {5, 5}},
    {{0, 0}, {-10, 10}, {-10, 5}, {-5, 10}},
    {{0, 0}, {-10, 0}, {-5, -5}, {-5, 5}},
    {{0, 0}, {-10, -10}, {-10, -5}, {-5, -10}}
};
SearchDebugArrow g_searchDebugDefaultArrow = {{0, 10}, {0, 0}, {-5, -5}, {5, -5}};
SearchDebugArrow *g_searchDebugActiveArrow = {};
extern const GraphClipRect *g_graphWorldClip;

extern const char g_searchOpenQueueError[];
int __fastcall SearchViewport_GetColumns();
int __fastcall SearchViewport_GetRows();
int __fastcall PathSearch_CheckOpenHeap(SearchDebugHeap *heap, unsigned index);
void __cdecl Debug_Log(const char *format, ...);
void __fastcall Graph_FillBitmapRect(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *, int, int, int, int, int);
void __fastcall Graph_DrawLine(GraphBitmap *, const GraphClipRect *, GraphDirtyGrid *, int, int, int, int, int);
}
extern "C" void __fastcall PathSearch_DebugDrawQueue() {
    GraphBitmap *bitmap = Graph_GetDrawBitmap();
    int row = 0;
    int pixelRow = 0;
    for (; row < SearchViewport_GetRows(); ++row, pixelRow += 24) {
        int column = 0;
        int pixelColumn = 0;
        for (; column < SearchViewport_GetColumns(); ++column, pixelColumn += 24) {
            int x = g_mapViewTileX + column;
            int y = g_mapViewTileY + row;
            int screenX = pixelColumn - g_mapViewRemainderX;
            int screenY = pixelRow - g_mapViewRemainderY + 32;
            if (x < 0 || x >= g_mapWidth || y < 0 || y >= g_mapHeight)
                continue;
            SearchDebugCell *cell = &g_pathSearchRows[y][x];
            if (cell->generation != g_searchDebugGenerations[y])
                continue;
            int color;
            if (g_searchDebugType == 1) {
                if (cell->payload.trace.firstArm & 32) color = g_paletteRgb555[0x7c00];
                else if (cell->payload.trace.secondArm & 32) color = g_paletteRgb555[0x1f];
                else if ((cell->payload.trace.firstArm & 16) && (cell->payload.trace.secondArm & 16)) color = g_paletteRgb555[0x3c0f];
                else if (cell->payload.trace.firstArm & 16) color = g_paletteRgb555[0x3c00];
                else if (cell->payload.trace.secondArm & 16) color = g_paletteRgb555[0xf];
                else color = g_paletteRgb555[0x7c00];
            } else if (g_searchDebugType == 0 && (cell->flags & 16)) color = g_paletteRgb555[0x3c00];
            else if (x == g_searchDebugCurrent.x && y == g_searchDebugCurrent.y) color = g_paletteRgb555[0x3e0];
            else if (g_searchDebugType == 0 && g_searchOpenHeap->count && g_searchOpenHeap->positions[1] - ((unsigned)y << 16) == (unsigned)x) color = g_paletteRgb555[0x1e0];
            else color = g_paletteRgb555[0xf];
            Graph_FillBitmapRect(bitmap, g_graphWorldClip, 0, screenX, screenY, 24, 24, color);
            if (x == g_searchDebugOrigin.x && y == g_searchDebugOrigin.y)
                continue;
            if (g_searchDebugType == 0) {
                g_searchDebugActiveArrow = &g_searchDebugArrows[cell->flags & 7];
                color = (cell->flags & 8) ? g_paletteRgb555[0x7fff] : g_paletteRgb555[0x3def];
            } else if (!(cell->payload.trace.firstArm & 32) && !(cell->payload.trace.secondArm & 32) && (cell->payload.trace.firstArm & 16)) {
                g_searchDebugActiveArrow = &g_searchDebugArrows[cell->payload.trace.firstArm & 7];
                color = (cell->payload.trace.firstArm & 8) ? g_paletteRgb555[0x7fff] : g_paletteRgb555[0x3def];
            } else if (!(cell->payload.trace.firstArm & 32) && !(cell->payload.trace.secondArm & 32) && (cell->payload.trace.secondArm & 16)) {
                g_searchDebugActiveArrow = &g_searchDebugArrows[cell->payload.trace.secondArm & 7];
                color = (cell->payload.trace.secondArm & 8) ? g_paletteRgb555[0x7fff] : g_paletteRgb555[0x3def];
            } else {
                g_searchDebugActiveArrow = &g_searchDebugDefaultArrow;
                color = g_paletteRgb555[0x7fe0];
            }
            Graph_DrawLine(bitmap, g_graphWorldClip, 0,
                screenX + g_searchDebugActiveArrow->start.x + 12, screenY + g_searchDebugActiveArrow->start.y + 12,
                screenX + g_searchDebugActiveArrow->tip.x + 12, screenY + g_searchDebugActiveArrow->tip.y + 12, color);
            Graph_DrawLine(bitmap, g_graphWorldClip, 0,
                screenX + g_searchDebugActiveArrow->firstWing.x + 12, screenY + g_searchDebugActiveArrow->firstWing.y + 12,
                screenX + g_searchDebugActiveArrow->tip.x + 12, screenY + g_searchDebugActiveArrow->tip.y + 12, color);
            Graph_DrawLine(bitmap, g_graphWorldClip, 0,
                screenX + g_searchDebugActiveArrow->secondWing.x + 12, screenY + g_searchDebugActiveArrow->secondWing.y + 12,
                screenX + g_searchDebugActiveArrow->tip.x + 12, screenY + g_searchDebugActiveArrow->tip.y + 12, color);
        }
    }
    if (!PathSearch_CheckOpenHeap(g_searchOpenHeap, 1))
        Debug_Log(DR_STR(g_searchOpenQueueError, "OPEN queue is buggered"));
}
