/*
 * Retail RVA: 0xa4d00 (46 bytes)
 * Provisional queue symbol: provisional_sub_a4d00
 * Decrements disguise delay timer at +0x68; when expired (<= 0 before decrement),
 * clears state, applies disguise with (+0x60, +0x64), and resets action.
 */

struct UnitDisguiseState {
    unsigned char pad00[0x60];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_0[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_3[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_4[8];
#endif
    int disguiseTarget;


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_100_1[4];
#endif
    int disguiseParam;


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_104_2[4];
#endif
    int disguiseTimer;
};

extern "C" {
void __fastcall provisional_sub_41cf0(UnitDisguiseState *unit);
void __fastcall Unit_ApplyDisguise(UnitDisguiseState *unit, int target, int param);
void __fastcall provisional_sub_a0d50(UnitDisguiseState *unit);
}

extern "C" void __fastcall UnitAct_TickDisguise(UnitDisguiseState *unit) {
    if (unit->disguiseTimer-- <= 0) {
        provisional_sub_41cf0(unit);
        Unit_ApplyDisguise(unit, unit->disguiseTarget, unit->disguiseParam);
        provisional_sub_a0d50(unit);
    }
}
