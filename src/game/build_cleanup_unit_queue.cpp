// LP64 override for src/build_cleanup_unit_queue.cpp (Build_CleanupUnitQueue, RVA 0xccdc0).
// Uses canonical LP64 Building::queue at offset 880 and ServiceSelfOrder::state at +144.

#include "building_full.h"
#include "game_report.h"
#include "linklist.h"
#include "retail_strings.h"
#include "unit.h"
#include "unit_id.h"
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

static inline int &Unit_QueueStatus(SquadMember *unit) {
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(unit) + 144);
}

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);
unsigned __fastcall PathRequest_NextId();
void __fastcall Unit_RequestMove(SquadMember *unit, int x, int y, unsigned requestId);
void __fastcall Build_UpdateUnitQueue(Building *building, SquadMember *moveUnit);
void __fastcall Build_GetQueueSlotPosition(Building *building, int slotIndex, int *outX, int *outY);
SquadMember *__fastcall Build_FindClosestQueuedUnit(int x, int y, Building *building);
extern const char retail_source_path_001fb9fc[];
extern const char g_buildNoQueueCleanupMsg[];

void __fastcall Build_CleanupUnitQueue(Building *building) {
    BuildingUnitQueue *q = Building_GetQueue(building);
    if (!q) {
        g_reportFile = DR_STR(retail_source_path_001fb9fc, "D:\\Dev\\Projects\\DarkReign\\Build.c");
        g_reportLine = 6171;
        Game_Report(2, DR_STR(g_buildNoQueueCleanupMsg, "building with no queue asked to cleanup"));
        return;
    }

    Build_UpdateUnitQueue(building, 0);

    int keptCount = 0;
    int slotIndex;
    int targetX, targetY;
    SquadMember *unit;

    for (slotIndex = 0; slotIndex < q->unit_queue_size; ++slotIndex) {
        unit = UnitId_GetUnit(&q->unit_queue[slotIndex].uid);
        if (unit) {
            if (Unit_QueueStatus(unit) != 2) {
                BuildingQueueEntry *entry =
                    static_cast<BuildingQueueEntry *>(Game_Allocate(sizeof(BuildingQueueEntry)));
                entry->savedOrder = unit->order;
                UnitId_Set(&entry->uid, unit);
                List_Prepend(&q->unit_cluster, entry);
                Unit_QueueStatus(unit) = 0;
            } else {
                keptCount = 1;
            }
        }
    }

    q->unit_queue_size = keptCount;

    for (slotIndex = keptCount; slotIndex < UNIT_QUEUE_SIZE; ++slotIndex) {
        if (q->unit_cluster.count <= 0) {
            break;
        }
        Build_GetQueueSlotPosition(building, slotIndex, &targetX, &targetY);
        unit = Build_FindClosestQueuedUnit(targetX, targetY, building);
        if (unit) {
            if (slotIndex == 0) {
                if (unit->x == targetX && unit->y == targetY && unit->motionState == 0) {
                    Unit_QueueStatus(unit) = 2;
                } else {
                    Unit_QueueStatus(unit) = 1;
                }
            } else {
                Unit_QueueStatus(unit) = 0;
            }

            if (Unit_QueueStatus(unit) != 2) {
                int unitX = unit->x;
                int unitY = unit->y;
                int dy = abs(unitY - targetY);
                int dx = abs(unitX - targetX);
                int chebyshevDist = dy > dx ? dy : dx;
                if (chebyshevDist > 5) {
                    if (unit->motionState == 1 || unit->motionState == 2 || unit->motionState == 3) {
                        goto assigned;
                    }
                } else {
                    if (unit->motionState == 1 || unit->motionState == 2 || unit->motionState == 3) {
                        if (unit->moveDestinationX != targetX || unit->moveDestinationY != targetY) {
                            goto issue_move;
                        }
                    }
                    if (unit->motionState != 0) {
                        goto assigned;
                    }
                    if (targetX == unitX && targetY == unitY) {
                        goto assigned;
                    }
                }
issue_move:
                Unit_RequestMove(unit, targetX, targetY, PathRequest_NextId());
            }

assigned:
            UnitId_Set(&q->unit_queue[slotIndex].uid, unit);
            q->unit_queue[slotIndex].savedOrder = unit->order;
            q->unit_queue_size = slotIndex + 1;

            for (int clusterIdx = q->unit_cluster.count - 1; clusterIdx >= 0; --clusterIdx) {
                BuildingQueueEntry *clusterEntry =
                    static_cast<BuildingQueueEntry *>(List_At(&q->unit_cluster, clusterIdx));
                if (UnitId_GetUnit(&clusterEntry->uid) == unit) {
                    List_RemoveFirst(&q->unit_cluster, clusterEntry);
                    Game_FreeSlot(&clusterEntry);
                    break;
                }
            }
        }
    }
}
}
