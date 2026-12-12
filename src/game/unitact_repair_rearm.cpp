// LP64 override for src/unitact_repair_rearm.cpp (provisional_Unitact_c_routine_at_0xa4da0).
// Order 18 (Scout / Harass / Search & Destroy) step handler.
// Uses canonical LP64 SquadMember (unit_state.h), UnitType (unit_type.h),
// UnitPart (unit_part.h), and 32-byte TargetRecord buffer.

#include <stddef.h>
#include <string.h>
#include "building_id.h"
#include "unit_part.h"
#include "unit_state.h"
#include "unit_type.h"

struct alignas(8) ActTarget32 {
    unsigned char raw[32];
};

struct EnterBuildingOrderView {
    int type;
    unsigned int tick;
    BuildId building;
    int posX;
    int posY;
    int field70;
};

#ifdef DR_PORT_LP64
static_assert(offsetof(SquadMember, teamIndex) == 24, "SquadMember::teamIndex LP64 offset");
static_assert(offsetof(SquadMember, order) == 112, "SquadMember::order LP64 offset");
static_assert(offsetof(SquadMember, destinationX) == 128, "SquadMember::destinationX LP64 offset");
static_assert(offsetof(SquadMember, destinationY) == 136, "SquadMember::destinationY LP64 offset");
static_assert(offsetof(SquadMember, pendingOrder) == 196, "SquadMember::pendingOrder LP64 offset");
static_assert(offsetof(SquadMember, activeSelfPreservation) == 280, "SquadMember::activeSelfPreservation LP64 offset");
static_assert(offsetof(SquadMember, health) == 296, "SquadMember::health LP64 offset");
static_assert(offsetof(SquadMember, specialMode) == 332, "SquadMember::specialMode LP64 offset");
static_assert(offsetof(SquadMember, infectionState) == 352, "SquadMember::infectionState LP64 offset");
static_assert(offsetof(SquadMember, x) == 400, "SquadMember::x LP64 offset");
static_assert(offsetof(SquadMember, motionState) == 520, "SquadMember::motionState LP64 offset");
static_assert(offsetof(SquadMember, parts) == 704, "SquadMember::parts LP64 offset");
#endif

static inline BuildId *unitContainerRef(SquadMember *u) {
    // Matches unitact_a44b0.cpp container @ LP64 offset 40.
    return reinterpret_cast<BuildId *>(u->unknown1c + 4);
}

static inline int unitPendingAction(const SquadMember *u) {
    // i386 +0x18c (immediately after motionState @ +0x188) -> LP64 offsetof(motionState) + 4 = 524.
    return *reinterpret_cast<const int *>(reinterpret_cast<const unsigned char *>(u) + offsetof(SquadMember, motionState) + 4);
}

