// LP64 override for src/aibuild_clear_owner.cpp (RVA 0x4f460).
// Clears the 8-byte accounts pointer at +240 and all five 40-byte LinkLists
// at +648..+847 (matching AITEAM_LP64_*).
#include "aibuild_team_lp64.h"
#include "linklist.h"
#include <stddef.h>

typedef LinkList ProvisionalList;
struct ProvisionalOwner {
    int index;
    unsigned char unknown04[AITEAM_LP64_ACCOUNTS - 4];
    void *pending;
    unsigned char unknownf8[AITEAM_LP64_UNASSIGNED_CCS - (AITEAM_LP64_ACCOUNTS + 8)];
    ProvisionalList first, second, third, pair[2];
};

#ifdef DR_PORT_LP64
static_assert(offsetof(ProvisionalOwner, pending) == AITEAM_LP64_ACCOUNTS, "LP64 accounts/pending");
static_assert(offsetof(ProvisionalOwner, first) == AITEAM_LP64_UNASSIGNED_CCS, "LP64 first");
static_assert(offsetof(ProvisionalOwner, second) == AITEAM_LP64_UNASSIGNED_TRANSPORTS, "LP64 second");
static_assert(offsetof(ProvisionalOwner, third) == AITEAM_LP64_ASSIGNED_TRANSPORTS, "LP64 third");
static_assert(offsetof(ProvisionalOwner, pair) == AITEAM_LP64_RESOURCE_BUILDINGS_0, "LP64 pair");
#endif

extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
void __fastcall Game_FreeSlot(void **);
void __fastcall List_Clear(ProvisionalList *);
void __cdecl Game_Report(int, const char *, ...);
extern const char ownerClearCondition[], ownerClearPath[], ownerClearReportPath[], ownerClearMessage[];
extern int ownerClearStates[];
extern void *g_aibuildConstructionCounts[];
extern const char *g_reportFile;
extern int g_reportLine;

void __fastcall provisional_sub_4f460(ProvisionalOwner *owner) {
    if (!owner) Game_Assert(5027, ownerClearPath, ownerClearCondition);
    int index = owner->index;
    owner->pending = 0;
    if (ownerClearStates[index] != 1) {
        g_reportFile = ownerClearReportPath;
        g_reportLine = 621;
        Game_Report(1, ownerClearMessage);
    } else {
        Game_FreeSlot(&g_aibuildConstructionCounts[index]);
        ownerClearStates[index] = 0;
    }
    List_Clear(&owner->first);
    List_Clear(&owner->second);
    List_Clear(&owner->third);
    for (int i = 0; i < 2; ++i) List_Clear(&owner->pair[i]);
}
}
