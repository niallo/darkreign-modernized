// GOG 2.1.0.46 DKREIGN.EXE, decoded image c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// RVA [0x64a70, 0x64b40) (208 B); queue provisional_sub_64a70; existing @Pool_Grow@4.
// Layout corroborated by PoolList_Alloc and PooledListPool_FreeBlock.
#include <string.h>

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
}

struct PoolNode {
    PoolNode *prev;
    PoolNode *next;
};

struct PoolListLinks {
    PoolNode *head;
    PoolNode *tail;
};

struct Pool {
    PoolListLinks chunks;
    PoolListLinks freeList;
    unsigned itemSize;
    unsigned itemsPerChunk;
};

static inline void PoolListLinks_Append(PoolListLinks *links, void *payload)
{
    if (payload && links) {
        PoolNode *node = (PoolNode *)((char *)payload - 8);
        if (!links->head) {
            links->head = node;
        }
        if (links->tail) {
            links->tail->next = node;
        }
        node->prev = links->tail;
        node->next = 0;
        links->tail = node;
    }
}

extern "C" void __fastcall Pool_Grow(Pool *pool)
{
    unsigned stride = pool->itemSize + 8;
    unsigned size = stride * pool->itemsPerChunk + 12;
    char *chunk = (char *)Game_Allocate(size);
    if (chunk) {
        memset(chunk, 0, size);
        PoolListLinks_Append(&pool->chunks, chunk + 8);
        PoolNode *node = (PoolNode *)(chunk + 12);
        PoolListLinks_Append(&pool->freeList, (char *)node + 8);
        for (unsigned index = 1; index < pool->itemsPerChunk; ++index) {
            PoolNode *next = (PoolNode *)((char *)node + stride);
            node->next = next;
            next->prev = node;
            node = node->next;
        }
        node->next = 0;
        pool->freeList.tail = node;
    }
}
