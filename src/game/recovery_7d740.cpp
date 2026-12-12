/*
 * Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0x7d740 (21 bytes).
 * Queue symbol: @Endcond_FreeActionItem@4.
 * Endcond.c action item destructor callback passed to Linklist_Destroy.
 */

extern "C" void __fastcall Game_FreeSlot(void** slot);

extern "C" void __fastcall Endcond_FreeActionItem(void* item) {
    Game_FreeSlot(&item);
}
