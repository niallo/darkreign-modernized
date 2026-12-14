#pragma once

struct BuildQueueEntry {
    int unitTypeIndex;
    int buildingId;
    bool operator==(const BuildQueueEntry &) const = default;
};

extern "C" {
extern int g_provisional_lineCount;
extern unsigned g_provisional_lineBuckets[200];
extern BuildQueueEntry g_buildQueueEntries[200];
int __fastcall BuildQueue_Enqueue(int type, int buildingId);
}

inline bool repeatProduction[200]{};
