// Independently recovered from GOG 2.1.0.46 DKREIGN.EXE, RVA 0x843c0..0x845e7 (551 B).
// Provisional name: Retail routine at 0x843c0 (provisional_sub_843c0).
// Walks a linked list of BUILDING records (tag 0x08, 656 B) and registers each
// building, its APGLLHEADER/APGLLNODE/BUILDID list (+0x278), its BUILDING_QUEUE /
// QUEUENODE / QUEUE_ITEM list (+0x288), and its UNITLISTELEM list (+0x11c) for
// savegame serialization.
#include "building_id.h"
#include "genllist_types.h"
#include "save.h"
#include "unit_id.h"
#include "unitlist_layout.h"

struct UnitListNode {
    UnitId unitId;
    UnitListNode *next;
};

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

struct SaveBuildingRecord {
    unsigned char unknown00[0x118];
    UnitList unitList;
    unsigned char unknown124[0x15c - 0x124];
    SaveBuildingRecord *next;
    unsigned char unknown160[0x278 - 0x160];
    GenList *apList;
    unsigned char unknown27c[0x288 - 0x27c];
    BuildingQueue *queue;
    unsigned char unknown28c[0x290 - 0x28c];
};

extern "C" {
extern unsigned g_saveFlags;
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
void __fastcall SaveGet_RegisterBuilding(SaveBuildingRecord *building);
}

static inline void registerBuildId(BuildId *ref) {
    if (g_saveFlags & 2) {
        if (ref->building != reinterpret_cast<Building *>(-1)) {
            if (!ref->building || ref->id != ref->building->id) {
                ref->id = -1;
                ref->building = 0;
            }
        }
    }
    Save_RegisterPointer(&ref->building, ref->building, 0x08);
}

static inline void registerUnitId(UnitId *ref) {
    if (g_saveFlags & 2)
        UnitId_IsValid(ref);
    Save_RegisterPointer(&ref->unit, ref->unit, 0x20);
}

extern "C" void __fastcall Save_RegisterBuildingList(SaveBuildingRecord *building) {
    while (building) {
        SaveGet_RegisterBuilding(building);

        GenList *apList = building->apList;
        if (apList) {
            Save_RegisterPointer(&apList->head, apList->head, 0x38);
            Save_RegisterPointer(&apList->curr, apList->curr, 0x38);
            Save_RegisterPointer(&apList->tail, apList->tail, 0x38);
            Save_RegisterBlock(0, apList, 0x37, sizeof(GenList));

            for (GenListNode *node = apList->head; node; node = node->next) {
                Save_RegisterPointer(&node->next, node->next, 0x38);
                Save_RegisterPointer(&node->prev, node->prev, 0x38);
                Save_RegisterPointer(&node->data, reinterpret_cast<void *>(node->data), 0x07);
                Save_RegisterBlock(0, node, 0x38, sizeof(GenListNode));

                BuildId *ref = reinterpret_cast<BuildId *>(node->data);
                registerBuildId(ref);
                Save_RegisterBlock(0, ref, 0x07, sizeof(BuildId));
            }
        }

        BuildingQueue *queue = building->queue;
        if (queue) {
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

        for (UnitListNode *elem = building->unitList.head; elem; elem = elem->next) {
            registerUnitId(&elem->unitId);
            Save_RegisterPointer(&elem->next, elem->next, 0x23);
            Save_RegisterBlock(0, elem, 0x23, sizeof(UnitListNode));
        }

        Save_RegisterBlock(0, building, 0x08, sizeof(SaveBuildingRecord));
        building = building->next;
    }
}
