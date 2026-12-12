#include "dr_types.h"
/*
 * Recovery for GOG 2.1.0.46 DKREIGN.EXE RVA 0x649c0 (40 bytes).
 * Queue symbol: provisional_sub_649c0.
 * Finds the memory pool block whose address range contains the given pointer.
 */

struct MemPoolBlock {
    unsigned int header; /* 0x00 */
    MemPoolBlock* next;  /* 0x04 */
};

struct MemPool {
    MemPoolBlock* firstBlock; /* 0x00 */
    unsigned char pad[0x0c];  /* 0x04..0x0f */
    int itemSize;             /* 0x10 */
    int itemsPerBlock;        /* 0x14 */
};

extern "C" MemPoolBlock* __fastcall MemPool_FindBlockForPointer(MemPool* pool, const void* ptr) {
    MemPoolBlock* block = pool->firstBlock;
    int blockSize = (pool->itemSize + 8) * pool->itemsPerBlock + 12;
    while (block != 0) {
        if ((dr_uptr)block <= (dr_uptr)ptr &&
            (dr_uptr)((char*)block + blockSize) >= (dr_uptr)ptr) {
            return block;
        }
        block = block->next;
    }
    return 0;
}
