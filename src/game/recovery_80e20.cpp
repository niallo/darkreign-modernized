extern "C" {
void __fastcall Save_RegisterPointer(void** slot, void* value, int typeId);
}

/* Retail RVA 0x80e20 (32 B) */
extern "C" void __fastcall Save_RegisterFsmEntry(void** entries) {
    for (int i = 0; i < 3; ++i) {
        Save_RegisterPointer(&entries[i], entries[i], 145);
    }
}
