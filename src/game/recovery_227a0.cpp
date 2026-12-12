// Retail RVA: 0x227a0 (size 40 B)
// Queue symbol: provisional_sub_227a0

extern "C" const unsigned char* __fastcall ParseIt_LookupRecordField(void* record, const char* fieldName);

extern "C" unsigned char __fastcall ParseIt_ReadByteField(void* record, const char* fieldName, int* outStatus) {
    const unsigned char* fieldData = ParseIt_LookupRecordField(record, fieldName);
    if (fieldData == 0) {
        *outStatus = -1;
        return 0xFF;
    }
    *outStatus = 0;
    return *fieldData;
}
