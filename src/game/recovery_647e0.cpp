// Clean-room reconstruction of RVA 0x647e0 ([0x647e0, 0x6498b), 427 bytes)
// Queue symbol: provisional_sub_647e0 (GOG 2.1.0.46 DKREIGN.EXE, decoded build/game.pe)
//
// Unlinks an item from a pooled doubly-linked list, returns its node to the
// owning pool's free list, decrements the containing chunk's active count,
// and frees the chunk when its active count reaches zero.

struct DListNode {
    DListNode *prev;
    DListNode *next;
};

struct DListHeader {
    DListNode *head;
    DListNode *tail;
};

struct PoolChunk {
    DListNode link;
    unsigned int usedCount;
};

struct ItemPool {
    DListHeader chunkList;
    DListHeader freeList;
    unsigned int itemSize;
    unsigned int itemsPerChunk;
};

struct PooledList {
    ItemPool *pool;
    DListHeader items;
};

extern "C" void __fastcall Game_FreeSlot(void **slot);

static inline void DList_Unlink(DListHeader *list, void *item) {
    if (!item) {
        return;
    }
    DListNode *node = (DListNode *)item - 1;
    if (node->next != 0) {
        node->next->prev = node->prev;
    }
    if (node->prev != 0) {
        node->prev->next = node->next;
    }
    if (list->head == node) {
        list->head = node->next;
    }
    if (list->tail == node) {
        list->tail = node->prev;
    }
}

static inline void DList_Append(DListHeader *list, void *item) {
    if (!item || !list) {
        return;
    }
    DListNode *node = (DListNode *)item - 1;
    if (list->head == 0) {
        list->head = node;
    }
    if (list->tail != 0) {
        list->tail->next = node;
    }
    node->prev = list->tail;
    node->next = 0;
    list->tail = node;
}

static inline void ItemPool_FreeChunk(ItemPool *pool, PoolChunk *chunk) {
    if (!pool || !chunk) {
        return;
    }
    if (chunk->usedCount == 0) {
        unsigned int stride = pool->itemSize + sizeof(DListNode);
        char *slot = (char *)chunk + sizeof(PoolChunk);
        DList_Unlink(&pool->freeList, slot + sizeof(DListNode));
        for (unsigned int i = 1; i < pool->itemsPerChunk; ++i) {
            slot += stride;
            DList_Unlink(&pool->freeList, slot + sizeof(DListNode));
        }
    }
    DList_Unlink(&pool->chunkList, (char *)chunk + sizeof(DListNode));
    Game_FreeSlot((void **)&chunk);
}

extern "C" void __fastcall PooledList_FreeItem(PooledList *list, void *item) {
    if (!list || !item) {
        return;
    }
    ItemPool *pool = list->pool;
    DList_Unlink(&list->items, item);
    DList_Append(&pool->freeList, item);

    unsigned int chunkSize =
        (pool->itemSize + sizeof(DListNode)) * pool->itemsPerChunk +
        sizeof(PoolChunk);
    PoolChunk *chunk = (PoolChunk *)pool->chunkList.head;
    while (chunk != 0 &&
           ((unsigned long)chunk > (unsigned long)item ||
            (unsigned long)chunk + chunkSize < (unsigned long)item)) {
        chunk = (PoolChunk *)chunk->link.next;
    }
    if (chunk != 0) {
        chunk->usedCount--;
        if (chunk->usedCount == 0) {
            ItemPool_FreeChunk(pool, chunk);
        }
    }
}
