/*
 * Retail RVA: 0x85c80 (50 bytes)
 * Provisional queue symbol: provisional_sub_85c80
 * Peeks the head 28-byte entry from a 64-entry ring buffer if count != 0.
 */

struct RingQueueEntry {
    int words[7];
};

struct RingQueue {
    RingQueueEntry entries[64];
    int reserved700[2];
    int head;
    int count;
};

extern "C" int __fastcall Queue_PeekHead(RingQueue *queue, RingQueueEntry *outEntry) {
    if (queue->count == 0) {
        return 0;
    }
    *outEntry = queue->entries[queue->head];
    return 1;
}
