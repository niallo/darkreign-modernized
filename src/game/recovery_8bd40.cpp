/*
 * Retail RVA: 0x8bd40 (58 bytes)
 * Provisional queue symbol: provisional_sub_8bd40
 * Registers three unit CLL lists and two data CLL lists for saving.
 */

struct CllListHeader {
    void *head;
    int reserved[4];
};

struct AiSaveListContainer {
    unsigned char pad000[0x1a4];
    CllListHeader unitLists[3];
    CllListHeader dataLists[2];
};

extern "C" {
void __fastcall Save_RegisterUnitCllNodes(void *head);
void __fastcall Save_RegisterDataCllNodes(void *head);
}

extern "C" void __fastcall Save_RegisterAiTeamLists(AiSaveListContainer *container) {
    int idx;
    Save_RegisterUnitCllNodes(container->unitLists[0].head);
    Save_RegisterUnitCllNodes(container->unitLists[1].head);
    Save_RegisterUnitCllNodes(container->unitLists[2].head);
    for (idx = 0; idx < 2; idx++) {
        Save_RegisterDataCllNodes(container->dataLists[idx].head);
    }
}
