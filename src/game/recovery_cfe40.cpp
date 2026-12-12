// Reconstructed from retail RVA 0xcfe40 (70 bytes)
// Queue symbol: provisional_sub_cfe40

struct UnitRecord {
    unsigned char pad000[0x8];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_8_0[4];
#endif
    int altitude;                     // +0x008
    unsigned char pad00c[0x4];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_1[4];
#endif
    unsigned char team;               // +0x010
    unsigned char pad011[0x12c - 0x11];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_2[36];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_3[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_4[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_5[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_6[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_7[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_8[8];
#endif
    int cellX;                        // +0x12c
    int cellY;                        // +0x130
};

struct BuildingRecord;

extern "C" {
int __fastcall Unit_SumPartWeaponField(UnitRecord *unit);                                                  // RVA 0x6ff10
int __fastcall Unit_SumPartWeaponCounters(UnitRecord *unit);                                               // RVA 0x6fee0
BuildingRecord * __fastcall Build_FindRearmBuilding(int team, unsigned char isGrounded, int cellX, int cellY); // RVA 0xcc0f0
void __fastcall provisional_a0f70(UnitRecord *unit, BuildingRecord *building);                             // RVA 0xa0f70
}

extern "C" void __fastcall Unit_TryAutoRearm(UnitRecord *unit)
{
    int maxAmmo = Unit_SumPartWeaponField(unit);
    int curAmmo = Unit_SumPartWeaponCounters(unit);
    if (maxAmmo > curAmmo) {
        BuildingRecord *rearmBuilding = Build_FindRearmBuilding(
            unit->team,
            (unsigned char)(unit->altitude == 0),
            unit->cellX,
            unit->cellY);
        if (rearmBuilding != 0) {
            provisional_a0f70(unit, rearmBuilding);
        }
    }
}
