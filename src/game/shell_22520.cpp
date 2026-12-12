// LP64 override for src/shell_22520.cpp (RVA 0x22520, ParseIt_GetFloat).
// Matches canonical LP64 ParseItSymbol layout (char *stringValue at +16,
// floatValue at +32, record pointer at +40, next at +56).
#include <string.h>

struct ParseItEntry {
    int type;
    const char *name;
    char *stringValue;
    int intValue;
    double floatValue;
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

extern "C" double __fastcall ParseIt_GetFloat(const ParseItContext *context,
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

    if (entry->type != 3 && entry->type != 2) {
        *status = -1;
        return g_parseItInvalidFloat;
    }

    *status = 0;
    return entry->floatValue;
}
