/*
 * Recovery unit for retail RVA 0x6c170 (20 bytes, [0x6c170, 0x6c184)).
 * Queue symbol: @Part_AllocateId@0
 */

extern "C" {
extern int g_nextPartId;

void __fastcall Debug_RecordCaller(void);
int __fastcall Part_AllocateId(void);
}

int __fastcall Part_AllocateId(void) {
    int id;
    Debug_RecordCaller();
    id = g_nextPartId;
    g_nextPartId = id + 1;
    return id;
}
