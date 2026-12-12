// Reconstructed from retail RVA 0xcc7a0 (112 bytes; queue entry 0xcc7b0 was mid-function +0x10)
// Queue symbol: provisional_sub_cc7b0

#include <string.h>

struct BuildTeamIterator {
    unsigned char opaque[0x40];
};

struct ProducingUnitType {
    int id;
};

struct BuildingRecord {
    unsigned char pad00[0x40];
    ProducingUnitType *producingUnitType; // +0x40
    unsigned char pad44[0x10];
    int state;                            // +0x54
    int totalTime;                        // +0x58
    int elapsedTime;                      // +0x5c
};

extern "C" int g_buildUnitProgressTable[200]; // RVA 0x30e608
extern "C" int g_viewTeam;                    // RVA 0x34d664

extern "C" {
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iter, int team, int filter); // RVA 0x6bf30
BuildingRecord * __fastcall BuildTeamIterator_Next(BuildTeamIterator *iter);            // RVA 0x6c0a0
}

extern "C" void __fastcall Build_RefreshUnitProgressTable(void)
{
    BuildTeamIterator iter;
    BuildingRecord *building;

    memset(g_buildUnitProgressTable, -1, sizeof(g_buildUnitProgressTable));
    BuildTeamIterator_Start(&iter, g_viewTeam, 0);
    while ((building = BuildTeamIterator_Next(&iter)) != 0) {
        if (building->state == 6) {
            int remaining = (building->totalTime - building->elapsedTime) >> 16;
            int unitTypeId = building->producingUnitType->id;
            if (g_buildUnitProgressTable[unitTypeId] == -1 ||
                remaining > g_buildUnitProgressTable[unitTypeId]) {
                g_buildUnitProgressTable[unitTypeId] = remaining;
            }
        }
    }
}
