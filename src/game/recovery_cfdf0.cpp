// Reconstructed from retail RVA 0xcfdf0 (70 bytes)
// Queue symbol: provisional_sub_cfdf0

struct UnitTypeRecord {
    unsigned char pad000[0x19c];
    int maxHitPoints;                 // +0x19c
    unsigned char pad1a0[0xce4 - 0x1a0];
    unsigned int padBits : 10;
    int isAirUnit : 1;                // +0xce4 bit 10 (signed 1-bit field)
};

struct UnitRecord {
    UnitTypeRecord *type;             // +0x000
    unsigned char pad004[0xc];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[4];
#endif
    unsigned char team;               // +0x010
    unsigned char pad011[0xe0 - 0x11];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_1[32];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_3[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_4[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_6[8];
#endif
    int hitPoints;                    // +0x0e0
    unsigned char pad0e4[0x12c - 0xe4];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_2[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_5[8];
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
BuildingRecord * __fastcall Build_FindRepairBuilding(int team, int isAir, int cellX, int cellY); // RVA 0xcbf20
void __fastcall provisional_Unitact_c_routine_at_0xa0ee0(UnitRecord *unit, BuildingRecord *building);      // RVA 0xa0ee0
}

extern "C" void __fastcall Unit_TryAutoRepair(UnitRecord *unit)
{
    UnitTypeRecord *type = unit->type;
    if (unit->hitPoints != type->maxHitPoints) {
        BuildingRecord *repairBuilding = Build_FindRepairBuilding(
            unit->team,
            type->isAirUnit,
            unit->cellX,
            unit->cellY);
        if (repairBuilding != 0) {
            provisional_Unitact_c_routine_at_0xa0ee0(unit, repairBuilding);
        }
    }
}
