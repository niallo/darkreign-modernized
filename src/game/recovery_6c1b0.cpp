/*
 * Recovery unit for retail RVA 0x6c1b0 (20 bytes, [0x6c1b0, 0x6c1c4)).
 * Legacy queue symbol: @f_6c1b0@0 -> semantic name @Part_RegisterNextIdSave@0
 */

extern "C" {
extern int g_nextPartId;

void __fastcall Save_RegisterBlock(int count, void *ptr, int kind, int size);
void __fastcall Part_RegisterNextIdSave(void);
}

void __fastcall Part_RegisterNextIdSave(void) {
    Save_RegisterBlock(1, &g_nextPartId, 3, 4);
}
