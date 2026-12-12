#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE (decoded SHA-256
// c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Target RVA: 0x64e30, span [0x64e30, 0x65004) (468 bytes)
// Queue / provisional symbol: provisional_sub_64e30
//
// Clears all items from a PooledList, returning each item to its backing
// PooledListPool free list and releasing any block whose usedCount drops to 0.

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

struct PooledList {
    PooledListPool *pool;
    PooledListHead items;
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

static inline void appendItem(void *item, PooledListHead *list) {
    if (item && list) {
        PooledListNode *node = static_cast<PooledListNode *>(item) - 1;
        if (!list->head) {
            list->head = node;
        }
        if (list->tail) {
            list->tail->next = node;
        }
        node->prev = list->tail;
        node->next = 0;
        list->tail = node;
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

static inline void freePoolItem(PooledListPool *pool, void *item) {
    appendItem(item, &pool->freeList);

    unsigned int blockSize =
        (pool->itemSize + sizeof(PooledListNode)) * pool->itemsPerBlock +
        sizeof(PooledListBlock);
    PooledListBlock *block =
        reinterpret_cast<PooledListBlock *>(pool->blocks.head);
    while (block) {
        if (reinterpret_cast<dr_uptr>(block) <=
                reinterpret_cast<dr_uptr>(item) &&
            reinterpret_cast<dr_uptr>(blockSize +
                                           reinterpret_cast<char *>(block)) >=
                reinterpret_cast<dr_uptr>(item)) {
            break;
        }
        block = reinterpret_cast<PooledListBlock *>(block->link.next);
    }

    if (block) {
        block->usedCount--;
        if (block->usedCount == 0) {
            freeBlock(pool, block);
        }
    }
}

static inline void removeItem(PooledList *list, void *item) {
    if (!list || !item) {
        return;
    }

    PooledListPool *pool = list->pool;
    unlinkItem(item, &list->items);
    freePoolItem(pool, item);
}

extern "C" void __fastcall PooledList_Clear(PooledList *list) {
    if (!list) {
        return;
    }

    while (list->items.head) {
        removeItem(list, list->items.head + 1);
    }
}
