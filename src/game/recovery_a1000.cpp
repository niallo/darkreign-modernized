// Retail RVA 0xa1000 (47 bytes), queue symbol: provisional_sub_a1000

struct UnitPartNode {
    unsigned char padding0[0xb8];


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
    unsigned char _dr_lp64_fix5_184[8];
#endif
    UnitPartNode *nextPart;
};

struct UnitNode {
    unsigned char padding0[0x218];
    UnitPartNode *firstPart;
};

extern "C" {
int __fastcall UnitPart_IsIdle(UnitPartNode *part);
void __fastcall UnitPart_EngageTarget(UnitPartNode *part, void *target);
}

extern "C" void __fastcall Unit_EngageTargetWithIdleParts(UnitNode *unit, void *target) {
    UnitPartNode *part = unit->firstPart;

    while (part != 0) {
        if (UnitPart_IsIdle(part) != 0) {
            UnitPart_EngageTarget(part, target);
        }
        part = part->nextPart;
    }
}
