/*
 * Retail target: GOG 2.1.0.46 DKREIGN.EXE RVA 0x24fc0 (101 bytes)
 * Queue symbol: provisional_sub_24fc0
 */

#pragma pack(push, 2)
struct RingQueueItem {
    unsigned short field0;
    unsigned short field2;
    unsigned short field4;
};
#pragma pack(pop)

struct RingQueue {
    RingQueueItem items[64];
    int capacity;
    int tail;
    int head;
    int count;
};

extern "C" int __fastcall RingQueue_PopItem(RingQueue *queue, RingQueueItem *outItem) {
    if (queue->count == 0) {
        return 0;
    }

    *outItem = queue->items[queue->head];

    if (queue->capacity - queue->head == 1) {
        queue->head = 0;
    } else {
        queue->head++;
    }

    queue->count--;
    return 1;
}
