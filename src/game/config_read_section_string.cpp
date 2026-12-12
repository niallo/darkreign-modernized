#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <ctype.h>
#include "retail_strings.h"

extern "C" {
extern char g_configTextReadMode[];
extern char g_configOpenReadError[];
// Semantic aliases proposed for GOG 2.1.0.46 callees; original names unknown.
void __cdecl Utils_LogError(const char *format, ...); // RVA 0x3eda0
int __fastcall Utils_FindIniSection(FILE *stream, const char *section, long *endPosition); // RVA 0x3f5b0
char *__fastcall String_CopyBounded(char *destination, const char *source, unsigned capacity); // RVA 0xaafa0
void __fastcall String_TrimSpace(char *destination, const char *source); // RVA 0xab4b0
}

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x3f3f0,0x3f551).
// Former queue label: provisional_sub_3f3f0. No original function name established.
// ECX=path, EDX=section; key/output/capacity are stack arguments, RET 12.
// Preserve retail's open-stream leak when section lookup fails and its prefix
// key comparison. Do not add validation for zero capacity or failed ftell.
extern "C" int __fastcall Config_ReadSectionString(const char *path, const char *section,
    const char *key, char *output, unsigned capacity)
{
    FILE *stream = fopen(path, DR_STR(g_configTextReadMode, "rt"));
    if (!stream) {
        Utils_LogError(DR_STR(g_configOpenReadError, "Unable to open [%s] for read, [%s]."),
                           path, strerror(errno));
        return 0;
    }
    long endPosition;
    if (!Utils_FindIniSection(stream, section, &endPosition))
        return 0;
    unsigned keyLength = strlen(key);
    int found = 0;
    char line[256];
    do {
        if (!fgets(line, sizeof(line), stream))
            break;
        if (!_strnicmp(line, key, keyLength)) {
            found = 1;
            char *value = line + keyLength;
            while ((MB_CUR_MAX > 1 ? _isctype((unsigned char)*value, _SPACE)
                                  : _pctype[(unsigned char)*value] & _SPACE) && *value)
                ++value;
            if (*value == '=')
                ++value;
            String_CopyBounded(output, value, capacity);
            String_TrimSpace(output, output);
        }
    } while (ftell(stream) < endPosition && !found);
    fclose(stream);
    return found;
}

extern "C" {
extern char g_configTextReadMode[] = "rt";
extern char g_configOpenReadError[] = "Unable to open [%s] for read, [%s].";
}
// Pinned VC4.2 output caches the _isctype IAT address while retail caches
// __p__pctype; deployed CRT import addresses are invariant during this call.
