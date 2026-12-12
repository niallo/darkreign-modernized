extern "C" {
void __fastcall Save_RegisterPointer(void** slot, void* value, int typeId);
}

/* Retail RVA 0x80dd0 (29 B) */
extern "C" void __fastcall Save_RegisterConstructionProgram(void** entries) {
    for (int i = 0; i < 32; ++i) {
        Save_RegisterPointer(&entries[i], entries[i], 126);
    }
}
