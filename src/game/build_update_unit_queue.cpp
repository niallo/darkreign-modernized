// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0xcc970, 0xccc04) (660 bytes).
// Established semantic name: Build_UpdateUnitQueue (queue symbol
// @Build_UpdateUnitQueue@8; Build.c lines 5910-6021).
// Initializes or validates a building's unit queue, prunes dead/reordered/excluded
// units from the overflow cluster and fixed 5-slot queue, promotes overflow units
// into freed slots, and re-issues move orders for shifted queue slots.

#include "unit.h"
#include "unit_id.h"
#include "linklist.h"
#include "retail_strings.h"

enum { UNIT_QUEUE_SIZE = 5 };

struct Building;

struct BuildId {
    Building *building;
    int id;
};

struct BuildingQueueEntry {
    UnitId uid;
    int savedOrder;
};

struct BuildingUnitQueue {
    LinkList unit_cluster;
    BuildingQueueEntry unit_queue[UNIT_QUEUE_SIZE];
    int unit_queue_size;
};

struct Building {
    unsigned char unknown00[0x288];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_648_0[184];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_648_1[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_648_2[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_648_3[8];
#endif
    BuildingUnitQueue *queue;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *expr); // RVA 0x28740
void *__fastcall Game_AllocateZeroed(unsigned count, unsigned size); // RVA 0x26260
void __fastcall Game_FreeSlot(void *slot); // RVA 0x262e0
void __fastcall provisional_Buildid_064040(BuildId *ref); // RVA 0x64040
void __fastcall Build_GetQueueSlotPosition(Building *building, int slotIndex, int *outX, int *outY); // RVA 0xcc850
unsigned __fastcall PathRequest_NextId(); // RVA 0x6cb80
void __fastcall Unit_RequestMove(SquadMember *unit, int x, int y, unsigned requestId); // RVA 0x41d70

extern const char retail_source_path_001fb878[]; // RVA 0x1fb878 (bound)
extern const char retail_source_path_001fb8a4[]; // RVA 0x1fb8a4 (bound)
extern const char retail_source_path_001fb8e4[]; // RVA 0x1fb8e4 (bound)
extern const char retail_source_path_001fb934[]; // RVA 0x1fb934 (bound)
extern const char retail_source_path_001fb978[]; // RVA 0x1fb978 (bound)
extern const char retail_source_path_001fb9a8[]; // RVA 0x1fb9a8 (bound)

extern const char g_buildAssertBuilding[]; // RVA 0x1fb86c (proposed)
extern const char g_buildAssertQueue[]; // RVA 0x1fb89c (proposed)
extern const char g_buildAssertQueueSizeMin[]; // RVA 0x1fb8c8 (proposed)
extern const char g_buildAssertQueueSizeMax[]; // RVA 0x1fb908 (proposed)
extern const char g_buildAssertClusterEmpty[]; // RVA 0x1fb958 (proposed)
extern const char g_buildAssertMoveUnit[]; // RVA 0x1fb99c (proposed)
}

static inline BuildId *Unit_OrderBuilding(SquadMember *unit) {
    // Retail stores a BuildId reference at SquadMember +0x1c;
    // include/unit.h currently leaves bytes [0x1c, 0x58) as unknown1c.
    return reinterpret_cast<BuildId *>(unit->unknown1c);
}

static inline int &Unit_QueueStatus(SquadMember *unit) {
    // Retail reads/writes a 32-bit status dword at SquadMember +0x70;
    // include/unit.h currently leaves bytes [0x70, 0xe0) as unknown70.
    return *reinterpret_cast<int *>(unit->unknown70);
}

extern "C" void __fastcall Build_UpdateUnitQueue(Building *building, SquadMember *excludeUnit) {
    if (!building) {
        DR_ASSERT_AT(5910, retail_source_path_001fb878, g_buildAssertBuilding, "building");
    }

    if (!building->queue) {
        building->queue = static_cast<BuildingUnitQueue *>(
            Game_AllocateZeroed(1, sizeof(BuildingUnitQueue)));
        building->queue->unit_queue_size = 0;
        List_Init(&building->queue->unit_cluster);
    }

    BuildingUnitQueue *queue = building->queue;
    if (!queue) {
        DR_ASSERT_AT(5922, retail_source_path_001fb8a4, g_buildAssertQueue, "queue");
    }
    if (queue->unit_queue_size < 0) {
        DR_ASSERT_AT(5923, retail_source_path_001fb8e4, g_buildAssertQueueSizeMin, "queue->unit_queue_size >= 0");
    }
    if (queue->unit_queue_size > UNIT_QUEUE_SIZE) {
        DR_ASSERT_AT(5924, retail_source_path_001fb934, g_buildAssertQueueSizeMax, "queue->unit_queue_size <= UNIT_QUEUE_SIZE");
    }
    if (queue->unit_queue_size != UNIT_QUEUE_SIZE) {
        if (queue->unit_cluster.count != 0) {
            DR_ASSERT_AT(5926, retail_source_path_001fb978, g_buildAssertClusterEmpty, "queue->unit_cluster.count == 0");
        }
    }

    int i;
    for (i = queue->unit_cluster.count - 1; i >= 0; i--) {
        BuildingQueueEntry *entry =
            static_cast<BuildingQueueEntry *>(List_At(&queue->unit_cluster, i));
        SquadMember *unit = UnitId_GetUnit(&entry->uid);
        if (!unit || unit == excludeUnit || unit->order != entry->savedOrder) {
            if (unit) {
                provisional_Buildid_064040(Unit_OrderBuilding(unit));
            }
            List_RemoveFirst(&queue->unit_cluster, entry);
            Game_FreeSlot(&entry);
        }
    }

    int slot = 0;
    int firstMoved = UNIT_QUEUE_SIZE;
    while (slot < queue->unit_queue_size) {
        int removed = 0;
        SquadMember *unit = UnitId_GetUnit(&queue->unit_queue[slot].uid);
        if (!unit || excludeUnit == unit || unit->order != queue->unit_queue[slot].savedOrder) {
            if (unit) {
                provisional_Buildid_064040(Unit_OrderBuilding(unit));
            }
            removed = 1;
            if (firstMoved == UNIT_QUEUE_SIZE) {
                firstMoved = slot;
            }
            for (int j = slot; j < queue->unit_queue_size - 1; j++) {
                queue->unit_queue[j] = queue->unit_queue[j + 1];
            }
            if (queue->unit_cluster.count > 0) {
                BuildingQueueEntry *promoted = static_cast<BuildingQueueEntry *>(
                    List_At(&queue->unit_cluster, queue->unit_cluster.count - 1));
                queue->unit_queue[UNIT_QUEUE_SIZE - 1] = *promoted;
                List_RemoveFirst(&queue->unit_cluster, promoted);
                Game_FreeSlot(&promoted);
            } else {
                queue->unit_queue_size--;
            }
        }
        if (!removed) {
            slot++;
        }
    }

    for (i = firstMoved; i < queue->unit_queue_size; i++) {
        SquadMember *move_unit = UnitId_GetUnit(&queue->unit_queue[i].uid);
        if (!move_unit) {
            DR_ASSERT_AT(6021, retail_source_path_001fb9a8, g_buildAssertMoveUnit, "move_unit");
        }
        int targetX;
        int targetY;
        Build_GetQueueSlotPosition(building, i, &targetX, &targetY);
        Unit_RequestMove(move_unit, targetX, targetY, PathRequest_NextId());
        if (i == 0) {
            Unit_QueueStatus(move_unit) = 1;
        }
    }
}
