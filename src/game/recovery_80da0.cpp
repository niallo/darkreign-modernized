/*
 * Recovery unit for retail RVA 0x80da0 (17 bytes, [0x80da0, 0x80db1)).
 * Queue symbol: @Save_RegisterCpPriorityLevel@4
 */

struct CpPriorityRecord {
    int pad00;
    int pad04;
    int pad08;
    void *priorityPtr;
};

extern "C" {
void __fastcall Save_RegisterPointer(void **slot, void *value, int tag);
void __fastcall Save_RegisterCpPriorityLevel(CpPriorityRecord *record);
}

void __fastcall Save_RegisterCpPriorityLevel(CpPriorityRecord *record) {
    Save_RegisterPointer(&record->priorityPtr, record->priorityPtr, 0x87);
}
