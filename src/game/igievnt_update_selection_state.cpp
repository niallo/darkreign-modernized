// LP64 override for src/igievnt_update_selection_state.cpp (Igievnt_UpdateSelectionState, RVA 0xab8d0).
// Uses canonical LP64 SquadMember (unit_state.h) so both primary order (+112/+128)
// and saved pendingOrder (+196/+212) match unitact_repair_rearm.cpp and recovered_a3790.cpp.

#include <stddef.h>
#include <string.h>
#include "unit_state.h"
#include "unit_type.h"

#ifdef DR_PORT_LP64
static_assert(offsetof(SquadMember, flags) == 32, "SquadMember::flags LP64 offset");
static_assert(offsetof(SquadMember, order) == 112, "SquadMember::order LP64 offset");
static_assert(offsetof(SquadMember, destinationX) == 128, "SquadMember::destinationX LP64 offset");
static_assert(offsetof(SquadMember, pendingOrder) == 196, "SquadMember::pendingOrder LP64 offset");
static_assert(offsetof(SquadMember, tenacity) == 284, "SquadMember::tenacity LP64 offset");
static_assert(offsetof(SquadMember, autonomy) == 288, "SquadMember::autonomy LP64 offset");
static_assert(offsetof(SquadMember, selfPreservation) == 292, "SquadMember::selfPreservation LP64 offset");
static_assert(offsetof(SquadMember, specialMode) == 332, "SquadMember::specialMode LP64 offset");
#endif

static inline int unitSecondaryOrder(const SquadMember *u) {
    int ord = 0;
    memcpy(&ord, u->pendingOrder, sizeof(ord));
    return ord;
}

static inline int unitSecondaryOrderParam(const SquadMember *u) {
    int param = 0;
    const size_t paramOffset = offsetof(SquadMember, destinationX) - offsetof(SquadMember, order);
    memcpy(&param, u->pendingOrder + paramOffset, sizeof(param));
    return param;
}

struct SelectionListIterator {
    int mode;
    void *current;
    unsigned char reserved[0x40 - 8];
};

extern "C" {
int __fastcall provisional_sub_419a0(SquadMember *unit);
void __fastcall provisional_sub_6b7d0(SelectionListIterator *iter, const void *list);
SquadMember *__fastcall provisional_Iterate_06b7e0(SelectionListIterator *iter);

extern unsigned char g_igiSelectedUnits[];                     // RVA 0x343cfc: selected unit list
extern SquadMember *g_igiSelectedUnit;          // RVA 0x343d80: primary selected unit
extern unsigned char igi_343da4;                     // RVA 0x343da4: all selected have (type->flags & 6)
extern unsigned char igi_343daa;                     // RVA 0x343daa: all selected have flags.phased

UnitType *g_igiSelectionCommonType = {};           // RVA 0x343d94
extern int g_igiSelectionBehaviorA;                  // RVA 0x343d98
extern int g_igiSelectionBehaviorB;                  // RVA 0x343d9c
extern int g_igiSelectionBehaviorC;                  // RVA 0x343da0
extern unsigned char g_igiSelectionHasNonState2;     // RVA 0x343da5
extern unsigned char g_igiSelectionHasSpecialMode;   // RVA 0x343da6
extern unsigned char g_igiSelectionCanMorph;         // RVA 0x343da7
extern unsigned char g_igiSelectionAnyPhased;        // RVA 0x343da8
extern unsigned char g_igiSelectionHasFlag25;        // RVA 0x343da9
extern unsigned char g_igiSelectionCommonOrderParam; // RVA 0x343dab

void __fastcall Igievnt_UpdateSelectionState(void)
{
    SelectionListIterator iter;
    SquadMember *unit;

    if (!g_igiSelectedUnit) {
        g_igiSelectionCommonType = 0;
        g_igiSelectionBehaviorA = 3;
        g_igiSelectionBehaviorB = 3;
        g_igiSelectionBehaviorC = 3;
        igi_343da4 = 0;
        g_igiSelectionHasNonState2 = 0;
        g_igiSelectionHasSpecialMode = 0;
        g_igiSelectionCanMorph = 0;
        g_igiSelectionAnyPhased = 0;
        g_igiSelectionHasFlag25 = 0;
        igi_343daa = 0;
        g_igiSelectionCommonOrderParam = 3;
        return;
    }

    g_igiSelectionCommonType = g_igiSelectedUnit->type;
    g_igiSelectionBehaviorA = g_igiSelectedUnit->tenacity;
    g_igiSelectionBehaviorB = g_igiSelectedUnit->autonomy;
    g_igiSelectionBehaviorC = g_igiSelectedUnit->selfPreservation;
    g_igiSelectionHasNonState2 = 0;
    if (!(g_igiSelectedUnit->type->flags & 6))
        igi_343da4 = 0;
    else
        igi_343da4 = 1;

    g_igiSelectionHasSpecialMode = 0;
    g_igiSelectionCanMorph = 0;
    g_igiSelectionAnyPhased = 0;
    g_igiSelectionHasFlag25 = 0;
    igi_343daa = (unsigned char)((g_igiSelectedUnit->flags >> 3) & 1u);

    if (g_igiSelectedUnit->order == 0x12) {
        g_igiSelectionCommonOrderParam = (unsigned char)g_igiSelectedUnit->destinationX;
    } else if (unitSecondaryOrder(g_igiSelectedUnit) == 0x12) {
        g_igiSelectionCommonOrderParam = (unsigned char)unitSecondaryOrderParam(g_igiSelectedUnit);
    } else {
        g_igiSelectionCommonOrderParam = 3;
    }

    provisional_sub_6b7d0(&iter, g_igiSelectedUnits);
    while ((unit = provisional_Iterate_06b7e0(&iter)) != 0) {
        if (unit->type != g_igiSelectionCommonType)
            g_igiSelectionCommonType = 0;
        if (unit->tenacity != g_igiSelectionBehaviorA)
            g_igiSelectionBehaviorA = 3;
        if (unit->autonomy != g_igiSelectionBehaviorB)
            g_igiSelectionBehaviorB = 3;
        if (unit->selfPreservation != g_igiSelectionBehaviorC)
            g_igiSelectionBehaviorC = 3;
        if (unit->field08 != 2)
            g_igiSelectionHasNonState2 = 1;
        if (!(unit->type->flags & 6))
            igi_343da4 = 0;
        if (unit->specialMode == 2 || unit->specialMode == 3)
            g_igiSelectionHasSpecialMode = 1;
        if ((unit->type->flags & 0x20000000u) && provisional_sub_419a0(unit))
            g_igiSelectionCanMorph = 1;
        if ((unit->flags & 8u) != 0)
            g_igiSelectionAnyPhased = 1;
        if (unit->type->flags & 0x2000000u)
            g_igiSelectionHasFlag25 = 1;
        if ((unit->flags & 8u) == 0)
            igi_343daa = 0;
        if (!((unit->order == 0x12 && unit->destinationX == (int)g_igiSelectionCommonOrderParam) ||
              (unitSecondaryOrder(unit) == 0x12 && unitSecondaryOrderParam(unit) == (int)g_igiSelectionCommonOrderParam))) {
            g_igiSelectionCommonOrderParam = 3;
        }
    }

    if (g_igiSelectionCommonOrderParam != 3) {
        g_igiSelectionBehaviorA = 3;
        g_igiSelectionBehaviorB = 3;
        g_igiSelectionBehaviorC = 3;
    }
}
}
