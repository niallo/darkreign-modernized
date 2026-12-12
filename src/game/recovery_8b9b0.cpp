// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x8b9b0, 0x8ba0d) (93 bytes), queue symbol provisional_sub_8b9b0.
// Profile: vc42-squad.

extern "C" {
void __fastcall Save_RegisterPointer(void *slot, void *target, int flags); // RVA 0x8e250 (@Save_RegisterPointer@12)
void __fastcall Save_RegisterBlock(int flags, void *ptr, int kind, int size); // RVA 0x8e300 (@Save_RegisterBlock@16)
}

extern "C" void __fastcall Save_RegisterPointerArray(void **rows, int rowElements, int rowCount)
{
    if (rows != 0) {
        for (int i = 0; i < rowCount; ++i) {
            Save_RegisterPointer(&rows[i], rows[i], 1);
            Save_RegisterBlock(0, rows[i], 3, rowElements * 4);
        }
        Save_RegisterBlock(0, rows, 1, rowCount * 4);
    }
}
