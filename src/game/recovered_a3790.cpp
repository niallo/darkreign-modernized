// LP64 override for src/recovered_a3790.cpp (provisional_Unitact_c_routine_at_0xa3790).
// Auto-acquire target dispatcher for idle units, turrets, and moving units.
// Uses canonical LP64 SquadMember (unit_state.h), UnitType (unit_type.h),
// UnitPart (unit_part.h), and 32-byte TargetRecord buffer.

#include <stddef.h>
#include <string.h>
#include "unit_part.h"
#include "unit_state.h"
#include "unit_type.h"

struct alignas(8) ActTarget32 {
    unsigned char raw[32];
};

struct SavedOrderState {
    int kind;
    unsigned char rest[52];
};

static_assert(sizeof(SavedOrderState) == 56, "SavedOrderState matches SquadMember::pendingOrder");
static_assert(offsetof(SquadMember, teamIndex) == 24, "SquadMember::teamIndex LP64 offset");
static_assert(offsetof(SquadMember, flags) == 32, "SquadMember::flags LP64 offset");
static_assert(offsetof(SquadMember, order) == 112, "SquadMember::order LP64 offset");
static_assert(offsetof(SquadMember, pendingOrder) == 196, "SquadMember::pendingOrder LP64 offset");
static_assert(offsetof(SquadMember, activeAutonomy) == 276, "SquadMember::activeAutonomy LP64 offset");
static_assert(offsetof(SquadMember, parts) == 704, "SquadMember::parts LP64 offset");
static_assert(offsetof(UnitType, flags) == 3316, "UnitType::flags LP64 offset");
static_assert(offsetof(UnitType, partinfo) == 4032, "UnitType::partinfo LP64 offset");

extern "C" {
int __fastcall Ai_IsTeamActive(int team);
int __fastcall provisional_41620(SquadMember *u);
ActTarget32 *__fastcall Unitact_FindServiceUnitTarget(SquadMember *u, ActTarget32 *outTarget);
ActTarget32 *__fastcall Unitact_FindDamagedAllyTarget(SquadMember *u, ActTarget32 *outTarget);
ActTarget32 *__fastcall provisional_sub_a2bb0(SquadMember *u, ActTarget32 *outTarget);
ActTarget32 *__fastcall provisional_Unitact_c_routine_at_0xa33e0(SquadMember *u, ActTarget32 *outTarget);
void __fastcall UnitAct_OrderAttack(SquadMember *u, ActTarget32 *target, int a, int b, int c, int d);
}

static inline SavedOrderState loadCurrentOrder(const SquadMember *u) {
    SavedOrderState s;
    memcpy(&s, &u->order, sizeof(s));
    return s;
}

static inline int pendingOrderKind(const SquadMember *u) {
    int kind = 0;
    memcpy(&kind, u->pendingOrder, sizeof(kind));
    return kind;
}

static inline void rememberOrder(SquadMember *u, const SavedOrderState &state) {
    if (!pendingOrderKind(u)) {
        memcpy(u->pendingOrder, &state, sizeof(state));
    }
}

static inline bool hasNonSecondaryTurretPart(const SquadMember *u) {
    return u->type->partinfo.count > 1 &&
           u->parts != 0 &&
           u->parts->next != 0 &&
           u->parts->next->kind != 2;
}

extern "C" int __fastcall provisional_Unitact_c_routine_at_0xa3790(
    SquadMember *u, int a, int b, int c, int d)
{
    ActTarget32 target;
    memset(&target, 0, sizeof(target));

    if (!(u->flags & 0x100u))
        return 0;
    if (!Ai_IsTeamActive(u->teamIndex) && pendingOrderKind(u))
        return 0;
    if ((u->type->flags & 0x10000000u) && u->activeAutonomy != 2)
        return 0;
    if (u->order == 2 && provisional_41620(u))
        return 0;

    if (u->type->flags & 0x04000000u) {
        if ((!u->order || u->activeAutonomy == 2) &&
            Unitact_FindServiceUnitTarget(u, &target)) {
            rememberOrder(u, loadCurrentOrder(u));
            UnitAct_OrderAttack(u, &target, a, b, c, d);
            return 1;
        }
        return 0;
    }

    if (u->type->flags & 0x200u) {
        if ((!u->order || u->activeAutonomy == 2) &&
            Unitact_FindDamagedAllyTarget(u, &target)) {
            rememberOrder(u, loadCurrentOrder(u));
            UnitAct_OrderAttack(u, &target, a, b, c, d);
            return 1;
        }
        return 0;
    }

    if ((!u->order || u->activeAutonomy == 2 ||
         (u->activeAutonomy == 1 && hasNonSecondaryTurretPart(u))) &&
        provisional_sub_a2bb0(u, &target)) {
        SavedOrderState previous = loadCurrentOrder(u);
        UnitAct_OrderAttack(u, &target, a, b, c, d);
        if (u->order == 1) {
            rememberOrder(u, previous);
            return 1;
        }
    } else if (((!u->order && u->activeAutonomy > 0) ||
                u->activeAutonomy == 2 ||
                (u->activeAutonomy == 1 && hasNonSecondaryTurretPart(u))) &&
               provisional_Unitact_c_routine_at_0xa33e0(u, &target)) {
        SavedOrderState previous = loadCurrentOrder(u);
        UnitAct_OrderAttack(u, &target, a, b, c, d);
        if (u->order == 1) {
            rememberOrder(u, previous);
            return 1;
        }
    }

    return 0;
}
