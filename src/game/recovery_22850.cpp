/*
 * Recovery unit for retail RVA 0x22850 (size 67 bytes).
 * Queue symbol: provisional_sub_22850
 * Semantic name: ParseIt_GetRecordDouble
 */

extern "C" {
void *__fastcall ParseIt_LookupRecordField(void *record, const char *fieldName);
extern double g_parseItInvalidFloat;
}

extern "C" double __fastcall ParseIt_GetRecordDouble(
    void *record,
    const char *fieldName,
    int *status) {
    double value;
    void *field = ParseIt_LookupRecordField(record, fieldName);
    if (field == 0) {
        *status = -1;
        return g_parseItInvalidFloat;
    }
    value = *(const double *)field;
    *status = 0;
    return value;
}
