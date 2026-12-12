// Retail RVA: 0x25030 (size 47 B)
// Queue symbol: provisional_sub_25030

struct RingQueueEntry {
    unsigned short fields[3];
};

struct RingQueue {
    RingQueueEntry entries[64];
    int capacity;
    int tail;
    int head;
    int count;
};

extern "C" int __fastcall RingQueue_PeekFront(const RingQueue* queue, RingQueueEntry* outEntry) {
    if (queue->count == 0) {
        return 0;
    }
    *outEntry = queue->entries[queue->head];
    return 1;
}
