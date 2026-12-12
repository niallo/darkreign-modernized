// LP64 override for src/game_state_update_a.cpp (PathSearch_RegisterSaveState).
// In the LP64 port, Pathsrch BSS globals (g_searchDebugType, g_searchOpenHeap,
// g_pathSearchRows, g_pathSearchRowGeneration, g_pathSearchQueues) are emitted
// as separate symbols rather than one contiguous 0x11a9c-byte i386 struct.
#include "path.h"
#include "save.h"
#include "unit_id_handle.h"

#pragma pack(push, 1)
struct SearchCell {
    unsigned char generation;
    unsigned short g;
    unsigned short f;
    unsigned char flags;
};
#pragma pack(pop)

struct PathSearchHeap {
    unsigned count;
    unsigned capacity;
    unsigned *items;
};

struct PathSearchQueue {
    UnitId entries[1000];
    int tail;
    int head;
    int count;
    int searchSteps;
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern int g_searchDebugType;
extern PathSearchHeap *g_searchOpenHeap;
extern SearchCell **g_pathSearchRows;
extern unsigned char *g_searchDebugGenerations;
extern PathSearchQueue g_pathSearchQueues[9];

void __fastcall Save_RegisterPriorityQueuePointers(PathSearchHeap *heap);

void __fastcall PathSearch_RegisterSaveState() {
    for (int queueIndex = 0; queueIndex < 9; ++queueIndex) {
        PathSearchQueue *queue = &g_pathSearchQueues[queueIndex];
        int slot = queue->tail;
        if (slot < 0 || slot >= 1000 || queue->head < 0 || queue->head >= 1000) {
            continue;
        }
        int guard = 0;
        do {
            queue->entries[slot].unit = 0;
            queue->entries[slot].id = 0;
            if (slot == 999) {
                slot = 0;
            } else {
                ++slot;
            }
            if (++guard > 1000) break;
        } while (queue->head != slot);
    }

    PathSearchHeap *heap = g_searchOpenHeap;
    if (heap) {
        Save_RegisterPriorityQueuePointers(heap);
        Save_RegisterBlock(0, heap, 0x19, sizeof(PathSearchHeap));
        if (heap->items) {
            Save_RegisterBlock(0, heap->items, 0x18, (heap->capacity + 1) * sizeof(unsigned));
        }
    }

    if (g_pathSearchRows) {
        Save_RegisterBlock(3, g_pathSearchRows, 0, g_mapHeight * sizeof(SearchCell *));
        if (g_pathSearchRows[0]) {
            Save_RegisterBlock(1, g_pathSearchRows[0], 0, g_mapHeight * g_mapWidth * sizeof(SearchCell));
        }
    }
    if (g_searchDebugGenerations) {
        Save_RegisterBlock(1, g_searchDebugGenerations, 0, g_mapHeight);
    }
}
}
