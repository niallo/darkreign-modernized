// Retail RVA: 0x16e00 (size 35 B)
// Queue symbol: provisional_sub_16e00

struct UnitTaskRecord {
    unsigned char header[0x58];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_0[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_2[8];
#endif
    int state;
    unsigned char middle[0x100];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_348_1[28];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_348_3[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_348_4[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_348_5[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_348_6[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_348_7[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_348_8[8];
#endif
    int attachedUnitList;
};

extern "C" int __fastcall UnitList_GetCount(void* unitList);
extern "C" void __fastcall provisional_Unitact_c_routine_at_0xa1fa0(UnitTaskRecord* unit);

extern "C" void __fastcall Unit_CancelBuildingIfEmpty(UnitTaskRecord* unit) {
    if (unit->state != 12 && UnitList_GetCount(&unit->attachedUnitList) == 0) {
        provisional_Unitact_c_routine_at_0xa1fa0(unit);
    }
}
