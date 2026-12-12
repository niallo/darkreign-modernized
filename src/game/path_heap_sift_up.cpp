// GOG 2.1.0.46 decoded DKREIGN.EXE RVA 0x5f9d0 (extent [0x5f9d0, 0x5fa69), 153 bytes).
// Queue placeholder: provisional_sub_5f9d0.
// Sifts an entry up in a 1-indexed binary min-heap of 12-byte nodes ordered by unsigned key.

struct PathHeapEntry {
    unsigned int key;
    int valueA;
    int valueB;
};

struct PathHeap {
    int count;
    int capacity;
    PathHeapEntry *entries;
};

extern "C" void __fastcall PathHeap_SiftUp(PathHeap *heap, int index)
{
    PathHeapEntry entry = heap->entries[index];
    while (heap->entries[index / 2].key > entry.key) {
        heap->entries[index] = heap->entries[index / 2];
        index = index / 2;
    }
    heap->entries[index] = entry;
}
