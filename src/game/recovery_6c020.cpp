#include "dr_types.h"
// Recovery of RVA 0x6c020 (121 bytes) — TeamUnitIterator_SeekFirst (queue symbol: provisional_sub_6c020)
// Advances a team-filtered iterator to the first non-null team list head (g_teamData[team]+0xf8)
// matching the ownerTeam's relationship bitmask across teams 0..8.

#include <stddef.h>

struct TeamUnitTableEntry {
    unsigned char head00[0x20];
    int relationships[9];         // +0x20
#ifdef DR_PORT_LP64
    unsigned char mid44[272 - 0x44];
    void *unitListHead;           // +0xf8 (LP64: 272)
    unsigned char tailfc[904 - 280];
#else
    unsigned char mid44[0xb4];
    void *unitListHead;           // +0xf8 (base 0x3611a0 + 0xf8 = 0x361298)
    unsigned char tailfc[0x178];
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(TeamUnitTableEntry) == 904, "TeamUnitTableEntry LP64 stride");
#endif

DR_I386_SIZE_CHECK(DR_TeamUnitTableEntrySizeCheck, sizeof(TeamUnitTableEntry) == 0x274);
DR_I386_SIZE_CHECK(DR_TeamUnitTableRelCheck, offsetof(TeamUnitTableEntry, relationships) == 0x20);
DR_I386_SIZE_CHECK(DR_TeamUnitTableHeadCheck, offsetof(TeamUnitTableEntry, unitListHead) == 0xf8);

struct TeamUnitIterator {
    int reserved00;    // +0x00
    int ownerTeam;     // +0x04
    int relationMask;  // +0x08
    int teamIndex;     // +0x0c
    void *current;     // +0x10
};

extern "C" {
extern TeamUnitTableEntry g_teamData[9]; // RVA 0x3611a0 (_g_teamData)

void __fastcall TeamUnitIterator_SeekFirst(TeamUnitIterator *iter)
{
    iter->current = g_teamData[iter->teamIndex].unitListHead;
    while (iter->current == 0) {
        iter->teamIndex++;
        if (iter->teamIndex >= 9 || iter->relationMask == 0) {
            iter->current = 0;
            return;
        }
        if (g_teamData[iter->ownerTeam].relationships[iter->teamIndex] & iter->relationMask) {
            iter->current = g_teamData[iter->teamIndex].unitListHead;
        }
    }
}
}
