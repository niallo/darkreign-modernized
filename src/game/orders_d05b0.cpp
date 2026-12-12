#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE decoded [0xd05b0, 0xd063d) (141 bytes).
// Queue symbol: provisional_sub_d05b0.
// Rebuilds each team's secondary unit list (g_fileRecordLists2[team]) from
// g_fileRecordLists1[team] for teams without an active minimap restriction
// (or with bypass enabled), keeping valid units owned by that team with the
// controllable flag (0x80) set.

#include "team_data_full.h"
#include "unit_full.h"
#include "unit_id.h"
#include "unitlist.h"
#include "unitlist_layout.h"

struct UnitListNode {
    UnitId id;
    UnitListNode *next;
};

extern "C" {
extern UnitList g_fileRecordLists1[9];
extern UnitList g_fileRecordLists2[9];

void __fastcall Orders_RebuildTeamUnitLists()
{
    for (int team = 0; team < 9; ++team) {
        UnitList_Reset(&g_fileRecordLists2[team]);

        if (!g_teamData[team].minimapRestricted || g_teamData[team].minimapRestrictionBypass) {
            for (UnitListNode *node = g_fileRecordLists1[team].head; node != 0; node = node->next) {
                if (UnitId_IsValid(&node->id)) {
                    Unit *unit = node->id.unit;
                    if (unit->teamIndex == team && (unit->flags & 0x80)) {
                        UnitList_Append(&g_fileRecordLists2[team],
                                        reinterpret_cast<dr_uptr>(unit),
                                        static_cast<unsigned>(node->id.id));
                    }
                }
            }
        }
    }
}
}
