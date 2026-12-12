// LP64 override for src/build_find_closest_queued_unit.cpp (Build_FindClosestQueuedUnit, RVA 0xcd080).
// Uses canonical LP64 SquadMember (unit.h), Building::queue at offset 880, and ServiceSelfOrder::state at +144.

#include "building_full.h"
#include "linklist.h"
#include "unit.h"
#include "unit_id.h"
#include <limits.h>
#include <stdlib.h>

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

static inline BuildingUnitQueue *Building_GetQueue(Building *building) {
    return *reinterpret_cast<BuildingUnitQueue **>(reinterpret_cast<unsigned char *>(building) + 880);
}

static inline int Unit_QueueStatus(SquadMember *unit) {
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(unit) + 144);
}

extern "C" SquadMember *__fastcall Build_FindClosestQueuedUnit(int x, int y, Building *building) {
    SquadMember *bestUnit = 0;
    int bestDistance = INT_MAX;
    BuildingUnitQueue *q = Building_GetQueue(building);

    if (q) {
        for (int index = q->unit_cluster.count - 1; index >= 0; --index) {
            BuildingQueueEntry *entry =
                static_cast<BuildingQueueEntry *>(List_At(&q->unit_cluster, index));
            SquadMember *unit = UnitId_GetUnit(&entry->uid);
            if (unit && Unit_QueueStatus(unit) != 2) {
                int dx = abs(unit->x - x);
                int dy = abs(unit->y - y);
                int dist = dx > dy ? dx : dy;
                if (dist < bestDistance) {
                    bestDistance = dist;
                    bestUnit = unit;
                }
            }
        }
    }

    return bestUnit;
}
