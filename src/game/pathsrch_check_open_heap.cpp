// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xa380,0xa4b2).
// All new names are descriptive, not recovered original spellings.

#pragma pack(push, 1)
struct SearchOpenCell {
    unsigned char generation;
    unsigned short cost;
    unsigned short priority;
    unsigned char flags;
};
#pragma pack(pop)

struct SearchOpenHeap {
    unsigned count;
    unsigned capacity;
    unsigned *positions;
};

extern "C" {
extern SearchOpenCell **g_pathSearchRows;
}

static inline unsigned short getCellPriority(unsigned packedPos) {
    return g_pathSearchRows[packedPos >> 16][packedPos & 0xffff].priority;
}

extern "C" int __fastcall PathSearch_CheckOpenHeap(SearchOpenHeap *heap, unsigned index) {
    if (index > heap->count)
        return 1;
    if (index * 2 <= heap->count &&
        getCellPriority(heap->positions[index * 2]) < getCellPriority(heap->positions[index]))
        return 0;
    if (index * 2 + 1 <= heap->count &&
        getCellPriority(heap->positions[index * 2 + 1]) < getCellPriority(heap->positions[index]))
        return 0;
    if (index * 2 <= heap->count && !PathSearch_CheckOpenHeap(heap, index * 2))
        return 0;
    if (index * 2 + 1 <= heap->count && !PathSearch_CheckOpenHeap(heap, index * 2 + 1))
        return 0;
    return 1;
}
