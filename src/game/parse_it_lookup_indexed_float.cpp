// GOG 2.1.0.46 DKREIGN.EXE RVA [0x22810, 0x2284b) (59 bytes).
// Queue/legacy binding: @provisional_sub_22810@12 (proposed rename: @ParseIt_LookupIndexedFloat@12).
// Looks up a float field in a ParseIt record via ParseIt_LookupRecordField (RVA 0x1f020),
// writing 0 to *status on hit or -1 and returning -1.0f on miss.

#include <string.h>

extern "C" {
extern const double g_parseItInvalidFloat;
void *__fastcall ParseIt_LookupRecordField(void *parser, const char *key);

float __fastcall ParseIt_LookupIndexedFloat(void *parser, const char *key, int *status) {
    void *field = ParseIt_LookupRecordField(parser, key);
    if (field == 0) {
        *status = -1;
        return static_cast<float>(g_parseItInvalidFloat);
    }
    float value;
    memcpy(&value, field, sizeof(value));
    *status = 0;
    return value;
}
}
