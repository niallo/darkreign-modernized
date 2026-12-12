// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x7750, 0x788e) (318 bytes).
// Provenance: queue row provisional_sub_7750 / provisional_PathPQPush_7750.
// Semantic names describe recovered Pathsrch.c open-set min-heap insertion
// behavior, not proven original identifiers.

#include "path_search_heap.h"
#include "unit.h"
#include "retail_strings.h"

extern "C" void __cdecl Debug_Log(const char *format, ...);

static inline unsigned PathSearch_CellPriority(unsigned coordinate) {
    return g_pathSearchRows[coordinate >> 16][coordinate & 0xffff].priority;
}

extern "C" int __fastcall PathSearch_Push(struct SearchHeap *heap, unsigned coordinate) {
    const unsigned priority = PathSearch_CellPriority(coordinate);
    if (heap->capacity > heap->count) {
        ++heap->count;
    } else {
        const unsigned displaced = heap->positions[heap->count];
        if (PathSearch_CellPriority(displaced) <= priority)
            return 0;
        --heap->count;
        if (Debug_IsFlagEnabled(0x40)) {
            Debug_Log(
                DR_STR(g_pathSearchClobberMessage, "PQ_Put Clobbering for unit %d (team %d)"),
                g_activeSearchUnit->id,
                g_activeSearchUnit->teamIndex);
        }
        PathSearch_InvalidateDescendants(heap, displaced);
        ++heap->count;
    }

    heap->positions[heap->count] = coordinate;
    unsigned position = heap->count;
    const unsigned inserted = heap->positions[position];
    const unsigned insertedPriority = PathSearch_CellPriority(inserted);
    while (position > 1) {
        const unsigned parent = position >> 1;
        const unsigned parentCoordinate = heap->positions[parent];
        if (PathSearch_CellPriority(parentCoordinate) <= insertedPriority)
            break;
        heap->positions[position] = parentCoordinate;
        position = parent;
    }
    heap->positions[position] = inserted;
    return 1;
}
