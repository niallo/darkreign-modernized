// LP64 override for src/recovery_40ea0.cpp (Mlstring_LookUp).
// Uses a native "Undefined" fallback string.

#include <stdlib.h>
#include <string.h>
#include "game_report.h"
#include "retail_strings.h"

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
extern MlstringTable *g_mlstringTables;
extern const char g_mlstringLookUpSourcePath[];
extern const char g_mlstringMissingNoFallbackFormat[];
unsigned long __fastcall Crc_Update(unsigned long seed, const unsigned char *bytes, unsigned count);
int __cdecl Mlstring_CompareHash(const void *search, const void *item);
}

static const unsigned char g_lp64MlDefaultTextBytes[] = "Undefined";

extern "C" const unsigned char *__fastcall Mlstring_LookUp(const char *key, int reportMissing) {
    MlstringEntry query;
    query.hash = Crc_Update(0, reinterpret_cast<const unsigned char *>(key), strlen(key));
    const MlstringEntry *entry = 0;
    for (const MlstringTable *table = g_mlstringTables; table && !entry; table = table->next) {
        entry = static_cast<const MlstringEntry *>(bsearch(&query, table->entries, table->count,
                                                          sizeof(MlstringEntry), Mlstring_CompareHash));
    }
    if (!entry && reportMissing) {
        g_reportFile = DR_STR(g_mlstringLookUpSourcePath, "D:\\Dev\\Projects\\DarkReign\\Mlstring.c");
        g_reportLine = 569;
        Game_Report(2, DR_STR(g_mlstringMissingNoFallbackFormat, "No ML! (%08X) #define %s"), query.hash, key);
    }
    if (entry)
        return entry->text;
    return g_lp64MlDefaultTextBytes;
}
