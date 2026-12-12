// LP64 override for src/build_clear_linked_units.cpp (Build_ClearLinkedUnits, RVA 0xccd00).
// Uses canonical LP64 Building::queue at offset 880.

#include "building_full.h"
#include "linklist.h"
#include "retail_strings.h"
#include "unit_id.h"

struct BuildingQueueItem {
    UnitId unitId;
    int reserved08;
};

struct BuildingQueue {
    LinkList list;
    BuildingQueueItem slots[5];
    int slotCount;
};

static inline BuildingQueue **Building_QueueSlot(Building *building) {
    return reinterpret_cast<BuildingQueue **>(reinterpret_cast<unsigned char *>(building) + 880);
}

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Game_FreeSlot(void *slot);
void __fastcall provisional_sub_a0e40(SquadMember *unit);

extern const char g_buildClearLinkedUnitsAssertCond[];
extern const char g_buildClearLinkedUnitsAssertFile[];

void __fastcall Build_ClearLinkedUnits(Building *building) {
    if (!building) {
        DR_ASSERT_FILE_AT(
            6129,
            g_buildClearLinkedUnitsAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildClearLinkedUnitsAssertCond,
            "building");
    }

    BuildingQueue **qSlot = Building_QueueSlot(building);
    if (*qSlot) {
        BuildingQueue *q = *qSlot;
        for (int i = 0; i < q->slotCount; ++i) {
            SquadMember *unit = UnitId_GetUnit(&q->slots[i].unitId);
            if (unit) {
                provisional_sub_a0e40(unit);
            }
        }

        while (q->list.count != 0) {
            BuildingQueueItem *item = static_cast<BuildingQueueItem *>(List_At(&q->list, 0));
            List_RemoveFirst(&q->list, item);
            SquadMember *unit = UnitId_GetUnit(&item->unitId);
            Game_FreeSlot(&item);
            if (unit) {
                provisional_sub_a0e40(unit);
            }
        }

        Game_FreeSlot(qSlot);
    }
}
}
