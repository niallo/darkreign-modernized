#include <stdlib.h>
#include <string.h>
#include "game_report.h"

#include "mlstring_table.h"

extern "C" {
extern MlstringTable *g_mlstringTables;
unsigned long __fastcall Crc_Update(unsigned long seed, const unsigned char *bytes, unsigned count);
int __cdecl Mlstring_CompareHash(const void *search, const void *item);
extern const char g_mlstringMissingFile[] = "D:\\Dev\\Projects\\DarkReign\\Mlstring.c";
extern const char g_mlstringMissingFormat[] = "No ML! (%08X) #define %s \"%s\"";
}

extern "C" const unsigned char *__fastcall Text_LookUp(
    const char *key, int reportMissing, const char *fallback) {
    // The comparator reads only the hash of the search key.
    MlstringEntry query;
    query.hash = Crc_Update(0, reinterpret_cast<const unsigned char *>(key), strlen(key));
    const MlstringEntry *entry = 0;
    for (const MlstringTable *table = g_mlstringTables; table && !entry; table = table->next) {
        entry = static_cast<const MlstringEntry *>(bsearch(&query, table->entries, table->count,
                                                          sizeof(MlstringEntry), Mlstring_CompareHash));
    }
    if (!entry && reportMissing) {
        g_reportFile = g_mlstringMissingFile;
        g_reportLine = 594;
        Game_Report(2, g_mlstringMissingFormat, query.hash, key, fallback);
    }
    if (entry)
        return entry->text;
    return reinterpret_cast<const unsigned char *>(fallback);
}
