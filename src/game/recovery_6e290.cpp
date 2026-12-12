// Port LP64 override for src/recovery_6e290.cpp (BuildQueue_ReconcileBuilding).
// Uses canonical LP64 Building::id @ 144 (building_full.h) instead of i386 +0x4c.
#include "building_full.h"

struct BuildQueueEntry {
    int unitType;
    int buildingId;
};

extern "C" {
extern int g_provisional_lineCount;
extern BuildQueueEntry g_buildQueueEntries[];
}

extern "C" void __fastcall BuildQueue_ReconcileBuilding(Building *building) {
    int i = g_provisional_lineCount - 1;
    while (i >= 0) {
        if (g_buildQueueEntries[i].buildingId == building->id) {
            g_buildQueueEntries[i].buildingId = -1;
        }
        --i;
    }
}
