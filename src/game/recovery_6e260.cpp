struct BuildQueueEntry {
    int unitType;
    int buildingId;
};

extern "C" {
extern int g_provisional_lineCount;
extern BuildQueueEntry g_buildQueueEntries[];
}

/* Retail RVA 0x6e260 (35 B) */
extern "C" int __fastcall Unit_CountTrackedEntries(int buildingId) {
    int count = 0;
    int total = g_provisional_lineCount;
    for (int i = 0; i < total; ++i) {
        if (g_buildQueueEntries[i].buildingId == buildingId) {
            ++count;
        }
    }
    return count;
}
