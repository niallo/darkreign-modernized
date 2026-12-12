/*
 * Recovery unit for GOG 2.1.0.46 DKREIGN.EXE RVA 0x7d8b0 (74 bytes).
 * Queue symbol: provisional_sub_7d8b0
 * Semantic name: Endcond_DestroyGroup
 */

extern "C" {

void __fastcall Endcond_DestroyState(void *state);
void __fastcall GLL_Destroy(void *list, void (__fastcall *destroyFn)(void *));
void __fastcall Game_FreeSlot(void **slot);

struct EndcondGroup {
    void *stateList;
    int listCount;
    int reserved08;
    int reserved0c;
    void *extraData;
};

void __fastcall Endcond_DestroyGroup(EndcondGroup *group)
{
    EndcondGroup *localGroup = group;

    if (localGroup->stateList != 0) {
        GLL_Destroy(localGroup->stateList, Endcond_DestroyState);
    }
    localGroup->stateList = 0;
    localGroup->listCount = 0;

    if (localGroup->extraData != 0) {
        Game_FreeSlot(&localGroup->extraData);
    }
    Game_FreeSlot((void **)&localGroup);
}

}
