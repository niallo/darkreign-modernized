// LP64 override for src/recovery_ce1c0.cpp (UnitList_GetAveragePosition, RVA 0xce1c0).
// Uses canonical LP64 SquadMember (unit.h) and UnitList (unitlist_layout.h).

#include "unit.h"
#include "unit_id.h"
#include "unitlist_layout.h"

struct UnitListPosNode {
    UnitId id;
    UnitListPosNode *next;
};

extern "C" {
void __fastcall UnitList_GetAveragePosition(UnitList *list, int *outX, int *outY) {
    *outY = 0;
    *outX = 0;

    if (list->count != 0) {
        UnitListPosNode *node = reinterpret_cast<UnitListPosNode *>(list->head);
        while (node != 0) {
            SquadMember *u = UnitId_GetUnit(&node->id);
            if (u) {
                *outX += u->x;
                *outY += u->y;
            }
            node = node->next;
        }
        *outX /= (int)list->count;
        *outY /= (int)list->count;
    }
}
}
