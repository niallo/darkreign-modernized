/*
 * Recovery for GOG 2.1.0.46 DKREIGN.EXE RVA 0x158f0 (21 bytes).
 * Existing binding symbol: @crc_cleanup@4.
 * Releases a single allocated slot pointer via Game_FreeSlot.
 */

extern "C" void __fastcall Game_FreeSlot(void** slot);

extern "C" void __fastcall crc_cleanup(void* ptr) {
    void* slot = ptr;
    Game_FreeSlot(&slot);
}
