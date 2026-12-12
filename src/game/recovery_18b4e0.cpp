/* GOG 2.1.0.46 DKREIGN.EXE RVA 0x18b4e0..0x18b4f5 (21 bytes).
 * Queue provenance: provisional_sub_18b4e0. Semantic name is reconstructed.
 * Wrapper that stores a pointer in a local slot and releases it via Game_FreeSlot.
 */

extern "C" void __fastcall Game_FreeSlot(void **slot);

extern "C" void __fastcall Game_FreePointer(void *ptr) {
    void *slot = ptr;
    Game_FreeSlot(&slot);
}
