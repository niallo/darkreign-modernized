/*
 * Retail RVA: 0xa4d60 (32 bytes)
 * Provisional queue symbol: provisional_sub_a4d60
 * Decrements action cooldown at +0x60; when expired (<= 0 before decrement),
 * clears state and resets action.
 */

struct UnitCooldownState {
    unsigned char pad00[0x60];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_0[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_1[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_2[8];
#endif
    int cooldownTimer;
};

extern "C" {
void __fastcall provisional_sub_41cf0(UnitCooldownState *unit);
void __fastcall provisional_sub_a0d50(UnitCooldownState *unit);
}

extern "C" void __fastcall UnitAct_TickCooldown(UnitCooldownState *unit) {
    if (unit->cooldownTimer-- <= 0) {
        provisional_sub_41cf0(unit);
        provisional_sub_a0d50(unit);
    }
}
