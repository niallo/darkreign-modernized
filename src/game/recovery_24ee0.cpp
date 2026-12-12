// Retail RVA: 0x24ee0 (size 22 B)
// Queue symbol: provisional_sub_24ee0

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

extern "C" int __fastcall RingQueue_IsFull(const RingQueue* queue) {
    return queue->count == queue->capacity;
}
