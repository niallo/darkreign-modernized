// LP64 override for src/build_queue_enqueue.cpp (BuildQueue_Enqueue).
// References the individual globals (g_provisional_lineLimit, g_provisional_lineStep,
// g_provisional_lineCount, g_provisional_lineBuckets, g_buildQueueEntries) defined across
// the line and build queue modules instead of overlaying them as one struct on
// g_provisional_lineLimit (which triggers ASan global-buffer-overflow).

struct BuildQueueEntry {
    int unitTypeIndex;
    int buildingId;
};

extern "C" {
extern int g_provisional_lineLimit;
extern int g_provisional_lineStep;
extern int g_provisional_lineCount;
extern int g_provisional_lineBuckets[200];
extern BuildQueueEntry g_buildQueueEntries[];
}

extern "C" int __fastcall BuildQueue_Enqueue(int unitTypeIndex, int buildingId) {
    if (g_provisional_lineCount < g_provisional_lineLimit &&
        g_provisional_lineBuckets[unitTypeIndex] < g_provisional_lineStep) {
        g_buildQueueEntries[g_provisional_lineCount].unitTypeIndex = unitTypeIndex;
        g_buildQueueEntries[g_provisional_lineCount].buildingId = buildingId;
        g_provisional_lineBuckets[unitTypeIndex]++;
        g_provisional_lineCount++;
        return 1;
    }
    return 0;
}
