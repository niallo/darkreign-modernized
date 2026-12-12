// LP64 override for src/unit_225c0.cpp (RVA 0x225c0, ParseIt_GetDouble).
// Matches canonical LP64 ParseItSymbol layout (char *stringValue at +16,
// doubleValue at +32, record pointer at +40, next at +56).
#include <string.h>

struct ParseItEntry {
    int type;
    const char *name;
    char *stringValue;
    int intValue;
    double doubleValue;
    void *record;
    int entryCount;
    int unused20;
    ParseItEntry *next;
};

struct ParseItContext {
    int reserved00;
    ParseItEntry *entries;
};

extern "C" const double g_parseItInvalidFloat;

extern "C" double __fastcall ParseIt_GetDouble(const ParseItContext *context,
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
        return g_parseItInvalidFloat;
    }

    if (entry->type != 3) {
        *status = -1;
        return g_parseItInvalidFloat;
    }

    *status = 0;
    return entry->doubleValue;
}
