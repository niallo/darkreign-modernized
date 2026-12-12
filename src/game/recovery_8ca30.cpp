// Retail RVA 0x8ca30 (21 bytes), queue symbol: @Vortex_DestroyNode@4

extern "C" void __fastcall Game_FreeSlot(void **slotPtr);

extern "C" void __fastcall Vortex_DestroyNode(void *node) {
    Game_FreeSlot(&node);
}
