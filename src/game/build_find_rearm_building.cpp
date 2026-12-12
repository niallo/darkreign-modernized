// LP64 override for src/build_find_rearm_building.cpp (Build_FindRearmBuilding, RVA 0xcc0f0).
// Uses canonical LP64 Building/BuildingType (building_full.h) and Building::queue at offset 880.

#include "building_full.h"
#include "linklist.h"
#include "retail_strings.h"
#include "unit_id.h"
#include <stdlib.h>

enum { UNIT_QUEUE_SIZE = 5 };

struct BuildTeamIterator {
    unsigned storage[16];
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

static inline BuildingUnitQueue *Building_GetQueue(Building *building) {
    return *reinterpret_cast<BuildingUnitQueue **>(reinterpret_cast<unsigned char *>(building) + 880);
}

extern "C" {

extern const char g_buildSourcePath[];
extern unsigned char g_buildingStateCanInteract[20][14];

void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iterator, int team, int relationshipMask);
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator);
void __fastcall Build_GetQueueSlotPosition(Building *building, int slotIndex, int *outX, int *outY);
int __fastcall Line_HypotenuseAt(int dx, int dy, const char *file, int line);

Building *__fastcall Build_FindRearmBuilding(
    int team,
    unsigned char usePadFlag20,
    int originX,
    int originY) {
    BuildTeamIterator iterator;
    Building *bestBuilding = 0;
    int bestDistance = 0x7fffffff;
    int distance = 0;
    int bestQueueCount = 0x7fffffff;
    Building *building;

    BuildTeamIterator_Start(&iterator, team, 0);
    while ((building = BuildTeamIterator_Next(&iterator)) != 0) {
        if (building->state < 0 || building->state >= 14 ||
            !g_buildingStateCanInteract[13][building->state])
            continue;
        if ((usePadFlag20 && (building->type->flags & 0x20)) ||
            (!usePadFlag20 && (building->type->flags & 0x10))) {
            int queueCount;
            int slotIndex;
            BuildingUnitQueue *q = Building_GetQueue(building);
            if (q) {
                slotIndex = q->unit_queue_size;
                queueCount = q->unit_cluster.count + slotIndex;
            } else {
                queueCount = 0;
                slotIndex = 0;
            }
            int posX, posY;
            Build_GetQueueSlotPosition(building, slotIndex, &posX, &posY);
            distance = Line_HypotenuseAt(
                abs(originX - posX),
                abs(originY - posY),
                DR_STR(g_buildSourcePath, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
                5548);
            if (queueCount < bestQueueCount ||
                (queueCount == bestQueueCount && distance < bestDistance)) {
                bestQueueCount = queueCount;
                bestBuilding = building;
                bestDistance = distance;
            }
        }
    }

    if (!bestBuilding) {
        BuildTeamIterator_Start(&iterator, team, 4);
        while ((building = BuildTeamIterator_Next(&iterator)) != 0) {
            if (building->state < 0 || building->state >= 14 ||
                !g_buildingStateCanInteract[13][building->state])
                continue;
            if ((usePadFlag20 && (building->type->flags & 0x20)) ||
                (!usePadFlag20 && (building->type->flags & 0x10))) {
                BuildingUnitQueue *q = Building_GetQueue(building);
                int queueCount = q ? q->unit_cluster.count + q->unit_queue_size : 0;
                if (queueCount < bestQueueCount ||
                    (queueCount == bestQueueCount && distance < bestDistance)) {
                    bestQueueCount = queueCount;
                    bestBuilding = building;
                    bestDistance = distance;
                }
            }
        }
    }

    return bestBuilding;
}

}
