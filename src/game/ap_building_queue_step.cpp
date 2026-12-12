// LP64 override for src/ap_building_queue_step.cpp (Ap_GetUnitBuildProgress, RVA 0x373e0).
// Uses canonical LP64 Building offsets (producingUnitType @ 128, team @ 152, state @ 156,
// timerRemaining @ 160, timerTotal @ 164) instead of i386 offsets.

#include "building_id.h"
#include "genllist_types.h"

struct ApBuilding {
    unsigned char reserved00[128];
    int *buildUnitType;       // LP64: 128
    unsigned char reserved88[144 - 136];
    int id;                   // LP64: 144
    unsigned char pad148[4];
    int team;                 // LP64: 152
    int state;                // LP64: 156 (+0x54)
    int buildTotal;           // LP64: 160 (+0x58)
    int buildRemaining;       // LP64: 164 (+0x5c)
};

struct ApQueueEntry {
    BuildId primary;
    GenList *buildings;
    int userSetPrimary;
    int allPaused;
    int primaryPaused;
    GenList *pausedBuildings;
};

extern "C" {
extern ApQueueEntry g_apEntries[][200];
extern int g_viewTeam;
BuildId *__fastcall GLL_GetCurrentReference(GenList *list);
void __fastcall provisional_sub_6ac30(GenList *list);
void __fastcall provisional_sub_6ae90(GenList *list);
}

extern "C" int __fastcall Ap_GetUnitBuildProgress(ApBuilding *building, int unitTypeId) {
    if (!building) {
        GenList *list = g_apEntries[g_viewTeam][unitTypeId].buildings;
        ApBuilding *best = 0;
        if (!list)
            return 0;

        provisional_sub_6ac30(list);
        while (!GLL_OffRight(list)) {
            ApBuilding *current = reinterpret_cast<ApBuilding *>(BuildId_Get(GLL_GetCurrentReference(list)));
            if (current && current->state == 6 && current->buildUnitType && *current->buildUnitType == unitTypeId) {
                int bestRemaining = best ? best->buildRemaining : 0x7fffffff;
                if (current->buildRemaining < bestRemaining)
                    best = current;
            }
            provisional_sub_6ae90(list);
        }

        if (!best)
            return 0;
        if (best->buildTotal < 256)
            return (((best->buildTotal - best->buildRemaining) * 256) / (best->buildTotal > 0 ? best->buildTotal : 1)) << 8;
        return ((best->buildTotal - best->buildRemaining) / (best->buildTotal >> 8)) << 8;
    }

    if (building->state == 6 &&
        building->buildUnitType &&
        *building->buildUnitType == unitTypeId &&
        building->team == g_viewTeam &&
        building->buildRemaining != 0) {
        if (building->buildTotal < 256) {
            return (((building->buildTotal - building->buildRemaining) * 256) / (building->buildTotal > 0 ? building->buildTotal : 1)) << 8;
        }
        return ((building->buildTotal - building->buildRemaining) / (building->buildTotal >> 8)) << 8;
    }

    return 0;
}
