// Independent reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x6e020, 0x6e0b0) (144 bytes).
// Queue symbol: @BuildQueue_RemoveForBuilding@8.
// Semantic name: BuildQueue_RemoveForBuilding.
//
// Removes every entry matching both `unitTypeIndex` and `buildingId` from the global
// unit build queue:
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

extern "C" void __fastcall BuildQueue_RemoveForBuilding(int unitTypeIndex, int buildingId) {
    int i = 0;
    while (i < g_provisional_lineCount) {
        if (g_buildQueueEntries[i].unitTypeIndex == unitTypeIndex &&
            g_buildQueueEntries[i].buildingId == buildingId) {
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
