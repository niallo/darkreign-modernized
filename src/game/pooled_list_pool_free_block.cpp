// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE (decoded SHA-256
// c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Target RVA: 0x64d30, span [0x64d30, 0x64e2c) (252 bytes)
// Queue / provisional symbol: provisional_sub_64d30
//
// Frees a block belonging to a PooledListPool: if the block has no active
// items (usedCount == 0), unlinks all of its slots from the pool's free list,
// then unlinks the block from the pool's block list and releases it via
// Game_FreeSlot.

struct PooledListNode {
    PooledListNode *prev;
    PooledListNode *next;
};

struct PooledListHead {
    PooledListNode *head;
    PooledListNode *tail;
};

struct PooledListBlock {
    PooledListNode link;
    unsigned int usedCount;
};

struct PooledListPool {
    PooledListHead blocks;
    PooledListHead freeList;
    unsigned int itemSize;
    unsigned int itemsPerBlock;
};

extern "C" {
void __fastcall Game_FreeSlot(void *slot); // RVA 0x262e0 (@Game_FreeSlot@4)
}

static inline void unlinkItem(void *item, PooledListHead *list) {
    if (item) {
        PooledListNode *node = static_cast<PooledListNode *>(item) - 1;
        if (node->next) {
            node->next->prev = node->prev;
        }
        if (node->prev) {
            node->prev->next = node->next;
        }
        if (list->head == node) {
            list->head = node->next;
        }
        if (list->tail == node) {
            list->tail = node->prev;
        }
    }
}

extern "C" void __fastcall PooledListPool_FreeBlock(
    PooledListPool *pool, PooledListBlock *block) {
    if (!pool || !block) {
        return;
    }

    if (block->usedCount == 0) {
        unsigned int slotStride = pool->itemSize + sizeof(PooledListNode);
        char *slot = reinterpret_cast<char *>(block) + sizeof(PooledListBlock);
        unlinkItem(slot + sizeof(PooledListNode), &pool->freeList);

        for (unsigned int i = 1; i < pool->itemsPerBlock; ++i) {
            slot += slotStride;
            unlinkItem(slot + sizeof(PooledListNode), &pool->freeList);
        }
    }

    unlinkItem(&block->usedCount, &pool->blocks);
    Game_FreeSlot(&block);
}
