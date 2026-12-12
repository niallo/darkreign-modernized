#ifndef DR_AP_ENTRY_H
#define DR_AP_ENTRY_H

// Shared auto-production (AP) entry table declarations recovered from
// GOG 2.1.0.46 DKREIGN.EXE (ap.c).
//
// Additive header: existing AP translation units (including pinned behavioral
// anchor src/ap_rebuild_primary.cpp at 0x35ed0) remain untouched to preserve
// their reviewed VC4.2 object digests.

#include "building_id.h"
#include "genllist_types.h"

#ifdef __cplusplus
extern "C" {
#endif

// 28-byte per-(team, unitType) auto-production state entry (200 entries/team).
typedef struct ApEntry {
    BuildId building;      // +0x00 (8 B): primary building reference
    GenList *upflist;      // +0x08 (4 B): unit-producing facility list
    int usersetprimary;    // +0x0c (4 B): user-designated primary flag
    int allpaused;         // +0x10 (4 B): all-buildings paused flag
    int primarypaused;     // +0x14 (4 B): primary-building paused flag
    GenList *pausedlist;   // +0x18 (4 B): per-building paused list (GenList::count at +0x0c)
} ApEntry;

// .bss RVA 0x332fc0: ApEntry[teams][200] (stride 28 B per unit type, 5600 B per team).
extern ApEntry g_apEntries[][200];

// .bss RVA 0x34d664: local view team index.
extern int g_viewTeam;

// RVA 0x37380 (93 B, [0x37380, 0x373dd)): returns 1 if the view team's
// AP entry for unitTypeId has allpaused, primarypaused, or a non-empty
// pausedlist (pausedlist->count > 0), else 0.
int __fastcall Ap_HasPendingEntryWork(int unitTypeId);

#ifdef __cplusplus
}
#endif

#endif // DR_AP_ENTRY_H
