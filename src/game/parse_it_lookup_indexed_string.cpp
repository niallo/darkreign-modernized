// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x228a0, 0x228ee) (78 bytes).
// Existing binding symbol: @ParseIt_LookupIndexedString@16 (also legacy @provisional_sub_228a0@16).
// Looks up a record field via ParseIt_LookupRecordField (RVA 0x1f020).
// If not found, writes -1 to *outStatus and returns NULL; otherwise copies the
// NUL-terminated string into outBuffer via strncpy, writes 0 to *outStatus, and returns outBuffer.

#include <string.h>

struct ParseItParser;

extern "C" char *__fastcall ParseIt_LookupRecordField(ParseItParser *parser, const char *key);

extern "C" char *__fastcall ParseIt_LookupIndexedString(
    ParseItParser *parser,
    const char *key,
    int *outStatus,
    char *outBuffer)
{
    char *field = ParseIt_LookupRecordField(parser, key);
    if (!field) {
        *outStatus = -1;
        return 0;
    }
    strncpy(outBuffer, field, strlen(field) + 1);
    *outStatus = 0;
    return outBuffer;
}
