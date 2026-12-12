// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA [0x6e230, 0x6e25e), size 46 bytes.
// Queue / binding symbol: @BuildQueue_CountForBuilding@8.
// Counts entries in g_buildQueueEntries (RVA 0x2444e4, count in g_provisional_lineCount
// at RVA 0x2441c0) whose buildingId and unitTypeIndex match the given arguments.

struct BuildQueueEntry {
    int unitTypeIndex;
    int buildingId;
};

extern "C" {

extern int g_provisional_lineCount;          // RVA 0x2441c0
extern BuildQueueEntry g_buildQueueEntries[]; // RVA 0x2444e4

int __fastcall BuildQueue_CountForBuilding(int unitTypeIndex, int buildingId) {
    int count = 0;
    for (int i = 0; i < g_provisional_lineCount; ++i) {
        if (g_buildQueueEntries[i].buildingId == buildingId &&
            g_buildQueueEntries[i].unitTypeIndex == unitTypeIndex) {
            ++count;
        }
    }
    return count;
}

} // extern "C"
