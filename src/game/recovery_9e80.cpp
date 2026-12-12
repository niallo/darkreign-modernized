/*
 * Retail RVA 0x9e80 (size 54 bytes), queue symbol: provisional_sub_9e80.
 * Registers a pathfinding priority queue and its backing entry array with
 * the savegame block registry.
 */

struct PathPriorityQueue {
    int count;
    int capacity;
    void *entries;
};

extern "C" {
void __fastcall Save_RegisterPriorityQueuePointers(PathPriorityQueue *queue);
void __fastcall Save_RegisterBlock(int flags, void *ptr, int typeId, int size);

void __fastcall Save_RegisterPriorityQueue(PathPriorityQueue *queue) {
    if (queue != 0) {
        Save_RegisterPriorityQueuePointers(queue);
        Save_RegisterBlock(0, queue, 0x19, sizeof(PathPriorityQueue));
        if (queue->entries != 0) {
            Save_RegisterBlock(0, queue->entries, 0x18, (queue->capacity + 1) * 4);
        }
    }
}
}
