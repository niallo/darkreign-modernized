// LP64 override for src/build_cbf20.cpp (Build_FindRepairBuilding).
// Uses canonical Building / BuildingType from building_full.h.
#include "building_full.h"
#include "linklist.h"
#include "retail_strings.h"
#include "unit_id.h"
#include <stdlib.h>

enum { UNIT_QUEUE_SIZE = 5 };

struct BuildTeamIterator {
    alignas(8) unsigned storage[16];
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

extern "C" {
extern const char g_buildFindRepairAssertFile1[];
extern const char g_buildFindRepairAssertFile2[];
extern unsigned char g_buildingStateCanInteract[20][14];

void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iterator, int team, int relationshipMask);
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator);
void __fastcall Build_GetQueueSlotPosition(Building *building, int slotIndex, int *outX, int *outY);
int __fastcall Line_HypotenuseAt(int dx, int dy, const char *file, int line);

Building *__fastcall Build_FindRepairBuilding(
    int team,
    unsigned char useHospital,
    int originX,
    int originY)
{
    BuildTeamIterator iterator;
    Building *bestBuilding = 0;
    int bestDistance = 0x7fffffff;
    int bestQueueCount = 0x7fffffff;
    int posX;
    int posY;
    Building *building;

    BuildTeamIterator_Start(&iterator, team, 0);
    while ((building = BuildTeamIterator_Next(&iterator)) != 0) {
        if (building->state < 0 || building->state >= 14)
            continue;
        if (!g_buildingStateCanInteract[11][building->state])
            continue;
        if ((useHospital && (building->type->flags & 0x80u)) ||
            (!useHospital && (building->type->flags & 0x08u))) {
            int queueCount = 0;
            int slotIndex = 0;
            Build_GetQueueSlotPosition(building, slotIndex, &posX, &posY);
            int distance = Line_HypotenuseAt(
                abs(originX - posX),
                abs(originY - posY),
                DR_STR(g_buildFindRepairAssertFile1, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
                5445);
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
            if (building->state < 0 || building->state >= 14)
                continue;
            if (!g_buildingStateCanInteract[11][building->state])
                continue;
            if ((useHospital && (building->type->flags & 0x80u)) ||
                (!useHospital && (building->type->flags & 0x08u))) {
                int queueCount = 0;
                int slotIndex = 0;
                Build_GetQueueSlotPosition(building, slotIndex, &posX, &posY);
                int distance = Line_HypotenuseAt(
                    abs(originX - posX),
                    abs(originY - posY),
                    DR_STR(g_buildFindRepairAssertFile2, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
                    5491);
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
