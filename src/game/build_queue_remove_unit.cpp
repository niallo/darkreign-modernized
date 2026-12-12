// LP64 override for src/build_queue_remove_unit.cpp (BuildQueue_RemoveUnit, RVA 0x6e120).
// Uses canonical LP64 Building::id offset (144) instead of i386 0x4c.

#include "building_id.h"

struct BuildQueueEntry {
    int unitTypeIndex;
    int buildingId;
};

extern "C" {
extern int g_viewTeam;
extern int g_provisional_lineCount;
extern unsigned int g_provisional_lineBuckets[200];
extern BuildQueueEntry g_buildQueueEntries[];

Building *__fastcall provisional_sub_37600(int team, int unitTypeIndex);
}

extern "C" void __fastcall BuildQueue_RemoveUnit(int unitTypeIndex, Building *building) {
    int isPrimary = 0;
    if (building != 0) {
        Building *primary = provisional_sub_37600(g_viewTeam, unitTypeIndex);
        if (primary && primary->id == building->id) {
            isPrimary = 1;
        }
    }

    for (int i = g_provisional_lineCount - 1; i >= 0; --i) {
        if (g_buildQueueEntries[i].unitTypeIndex == unitTypeIndex) {
            if (building == 0 ||
                (isPrimary && g_buildQueueEntries[i].buildingId == -1) ||
                building->id == g_buildQueueEntries[i].buildingId) {
                --g_provisional_lineBuckets[g_buildQueueEntries[i].unitTypeIndex];
                for (int j = i; j < g_provisional_lineCount - 1; ++j) {
                    g_buildQueueEntries[j] = g_buildQueueEntries[j + 1];
                }
                --g_provisional_lineCount;
                return;
            }
        }
    }
}
