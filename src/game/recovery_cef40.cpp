// Port LP64 override for src/recovery_cef40.cpp (SquadGroup_PublishToTeamLists).
// Uses canonical LP64 g_teamData[team].unknown254 + 0x0c/0x10 (i386 +0x260/+0x264)
// instead of detached 32-bit 0x274-stride g_teamAlertStates, and canonical unit.h.
#include "team_data.h"
#include "unit.h"

struct UnitListNode {
    SquadMember *unit;
    int id;
    UnitListNode *next;
};

struct UnitList {
    unsigned count;
    UnitListNode *head;
    UnitListNode *tail;
};

struct UnitIdNode {
    SquadMember *unit;
    int id;
    UnitIdNode *next;
};

struct UnitIdList {
    int count;
    UnitIdNode *head;
};

struct SquadGroup {
    unsigned char unknown00[6];
    unsigned char teamIndex; // +0x06
    unsigned char unknown07;
    UnitIdList members;      // +0x08
};

extern "C" {
extern UnitList g_fileRecordLists1[9];   // RVA 0x317830
extern UnitList g_fileRecordLists2[9];   // RVA 0x3178a0

void __fastcall UnitIdList_ResolveForTeam(UnitIdList *list, int teamId);
unsigned __fastcall UnitList_AppendList(UnitList *dest, const UnitList *source);
void __fastcall UnitList_Reset(UnitList *list);
void __fastcall UnitList_Append(UnitList *list, SquadMember *unit, int id);
int __fastcall UnitId_IsValid(UnitListNode *node);

void __fastcall SquadGroup_PublishToTeamLists(SquadGroup *group) {
    UnitIdList_ResolveForTeam(&group->members, group->teamIndex);

    UnitList_AppendList(&g_fileRecordLists1[group->teamIndex], (const UnitList *)&group->members);
    unsigned team = group->teamIndex;

    UnitList *filtered = &g_fileRecordLists2[team];
    UnitList_Reset(filtered);

    int gate0 = *reinterpret_cast<int *>(g_teamData[team].unknown254 + 0x0c);
    int gate1 = *reinterpret_cast<int *>(g_teamData[team].unknown254 + 0x10);
    if (gate0 != 0 && gate1 == 0)
        return;

    for (UnitListNode *node = g_fileRecordLists1[team].head; node != 0; node = node->next) {
        if (UnitId_IsValid(node) && node->unit->teamIndex == team && (node->unit->flags & 0x80))
            UnitList_Append(filtered, node->unit, node->id);
    }
}
}
