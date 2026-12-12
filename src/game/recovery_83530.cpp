// Retail RVA 0x83530 (29 B, [0x83530, 0x8354d)), profile vc42-squad.
// Legacy bindings: @provisional_83530@4, @provisional_call_83530@4.

extern "C" void __fastcall Save_RegisterPointer(void **slot, void *value, int saveType);

extern "C" void __fastcall Save_RegisterPointerPair(void **pair) {
    Save_RegisterPointer(pair + 1, pair[1], 0x2e);
    Save_RegisterPointer(pair, pair[0], 0x2e);
}
