// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x227d0, 0x22804) (52 bytes).
// Existing binding symbol: @ParseIt_LookupIndexedInt@12 (also legacy @provisional_sub_227d0@12).
// Looks up a record field via ParseIt_LookupRecordField (RVA 0x1f020).
// If not found, writes -1 to *outStatus and returns -1; otherwise writes 0
// to *outStatus and returns the 32-bit integer stored at the resolved field.

#include <string.h>

struct ParseItParser;

extern "C" char *__fastcall ParseIt_LookupRecordField(ParseItParser *parser, const char *key);

extern "C" int __fastcall ParseIt_LookupIndexedInt(ParseItParser *parser, const char *key, int *outStatus) {
    int value;
    char *field = ParseIt_LookupRecordField(parser, key);
    if (!field) {
        *outStatus = -1;
        return -1;
    }
    memcpy(&value, field, sizeof(int));
    *outStatus = 0;
    return value;
}
