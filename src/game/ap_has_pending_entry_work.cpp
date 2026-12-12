// Auto-production pending-work query (GOG 2.1.0.46 DKREIGN.EXE
// [0x37380, 0x373dd), 93 bytes; symbol @Ap_HasPendingEntryWork@4,
// source unit ap.c).
//
// Returns 1 if the local view team's AP entry for unitTypeId has allpaused set,
// primarypaused set, or a non-empty pausedlist (pausedlist->count > 0);
// otherwise returns 0.
//
// Compiler profile: vc42-squad.

#include "ap_entry.h"

extern "C" int __fastcall Ap_HasPendingEntryWork(int unitTypeId) {
    if (g_apEntries[g_viewTeam][unitTypeId].allpaused) {
        return 1;
    }
    if (g_apEntries[g_viewTeam][unitTypeId].primarypaused) {
        return 1;
    }
    if (g_apEntries[g_viewTeam][unitTypeId].pausedlist &&
        g_apEntries[g_viewTeam][unitTypeId].pausedlist->count > 0) {
        return 1;
    }
    return 0;
}
