#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE .text RVA 0x645a0 (197 B).
// Queue symbol: provisional_sub_645a0.

#include <stddef.h>

struct PoolNode {
    PoolNode* prev;
    PoolNode* next;
};

struct PoolListLinks {
    PoolNode* head;
    PoolNode* tail;
};

struct PoolChunk {
    PoolChunk* prev;
    PoolChunk* next;
    int usedCount;
};

struct Pool {
    PoolListLinks chunks;
    PoolListLinks freeList;
    int itemSize;
    int itemsPerChunk;
};

struct PoolList {
    Pool* pool;
    PoolListLinks activeList;
};

extern "C" void __fastcall Pool_Grow(Pool* pool);

static inline void PoolListLinks_Remove(PoolListLinks* links, void* payload) {
    if (!payload) {
        return;
    }
    PoolNode* node = (PoolNode*)((char*)payload - sizeof(PoolNode));
    if (node->next) {
        node->next->prev = node->prev;
    }
    if (node->prev) {
        node->prev->next = node->next;
    }
    if (links->head == node) {
        links->head = node->next;
    }
    if (links->tail == node) {
        links->tail = node->prev;
    }
}

static inline void PoolListLinks_Append(PoolListLinks* links, void* payload) {
    if (!payload || !links) {
        return;
    }
    PoolNode* node = (PoolNode*)((char*)payload - sizeof(PoolNode));
    if (!links->head) {
        links->head = node;
    }
    if (links->tail) {
        links->tail->next = node;
    }
    node->prev = links->tail;
    node->next = NULL;
    links->tail = node;
}

extern "C" void* __fastcall PoolList_Alloc(PoolList* list) {
    PoolNode* node = NULL;
    if (!list) {
        return NULL;
    }
    Pool* pool = list->pool;
    if (!pool->freeList.head) {
        Pool_Grow(pool);
    }
    if (pool->freeList.head) {
        node = pool->freeList.head;

        unsigned int chunkSize = (unsigned int)((pool->itemSize + 8) * pool->itemsPerChunk + 12);
        PoolChunk* chunk = (PoolChunk*)pool->chunks.head;
        while (chunk) {
            if ((dr_uptr)node >= (dr_uptr)chunk &&
                (dr_uptr)node <= (dr_uptr)chunk + chunkSize) {
                break;
            }
            chunk = chunk->next;
        }
        if (chunk) {
            chunk->usedCount++;
        }

        PoolListLinks_Remove(&pool->freeList, (char*)node + sizeof(PoolNode));
        PoolListLinks_Append(&list->activeList, (char*)node + sizeof(PoolNode));
        node = (PoolNode*)((char*)node + sizeof(PoolNode));
    }
    return node;
}
