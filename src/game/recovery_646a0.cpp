// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE (decoded SHA-256
// c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Target RVA: 0x646a0, span [0x646a0, 0x647c1) (289 bytes)
// Queue / provisional symbol: provisional_sub_646a0
//
// Destroys a PooledListPool by freeing every allocated block (unlinking free
// list slots for unused blocks and releasing each block via Game_FreeSlot) and
// zeroing the pool header.

#include <string.h>

#pragma intrinsic(memset)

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

static inline void freeBlock(PooledListPool *pool, PooledListBlock *block) {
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

extern "C" void __fastcall PooledListPool_Destroy(PooledListPool *pool) {
    if (!pool) {
        return;
    }

    while (pool->blocks.head) {
        freeBlock(pool, reinterpret_cast<PooledListBlock *>(pool->blocks.head));
    }

    memset(pool, 0, sizeof(PooledListPool));
}
