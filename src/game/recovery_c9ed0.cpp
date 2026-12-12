// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xc9ed0, 0xc9ef8) (40 bytes).
// Queue symbol: provisional_sub_c9ed0.
// Source context: Build.c (adjacent to Build_DestroyAllQueuedUnits at 0xca030).

struct BuildUnitIdSlot {
    unsigned int id;

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_4_0[4];
#endif
    unsigned int generation;
};

struct BuildHoldSlots {
    unsigned char reserved[0x98];
    BuildUnitIdSlot slots[9];
};

extern "C" {
void *__fastcall UnitId_GetUnit(BuildUnitIdSlot *slot); // RVA 0x26100
void __fastcall Unit_Destroy(void *unit);               // RVA 0x735e0

void __fastcall Build_DestroySlotUnits(BuildHoldSlots *bhold)
{
    int i;
    for (i = 0; i < 9; i++) {
        void *unit = UnitId_GetUnit(&bhold->slots[i]);
        if (unit) {
            Unit_Destroy(unit);
        }
    }
}
}
