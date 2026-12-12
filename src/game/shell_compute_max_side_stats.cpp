#include <string.h>

extern "C" {

// Retail RVA 0x17df60 (159 bytes), formerly provisional_sub_17df60.
// Computes per-metric maximums across the first sideCount entries of
// headerSettings.stats[] (RVA 0x20c220 + 0x78), clamping zero maximums to -1.

struct ShellSideStats {
    int pad00[2];
    int waterCollected;     // +0x08 (entry 0 at 0x20c2a0)
    int taelonCollected;    // +0x0c (entry 0 at 0x20c2a4)
    int unitsCreated;       // +0x10 (entry 0 at 0x20c2a8)
    int buildingsCreated;   // +0x14 (entry 0 at 0x20c2ac)
    int unitsLost;          // +0x18 (entry 0 at 0x20c2b0)
    int buildingsLost;      // +0x1c (entry 0 at 0x20c2b4)
    int unitsDestroyed;     // +0x20 (entry 0 at 0x20c2b8)
    int buildingsDestroyed; // +0x24 (entry 0 at 0x20c2bc)
    int pad28[16];          // +0x28 .. +0x67
};

struct ShellHeaderSettings {
    unsigned char pad00[0x78];
    ShellSideStats stats[8]; // +0x78 (0x20c298 .. 0x20c5d7)
};

extern ShellHeaderSettings headerSettings; // RVA 0x20c220 (_headerSettings)

void __fastcall Shell_ComputeMaxSideStats(int *maxStats, int sideCount) {
    int i;
    memset(maxStats, 0, sizeof(int) * 8);

    for (i = 0; i < sideCount; i++) {
        if (maxStats[0] < headerSettings.stats[i].waterCollected) {
            maxStats[0] = headerSettings.stats[i].waterCollected;
        }
        if (maxStats[1] < headerSettings.stats[i].taelonCollected) {
            maxStats[1] = headerSettings.stats[i].taelonCollected;
        }
        if (maxStats[2] < headerSettings.stats[i].unitsCreated) {
            maxStats[2] = headerSettings.stats[i].unitsCreated;
        }
        if (maxStats[3] < headerSettings.stats[i].buildingsCreated) {
            maxStats[3] = headerSettings.stats[i].buildingsCreated;
        }
        if (maxStats[4] < headerSettings.stats[i].unitsLost) {
            maxStats[4] = headerSettings.stats[i].unitsLost;
        }
        if (maxStats[5] < headerSettings.stats[i].buildingsLost) {
            maxStats[5] = headerSettings.stats[i].buildingsLost;
        }
        if (maxStats[6] < headerSettings.stats[i].unitsDestroyed) {
            maxStats[6] = headerSettings.stats[i].unitsDestroyed;
        }
        if (maxStats[7] < headerSettings.stats[i].buildingsDestroyed) {
            maxStats[7] = headerSettings.stats[i].buildingsDestroyed;
        }
    }

    for (i = 0; i < 8; i++) {
        if (maxStats[i] == 0) {
            maxStats[i] = -1;
        }
    }
}

} // extern "C"
