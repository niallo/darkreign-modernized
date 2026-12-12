// LP64 override for src/unit_22490.cpp (RVA 0x22490, ParseIt_GetInt).
// Matches ParseItSymbol layout in src/parse_it_parse_define.cpp / src/shell_22650.cpp
// where +0x10 is char *stringValue (8 bytes on LP64, not int).
#include <string.h>

struct ParseItEntry {
    int type;
    const char *name;
    char *stringValue;
    int intValue;
    double floatValue;
    int reserved18[3];
    ParseItEntry *next;
};

struct ParseItContext {
    int reserved00;
    ParseItEntry *entries;
};

extern "C" int __fastcall ParseIt_GetInt(const ParseItContext *context,
                                         const char *name,
                                         int *status) {
    const ParseItEntry *entry = context->entries;
    int found = 0;

    while (!found && entry != 0) {
        found = (strcmp(name, entry->name) == 0);
        if (!found) {
            entry = entry->next;
        }
    }

    if (entry == 0) {
        *status = -1;
        return -1;
    }

    if (entry->type != 1) {
        *status = -1;
        return -1;
    }

    *status = 0;
    return entry->intValue;
}
