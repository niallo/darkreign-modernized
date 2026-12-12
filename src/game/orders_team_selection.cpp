// LP64 override for src/orders_team_selection.cpp.
// Uses canonical LP64 FileRecord, SquadMember, and TeamData layouts instead of
// i386 byte-offset overlays.

#include "dr_types.h"
#include "file_record.h"
#include "orders_payload_views.h"
#include "team_data_full.h"
#include "unit.h"
#include "unit_id.h"
#include "unitlist.h"
#include "unitlist_layout.h"

struct UnitListNode {
    UnitId id;
    UnitListNode *next;
};

struct UnitListIterator {
    unsigned char storage[64];
};

struct TeamMovePayload {
    unsigned char preserveFormation;
    unsigned char pad01;
    unsigned short x;
    unsigned short y;
};

extern "C" {
extern UnitList g_fileRecordLists1[9], g_fileRecordLists2[9];
void __fastcall provisional_sub_6b7d0(UnitListIterator *, UnitList *);
SquadMember *__fastcall provisional_Iterate_06b7e0(UnitListIterator *);
void __fastcall provisional_sub_a0e40(SquadMember *);
void __fastcall provisional_Unitact_c_routine_at_0xa1530(UnitList *, int, int, int, int);

void __fastcall Orders_MoveTeamSelection(FileRecord *order)
{
    int team = order->flags;
    const TeamMovePayload *payload = &ORDERS_PAYLOAD(const TeamMovePayload, order);
    UnitListIterator iterator;
    provisional_sub_6b7d0(&iterator, &g_fileRecordLists2[team]);
    SquadMember *unit;
    while ((unit = provisional_Iterate_06b7e0(&iterator)) != 0) {
        if (unit->order == 18) {
            provisional_sub_a0e40(unit);
        }
        unit->queuedOrderType = 0;
    }
    provisional_Unitact_c_routine_at_0xa1530(
        &g_fileRecordLists2[team],
        payload->x,
        payload->y,
        payload->preserveFormation,
        team);
}

void __fastcall Orders_RebuildTeamSelection(int team)
{
    UnitList *selected = &g_fileRecordLists2[team];
    UnitList_Reset(selected);
    if (g_teamData[team].minimapRestricted && !g_teamData[team].minimapRestrictionBypass) {
        return;
    }
    for (UnitListNode *node = g_fileRecordLists1[team].head; node; node = node->next) {
        if (UnitId_IsValid(&node->id) && node->id.unit->teamIndex == team &&
            (node->id.unit->flags & 0x80)) {
            UnitList_Append(selected, (dr_uptr)node->id.unit, node->id.id);
        }
    }
}
}
