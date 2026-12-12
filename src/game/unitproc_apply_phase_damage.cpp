// Recovery for GOG 2.1.0.46 DKREIGN.EXE RVA [0x17f50, 0x17ff5) (165 bytes).
// Queue symbol: @Unitproc_ApplyPhaseDamage@4 (called from Unitproc_UpdateAll at RVA 0x17b90).
// Advances a unit's phase/infection/booster damage state (+0x10c..+0x118):
//   - State 1 (countdown/incubating): decrements phaseTimerOrAccum (+0x110) and enters
//     state 2 when it reaches 0.
//   - State 2 (active decay/DoT): adds fixed-point 8.8 phaseDamageRate (+0x114) into
//     phaseTimerOrAccum (+0x110), extracts whole damage (>> 8), retains fractional bits
//     (& 0xff), clamps damage at phaseHealthFloor (+0x118) while clearing state/accum/rate
//     when floor is reached, applies health via Unit_SetHealthAndNotify (RVA 0x6e7d0),
//     and records g_gameTick (RVA 0x3275bc) in lastDamagedTick (+0xf0).

struct PhaseDamageUnit {
    unsigned char unknown000[0x0e0];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_0[40];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_2[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_3[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_5[8];
#endif
    int health;                         // +0x0e0
    unsigned char unknown0e4[0x0f0 - 0x0e4];
    unsigned int lastDamagedTick;       // +0x0f0
    unsigned char unknown0f4[0x10c - 0x0f4];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_1[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_4[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_6[4];
#endif
    int phaseState;                     // +0x10c (0=inactive, 1=countdown, 2=active decay)
    int phaseTimerOrAccum;              // +0x110 (countdown in state 1, 8.8 accumulator in state 2)
    int phaseDamageRate;                // +0x114 (fixed-point 8.8 damage per tick)
    int phaseHealthFloor;               // +0x118 (minimum health floor before clearing)
};

extern "C" {
extern unsigned int g_gameTick;                                                 // RVA 0x3275bc
void __fastcall notifyOwner(PhaseDamageUnit *unit, int health);     // RVA 0x6e7d0
}

extern "C" void __fastcall Unitproc_ApplyPhaseDamage(PhaseDamageUnit *unit) {
    switch (unit->phaseState) {
    case 1:
        if (--unit->phaseTimerOrAccum == 0) {
            unit->phaseState = 2;
        }
        break;
    case 2: {
        int damage;
        unit->phaseTimerOrAccum += unit->phaseDamageRate;
        damage = unit->phaseTimerOrAccum >> 8;
        unit->phaseTimerOrAccum &= 0xff;
        if (unit->health - damage <= unit->phaseHealthFloor) {
            unit->phaseState = 0;
            unit->phaseTimerOrAccum = 0;
            unit->phaseDamageRate = 0;
            damage = unit->health - unit->phaseHealthFloor;
        }
        notifyOwner(unit, unit->health - damage);
        unit->lastDamagedTick = g_gameTick;
        break;
    }
    }
}
