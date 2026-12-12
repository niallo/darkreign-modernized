/*
 * Recovery for GOG 2.1.0.46 DKREIGN.EXE RVA 0x32e00 (26 bytes).
 * Queue symbol: provisional_sub_32e00.
 * Frees an array of slot pointers via Game_FreeSlot.
 */

extern "C" void __fastcall Game_FreeSlot(void** slot);

extern "C" void __fastcall Game_FreeSlotArray(int count, void** slots) {
    while (count > 0) {
        Game_FreeSlot(slots);
        slots++;
        count--;
    }
}
