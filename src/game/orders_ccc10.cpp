// LP64 override for src/orders_ccc10.cpp (Build_AddUnitToQueue, RVA 0xccc10).
// Uses LP64 container BuildId (+40) and ServiceSelfOrder::state (+144) offsets.

#include "building_id.h"
#include "unit.h"
#include "unit_id.h"
#include "linklist.h"

enum { UNIT_QUEUE_SIZE = 5 };

struct BuildingQueueEntry {
    UnitId uid;
    int savedOrder;
};

struct BuildingUnitQueue {
    LinkList unit_cluster;
    BuildingQueueEntry unit_queue[UNIT_QUEUE_SIZE];
    int unit_queue_size;
};

extern "C" {
void __fastcall Build_UpdateUnitQueue(Building *building, SquadMember *unit);
void __fastcall provisional_sub_64070(BuildId *ref, Building *building);
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Build_GetQueueSlotPosition(Building *building, int slotIndex, int *outX, int *outY);
unsigned __fastcall PathRequest_NextId();
void __fastcall Unit_RequestMove(SquadMember *unit, int x, int y, unsigned requestId);
}

static inline BuildId *Unit_OrderBuilding(SquadMember *unit) {
    // LP64 SquadMember container BuildId sits at +40 (initialized by unitinit_728f0.cpp:223).
    return reinterpret_cast<BuildId *>(reinterpret_cast<unsigned char *>(unit) + 40);
}

static inline int &Unit_QueueStatus(SquadMember *unit) {
    // LP64 ServiceSelfOrder::state sits at +144 (matching unitact_installation_service.cpp).
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(unit) + 144);
}

static inline BuildingUnitQueue *Building_GetQueue(Building *building) {
    // Building::queue sits at offset 880 in LP64 Building (matches orders_ccc10.cpp _dr_lp64_align_648_*).
    return *reinterpret_cast<BuildingUnitQueue **>(reinterpret_cast<unsigned char *>(building) + 880);
}

extern "C" void __fastcall Build_AddUnitToQueue(Building *building, SquadMember *unit) {
    int targetX;
    int targetY;

    Build_UpdateUnitQueue(building, unit);
    provisional_sub_64070(Unit_OrderBuilding(unit), building);

    BuildingUnitQueue *queue = Building_GetQueue(building);
    if (queue->unit_queue_size == UNIT_QUEUE_SIZE) {
        BuildingQueueEntry *entry =
            static_cast<BuildingQueueEntry *>(Game_Allocate(sizeof(BuildingQueueEntry)));
        entry->savedOrder = unit->order;
        UnitId_Set(&entry->uid, unit);
        List_Prepend(&queue->unit_cluster, entry);
        Build_GetQueueSlotPosition(building, UNIT_QUEUE_SIZE, &targetX, &targetY);
        Unit_RequestMove(unit, targetX, targetY, PathRequest_NextId());
    } else {
        if (queue->unit_queue_size == 0) {
            Unit_QueueStatus(unit) = 1;
        }
        UnitId_Set(&queue->unit_queue[queue->unit_queue_size].uid, unit);
        queue->unit_queue[queue->unit_queue_size].savedOrder = unit->order;
        Build_GetQueueSlotPosition(building, queue->unit_queue_size, &targetX, &targetY);
        Unit_RequestMove(unit, targetX, targetY, PathRequest_NextId());
        queue->unit_queue_size++;
    }
}
