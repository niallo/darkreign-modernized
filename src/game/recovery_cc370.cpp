// Reconstructed from retail RVA 0xcc370 (77 bytes)
// Queue symbol: provisional_sub_cc370

struct BuildingDefEntry {
    unsigned char pad000[0x238];
    unsigned short prereqId;
    unsigned char pad23a[0x2cc - 0x23a];
};

extern "C" int g_gridBuildingTypeCount;            // RVA 0x31791c
extern "C" BuildingDefEntry *g_gridBuildingTypes;  // RVA 0x31793c

extern "C" unsigned char __fastcall Prereq_CanBuild(unsigned short prereqId, int team); // RVA 0xc22d0

extern "C" int __fastcall Build_CountBuildableBuildings(int team)
{
    int count = 0;
    int i;
    for (i = 0; i < g_gridBuildingTypeCount; i++) {
        if (Prereq_CanBuild(g_gridBuildingTypes[i].prereqId, team)) {
            count++;
        }
    }
    return count;
}
