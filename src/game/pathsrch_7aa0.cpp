// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE
// RVA [0x7aa0, 0x7b72) (210 bytes), Pathsrch.c binary min-heap sift-down
// (formerly queue symbol @provisional_sub_7aa0@8).

#pragma pack(push, 1)
struct SearchCell {
    unsigned char generation;
    unsigned short g;
    unsigned short f;
    unsigned char flags;
};
#pragma pack(pop)

struct PathPQ {
    unsigned size;
    unsigned maxSize;
    unsigned *items;
};

extern "C" {
extern SearchCell **g_pathSearchRows;

void __fastcall PathSearch_HeapSiftDown(PathPQ *pq, unsigned pos);
}

extern "C" void __fastcall PathSearch_HeapSiftDown(PathPQ *pq, unsigned pos) {
    unsigned item = pq->items[pos];
    unsigned itemF = g_pathSearchRows[item >> 16][item & 0xffffu].f;
    unsigned child = pos * 2;

    while (child <= pq->size) {
        unsigned childItem = pq->items[child];
        unsigned childF = g_pathSearchRows[childItem >> 16][childItem & 0xffffu].f;
        if (child < pq->size) {
            unsigned rightItem = pq->items[child + 1];
            unsigned rightF = g_pathSearchRows[rightItem >> 16][rightItem & 0xffffu].f;
            if (rightF < childF) {
                ++child;
                childF = rightF;
            }
        }

        if (itemF < childF)
            break;

        pq->items[pos] = pq->items[child];
        pos = child;
        child *= 2;
    }

    pq->items[pos] = item;
}
