// Reconstructed from retail RVA 0xcc3c0 (70 bytes)
// Queue symbol: provisional_sub_cc3c0

struct UnitTypeEntry {
    unsigned char pad000[0xfa2];
    unsigned short prereqId;
};

extern "C" {
int __fastcall Units_UnitTypeCount(void);                       // RVA 0x736c0
UnitTypeEntry * __fastcall Units_GetUnitType(int index);        // RVA 0x73680
unsigned char __fastcall Prereq_CanBuild(unsigned short prereqId, int team); // RVA 0xc22d0
}

extern "C" int __fastcall Build_CountBuildableUnits(int team)
{
    int count = 0;
    int total = Units_UnitTypeCount();
    int i;
    for (i = 0; i < total; i++) {
        UnitTypeEntry *unitType = Units_GetUnitType(i);
        if (Prereq_CanBuild(unitType->prereqId, team)) {
            count++;
        }
    }
    return count;
}
