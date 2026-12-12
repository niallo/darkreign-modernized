// Standalone behavioral reconstruction for GOG 2.1.0.46 DKREIGN.EXE
// Pathsrch.c routine at RVA 0x7890 ([0x7890, 0x7a92), 514 bytes).
// Struct/field names and function symbol are provisional.

#include "path_search_heap.h"

struct SearchDirection {
    int dx;
    int dy;
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern unsigned char *g_searchDebugGenerations;
extern SearchDirection g_pathSearchDirections[8];
extern const char retail_assert_condition_001c3934[];
extern const char retail_source_path_001c3940[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall PathSearch_HeapSiftDown(SearchHeap *heap, unsigned pos);
}

static inline unsigned searchCellPriority(unsigned coordinate) {
    return g_pathSearchRows[coordinate >> 16][coordinate & 0xffff].priority;
}

extern "C" void __fastcall PathSearch_InvalidateDescendants(SearchHeap *heap, unsigned coordinate) {
    const int x = coordinate & 0xffff;
    const int y = coordinate >> 16;
    const SearchDirection *direction = g_pathSearchDirections;
    unsigned index = 0;
    g_pathSearchRows[y][x].generation = 0;

    for (; direction < g_pathSearchDirections + 8; ++direction, ++index) {
        const int nx = x + direction->dx;
        const int ny = y + direction->dy;
        if (nx <= 0 || nx >= g_mapWidth || ny <= 0 || ny >= g_mapHeight)
            continue;

        const SearchCell *cell = &g_pathSearchRows[ny][nx];
        if (cell->generation != g_searchDebugGenerations[ny])
            continue;

        const unsigned char flags = cell->flags;
        if ((flags & 7) != ((index + 4) & 7))
            continue;

        const unsigned neighbor = nx + (static_cast<unsigned>(ny) << 16);
        if (!(flags & 0x10)) {
            unsigned pos = heap->count;
            if (pos >= 1) {
                const unsigned *entry = heap->positions + pos;
                do {
                    if (*entry == neighbor)
                        break;
                    --entry;
                    --pos;
                } while (pos >= 1);
            }
            if (pos < 1)
                Game_Assert(565, retail_source_path_001c3940, retail_assert_condition_001c3934);

            if (pos == heap->count) {
                --heap->count;
            } else {
                const unsigned oldPriority = searchCellPriority(heap->positions[pos]);
                heap->positions[pos] = heap->positions[heap->count];
                --heap->count;

                const unsigned replacement = heap->positions[pos];
                const unsigned replacementPriority = searchCellPriority(replacement);
                if (oldPriority < replacementPriority) {
                    PathSearch_HeapSiftDown(heap, pos);
                } else if (oldPriority > replacementPriority) {
                    while (pos > 1) {
                        const unsigned parent = pos >> 1;
                        const unsigned parentCoordinate = heap->positions[parent];
                        const unsigned parentPriority = searchCellPriority(parentCoordinate);
                        if (parentPriority <= replacementPriority)
                            break;
                        heap->positions[pos] = parentCoordinate;
                        pos = parent;
                    }
                    heap->positions[pos] = replacement;
                }
            }
        }
        PathSearch_InvalidateDescendants(heap, neighbor);
    }
}
