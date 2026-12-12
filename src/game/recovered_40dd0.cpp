// LP64 override for src/recovered_40dd0.cpp (TextTable_Lookup / provisional_sub_40dd0).
// Uses a native "Undefined" fallback string.

#include <stdlib.h>
#include <string.h>
#include "game_report.h"

struct MlstringEntry {
    const char *key;
    unsigned long hash;
    const unsigned char *text;
};
struct MlstringTable {
    unsigned char unknown00[4];
    unsigned count;
    unsigned char unknown08[4];
    MlstringEntry *entries;
    MlstringTable *next;
};
extern "C" {
MlstringTable *g_mlstringTables = {};
unsigned long __fastcall Crc_Update(unsigned long, const unsigned char *, unsigned);
int __cdecl Mlstring_CompareHash(const void *, const void *);
char *__fastcall String_CopyBounded(char *, const char *, unsigned);
extern const char mlCopyFile[], mlCopyMissing[];
}

static const char g_lp64MlDefaultText[] = "Undefined";

static inline const MlstringEntry *FindMlstringEntry(const MlstringEntry &query) {
    const MlstringEntry *entry = 0;
    for (const MlstringTable *table = g_mlstringTables; table && !entry; table = table->next) {
        entry = static_cast<const MlstringEntry *>(bsearch(&query, table->entries, table->count,
                                                          sizeof(MlstringEntry), Mlstring_CompareHash));
    }
    return entry;
}

extern "C" unsigned __fastcall provisional_sub_40dd0(
    const char *key, char *destination, int capacity, int reportMissing) {
    MlstringEntry query;
    query.hash = Crc_Update(0, reinterpret_cast<const unsigned char *>(key), strlen(key));
    const MlstringEntry *entry = FindMlstringEntry(query);
    if (entry) {
        String_CopyBounded(destination, reinterpret_cast<const char *>(entry->text), capacity);
    } else {
        String_CopyBounded(destination, g_lp64MlDefaultText, capacity);
        if (reportMissing) {
            g_reportFile = mlCopyFile;
            g_reportLine = 543;
            Game_Report(2, mlCopyMissing, query.hash, key);
        }
    }
    return entry != 0;
}
