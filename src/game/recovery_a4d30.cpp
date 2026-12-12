/*
 * Retail RVA: 0xa4d30 (42 bytes)
 * Provisional queue symbol: provisional_sub_a4d30
 * Decrements action timer at +0x64; when expired (<= 0 before decrement),
 * clears state, invokes callback with +0x60, and resets action.
 */

struct UnitTimedActionState {
    unsigned char pad00[0x60];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_0[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_2[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_3[8];
#endif
    int actionParam;


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_100_1[4];
#endif
    int actionTimer;
};

extern "C" {
void __fastcall provisional_sub_41cf0(UnitTimedActionState *unit);
void __fastcall provisional_sub_41c60(UnitTimedActionState *unit, int param);
void __fastcall provisional_sub_a0d50(UnitTimedActionState *unit);
}

extern "C" void __fastcall UnitAct_TickTimedCallback(UnitTimedActionState *unit) {
    if (unit->actionTimer-- <= 0) {
        provisional_sub_41cf0(unit);
        provisional_sub_41c60(unit, unit->actionParam);
        provisional_sub_a0d50(unit);
    }
}
