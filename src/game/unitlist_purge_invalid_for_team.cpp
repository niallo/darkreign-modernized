// Target: GOG 2.1.0.46 DKREIGN.EXE decoded [0x54010, 0x5409b) (139 bytes).
// Queue symbol: @UnitList_PurgeInvalidForTeam@8
// Unitlist.c helper: walks a UnitList and unlinks/recycles any node whose
// UnitId is invalid, whose unit does not belong to `team`, or whose unit lacks
// flag bit 0x2.

#include "unit.h"
#include "unit_id.h"
#include "unitlist_layout.h"

struct UnitListNode {
    UnitId id;
    UnitListNode *next;
};

extern "C" {
extern UnitListNode *g_unitListFreeList; // .data RVA 0x1d9e44

void __fastcall UnitList_PurgeInvalidForTeam(UnitList *list, int team)
{
    UnitListNode *node = list->head;
    UnitListNode *prev = 0;

    while (node != 0) {
        if (UnitId_IsValid(&node->id) &&
            node->id.unit->teamIndex == team &&
            (node->id.unit->flags & 2)) {
            prev = node;
            node = node->next;
        } else {
            UnitListNode *next = node->next;
            if (prev != 0) {
                prev->next = next;
            } else {
                list->head = next;
            }
            if (list->tail == node) {
                list->tail = prev;
            }
            UnitId_Clear(&node->id);
            node->next = g_unitListFreeList;
            g_unitListFreeList = node;
            node = next;
            list->count--;
        }
    }
}
}
