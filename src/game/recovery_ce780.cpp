/*
 * Recovery unit for retail RVA 0xce780 (size 28 bytes).
 * Queue symbol: provisional_sub_ce780
 * Semantic name: Unit_ClearOrderTarget
 * Profile: vc42-squad
 *
 * If the unit's current order type (offset +0x58) is 0x12, invokes
 * provisional_sub_a0e40(unit), then clears the order target pointer at +0x90.
 */

struct UnitOrderState {
    unsigned char pad00[0x58];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_0[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_2[8];
#endif
    int orderType;
    unsigned char pad5c[0x90 - 0x5c];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_144_1[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_144_3[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_144_4[8];
#endif
    void *orderTarget;
};

extern "C" void __fastcall provisional_sub_a0e40(UnitOrderState *unit); // RVA 0xa0e40 (@provisional_sub_a0e40@4)

extern "C" void __fastcall Unit_ClearOrderTarget(UnitOrderState *unit) {
    if (unit->orderType == 0x12) {
        provisional_sub_a0e40(unit);
    }
    unit->orderTarget = 0;
}