extern "C" {
extern int g_healthLevelLow;
extern int g_healthLevelMedium;
extern const char condition_1f6048[];
extern const char path_1f6050[];
extern const char condition_1f6074[];
extern const char path_1f6080[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Unit_IsStopped(SquadMember *unit);
void __fastcall Unit_RequestDelay(SquadMember *unit, unsigned delay);
void __fastcall Unit_StopMotion(SquadMember *unit);
void __fastcall provisional_sub_64070(BuildId *ref, Building *building);
int __fastcall Target_IsValid(ActTarget32 *target);

Building *__fastcall Build_FindRepairBuilding(int team, int flag, int x, int y);
Building *__fastcall Build_FindRearmBuilding(int team, unsigned char flag, int x, int y);
void __fastcall Build_AddUnitToQueue(Building *building, SquadMember *unit);
int __fastcall Unit_SumPartWeaponCounters(SquadMember *unit);
int __fastcall Unit_SumPartWeaponField(SquadMember *unit);
void __fastcall UnitAct_PickScoutDestination(SquadMember *unit);
int __fastcall UnitAct_CountThreatsAndSelectTarget(SquadMember *unit, int x, int y, ActTarget32 *target);
int __fastcall UnitPart_IsIdle(UnitPart *part);
void __fastcall UnitPart_EngageTarget(UnitPart *part, ActTarget32 *target);
void __fastcall Unit_RequestAttackTarget(SquadMember *unit, ActTarget32 *target);
void __fastcall UnitAct_OrderAttack(SquadMember *unit, ActTarget32 *target, int x, int y,
                                      int a, int b);
}

static inline void enterBuilding(SquadMember *unit, Building *building, int order)
{
    if (!unit)
        Game_Assert(163, path_1f6050, condition_1f6048);
    if (!building)
        Game_Assert(164, path_1f6080, condition_1f6074);
    EnterBuildingOrderView *ord = reinterpret_cast<EnterBuildingOrderView *>(&unit->order);
    ord->type = order;
    ord->posX = unit->x;
    ord->posY = unit->y;
    ord->field70 = 0;
    provisional_sub_64070(&ord->building, building);
    Build_AddUnitToQueue(building, unit);
}

extern "C" void __fastcall provisional_Unitact_c_routine_at_0xa4da0(SquadMember *unit)
{
    int state = unit->motionState;
    if (state == 6 || state == 7 || state == 4)
        return;

    memcpy(unit->pendingOrder, &unit->order, sizeof(unit->pendingOrder));

    if (Unit_IsStopped(unit)) {
        UnitType *type = unit->type;
        int percent = (type->maxHealth > 0) ? (unit->health * 100 / type->maxHealth) : 100;
        int limit;
        switch (unit->activeSelfPreservation) {
        case 1:
            limit = g_healthLevelLow;
            break;
        case 2:
            limit = g_healthLevelMedium;
            break;
        default:
            limit = percent - 1;
            break;
        }
        if (limit >= percent && unit->infectionState != 1) {
            Building *building = Build_FindRepairBuilding(unit->teamIndex,
                (int)(type->flags << 21) >> 31, unit->x, unit->y);
            if (building) {
                if (BuildId_Get(unitContainerRef(unit)))
                    return;
                enterBuilding(unit, building, 13);
                return;
            }
        }
        if (!Unit_SumPartWeaponCounters(unit) && Unit_SumPartWeaponField(unit) &&
            !(unit->type->flags & 0x400000u)) {
            Building *building = Build_FindRearmBuilding(unit->teamIndex, unit->field08 == 0,
                unit->x, unit->y);
            if (building) {
                if (BuildId_Get(unitContainerRef(unit)))
                    return;
                enterBuilding(unit, building, 14);
                return;
            }
        }
        UnitAct_PickScoutDestination(unit);
        return;
    }

    if (unit->destinationY)
        return;

    ActTarget32 target;
    memset(&target, 0, sizeof(target));
    if (UnitAct_CountThreatsAndSelectTarget(unit, unit->x, unit->y, &target)) {
        if (unit->specialMode == 3) {
            if (unitPendingAction(unit) != 2)
                Unit_RequestDelay(unit, 2400);
        } else {
            Unit_StopMotion(unit);
        }
    }
    if (!Target_IsValid(&target))
        return;

    int mode = unit->destinationX;
    if (mode == 1) {
        if (unit->type->partinfo.count > 1) {
            for (UnitPart *part = unit->parts; part; part = part->next) {
                if (UnitPart_IsIdle(part))
                    UnitPart_EngageTarget(part, &target);
            }
        } else {
            Unit_RequestAttackTarget(unit, &target);
        }
    } else if (mode == 2) {
        switch (Unit_CheckShotCandidateDefault(reinterpret_cast<Unit *>(unit), reinterpret_cast<ProjectileTarget *>(&target))) {
        case 0:
        case 2:
        case 3:
            UnitAct_OrderAttack(unit, &target, unit->x, unit->y, -1, -1);
            break;
        }
    }
}
