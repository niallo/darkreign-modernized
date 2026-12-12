// Independent reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x6e0b0, 0x6e120) (112 bytes).
// Queue provisional symbol: sub_6e0b0.
// Semantic name: BuildQueue_RemoveType (@BuildQueue_RemoveType@4).
//
// Removes every entry matching `unitTypeIndex` from the global unit build queue:
// - Decrements the per-unit-type bucket count (`g_provisional_lineBuckets`) for each
//   removed entry.
// - Compacts subsequent entries in `g_buildQueueEntries` downward by one slot and
//   decrements `g_provisional_lineCount`.
// - Keeps the scan index stationary after a removal so consecutive matching entries
//   shifted into slot `i` are also removed.

struct BuildQueueEntry {
    int unitTypeIndex;
    int buildingId;
};

extern "C" {
extern int g_provisional_lineCount;
extern unsigned int g_provisional_lineBuckets[200];
extern BuildQueueEntry g_buildQueueEntries[];
}

extern "C" void __fastcall BuildQueue_RemoveType(int unitTypeIndex) {
    int i = 0;
    while (i < g_provisional_lineCount) {
        if (g_buildQueueEntries[i].unitTypeIndex == unitTypeIndex) {
            --g_provisional_lineBuckets[g_buildQueueEntries[i].unitTypeIndex];
            for (int j = i; j < g_provisional_lineCount - 1; ++j) {
                BuildQueueEntry *entry = &g_buildQueueEntries[j];
                entry[0].unitTypeIndex = entry[1].unitTypeIndex;
                entry[0].buildingId = entry[1].buildingId;
            }
            --g_provisional_lineCount;
        } else {
            ++i;
        }
    }
}
