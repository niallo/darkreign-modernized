// LP64 override for src/recovery_37710.cpp (ActionPoint_GetEntryValue, RVA 0x37710).
// Returns 64-bit GenList* (upflist) from canonical 48-byte LP64 g_apEntries[row][col].

#include "building_id.h"
#include "genllist_types.h"

struct ApEntry {
    BuildId primary;
    GenList *upflist;
    int userSetPrimary;
    int allPaused;
    int primaryPaused;
    GenList *pausedList;
};

extern "C" {
extern ApEntry g_apEntries[9][200];

GenList *__fastcall ActionPoint_GetEntryValue(int row, int col) {
    return g_apEntries[row][col].upflist;
}
}
