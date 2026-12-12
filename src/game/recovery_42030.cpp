// Retail RVA: 0x42030 (106 B, [0x42030, 0x4209a))
// Profile: vc42-squad
// Queue symbol: provisional_sub_42030 -> @Unit_IssueMoveOrder@8

struct UnitPart {
    unsigned char pad00[0xB8];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_184_0[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_184_1[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_184_2[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_184_3[8];
#endif
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_fix4_184[8];
#endif
    UnitPart *next;
};

struct Unit {
    unsigned char pad00[0x18];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_24_0[8];
#endif
    unsigned int flags;
    unsigned char pad1C[0x16C];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_392_1[40];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_392_4[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_392_5[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_392_7[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_392_8[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_392_10[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_392_12[8];
#endif
    int state;
    int pendingOrder;
    int pad190;


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_404_2[4];
#endif
    int pendingMoveArg;
    unsigned char pad198[0x80];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_3[12];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_6[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_9[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_11[8];
#endif
    UnitPart *partHead;
};

extern "C" {
void __fastcall UnitPart_ResetMotion(UnitPart *part);
void __fastcall Parts_SetTurnTarget(UnitPart *part, int moveArg);
void __fastcall Unit_RefreshMotion(Unit *unit);

void __fastcall Unit_IssueMoveOrder(Unit *unit, int moveArg) {
    if (unit->state == 1 || (unit->flags & 8)) {
        unit->pendingOrder = 4;
        unit->pendingMoveArg = moveArg;
        return;
    }

    UnitPart_ResetMotion(unit->partHead);
    for (UnitPart *part = unit->partHead; part != 0; part = part->next) {
        Parts_SetTurnTarget(part, moveArg);
    }
    unit->state = 0;
    Unit_RefreshMotion(unit);
}
}
