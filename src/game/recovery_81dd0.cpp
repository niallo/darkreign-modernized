// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE
// Target: RVA 0x81dd0 (52 bytes), queue symbol provisional_sub_81dd0

struct SaveUnitRef {
    void *ptr;
    unsigned int id;
};

extern "C" {
extern unsigned int g_saveFlags;
int __fastcall UnitId_IsValid(SaveUnitRef *entry);
void __fastcall Save_RegisterPointer(void *slotAddr, void *targetPtr, int typeTag);
}

extern "C" void __fastcall Save_RegisterUnitRefArray(SaveUnitRef *entries) {
    int remaining = 1000;
    do {
        if (g_saveFlags & 2) {
            UnitId_IsValid(entries);
        }
        Save_RegisterPointer(entries, entries->ptr, 0x20);
        entries++;
        remaining--;
    } while (remaining != 0);
}
