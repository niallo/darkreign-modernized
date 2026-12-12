// Retail RVA: 0x107f0 (size 61 B)
// Queue symbol: provisional_sub_107f0

struct TeamTrailEntry {
    int data[2];
};

struct TeamUnitList {
    int reserved;
};

struct TeamRecord {
    unsigned char header[0xfc];
    TeamUnitList unitList;
    unsigned char middle[0x20];
    TeamTrailEntry trails[30];
    unsigned char tail[0x64];
};

extern "C" TeamRecord g_teamData[9];
extern "C" void __fastcall provisional_sub_56590(TeamTrailEntry* trail);
extern "C" void __fastcall UnitList_Clear(TeamUnitList* unitList);

extern "C" void __fastcall Team_ClearAllTrailsAndUnits(void) {
    for (int teamIndex = 0; teamIndex < 9; ++teamIndex) {
        for (int trailIndex = 0; trailIndex < 30; ++trailIndex) {
            provisional_sub_56590(&g_teamData[teamIndex].trails[trailIndex]);
        }
        UnitList_Clear(&g_teamData[teamIndex].unitList);
    }
}
