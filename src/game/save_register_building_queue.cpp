#include "dr_types.h"
// Independently recovered from GOG 2.1.0.46 DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90).
// RVA [0x842e0, 0x843be) (222 B), symbol @Save_RegisterBuildingQueue@4.
// Registers a BUILDING_QUEUE (tag 0x35, 0x54 B), its 5 inline QUEUE_ITEM slots
// (each beginning with a UnitId), and its QUEUENODE / QUEUE_ITEM linked list
// (tags 0x39 and 0x3a, 0x0c B each) for savegame serialization.

#include "save.h"
#include "unit_id.h"

struct QueueItem {
    UnitId unitId;
    unsigned char unknown08[4];
};

struct QueueNode {
    QueueItem *item;
    QueueNode *next;
    QueueNode *prev;
};

struct BuildingQueue {
    unsigned char unknown00[4];
    QueueNode *current;
    unsigned char unknown08[4];
    QueueNode *head;
    QueueNode *tail;
    QueueItem slots[5];
    unsigned char unknown50[4];
};

DR_I386_SIZE_CHECK(QueueItemSizeCheck, sizeof(QueueItem) == 0x0c);
DR_I386_SIZE_CHECK(QueueNodeSizeCheck, sizeof(QueueNode) == 0x0c);
DR_I386_SIZE_CHECK(BuildingQueueSizeCheck, sizeof(BuildingQueue) == 0x54);

extern "C" {
extern unsigned g_saveFlags;
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
}

static inline void registerUnitId(UnitId *ref) {
    if (g_saveFlags & 2) {
        UnitId_IsValid(ref);
    }
    Save_RegisterPointer(&ref->unit, ref->unit, 0x20);
}

extern "C" void __fastcall Save_RegisterBuildingQueue(BuildingQueue *queue) {
    if (!queue) {
        return;
    }

    Save_RegisterPointer(&queue->current, queue->current, 0x39);
    Save_RegisterPointer(&queue->head, queue->head, 0x39);
    Save_RegisterPointer(&queue->tail, queue->tail, 0x39);

    for (int i = 0; i < 5; ++i) {
        registerUnitId(&queue->slots[i].unitId);
    }

    Save_RegisterBlock(0, queue, 0x35, sizeof(BuildingQueue));

    for (QueueNode *node = queue->head; node; node = node->next) {
        Save_RegisterPointer(&node->next, node->next, 0x39);
        Save_RegisterPointer(&node->prev, node->prev, 0x39);
        Save_RegisterPointer(&node->item, node->item, 0x3a);
        Save_RegisterBlock(0, node, 0x39, sizeof(QueueNode));

        QueueItem *item = node->item;
        registerUnitId(&item->unitId);
        Save_RegisterBlock(0, item, 0x3a, sizeof(QueueItem));
    }
}
