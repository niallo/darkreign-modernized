// LP64 override for src/unitact_a44b0.cpp (provisional_sub_a44b0).
// Idle-unit and turret tick handler (order == 0): idle anims, auto-repair/rearm,
// auto-acquire target via 0xa3790, and stepping off friendly buildings.
// Uses canonical LP64 SquadMember (unit_state.h), UnitType (unit_type.h),
// UnitPart (unit_part.h), and Building (building_full.h).

#include <stddef.h>
#include "building_full.h"
#include "unit.h"
#include "unit_part.h"
#include "unit_type.h"

struct BuildId {
    Building *building;
    int id;
};

static_assert(offsetof(SquadMember, teamIndex) == 24, "SquadMember::teamIndex LP64 offset");
static_assert(offsetof(SquadMember, flags) == 32, "SquadMember::flags LP64 offset");
static_assert(offsetof(SquadMember, order) == 112, "SquadMember::order LP64 offset");
static_assert(offsetof(SquadMember, unknownc8) == 272, "SquadMember::unknownc8 LP64 offset");
static_assert(offsetof(SquadMember, health) == 296, "SquadMember::health LP64 offset");
static_assert(offsetof(SquadMember, x) == 400, "SquadMember::x LP64 offset");
static_assert(offsetof(SquadMember, parts) == 704, "SquadMember::parts LP64 offset");
static_assert(offsetof(UnitType, maxHealth) == 428, "UnitType::maxHealth LP64 offset");
static_assert(offsetof(UnitType, flags) == 3316, "UnitType::flags LP64 offset");
static_assert(offsetof(UnitType, partinfo) == 4032, "UnitType::partinfo LP64 offset");
static_assert(offsetof(BuildingType, flags) == 700, "BuildingType::flags LP64 offset");
static_assert(offsetof(Building, team) == 152, "Building::team LP64 offset");

static inline int unitActiveSelfPreservation(const SquadMember *u) {
    return *reinterpret_cast<const int *>(u->unknownc8 + 8);
}
static inline int unitSpecialMode(const SquadMember *u) {
    return *reinterpret_cast<const int *>(u->unknowne4 + (0x100 - 0xe4));
}
static inline Building *unitBuildIdGet(BuildId *ref) {
    return (ref->building && ref->building->id == ref->id) ? ref->building : 0;
}

static inline int unitTypeIdleCheckInterval(UnitType *t) {
    return *reinterpret_cast<int *>(t->unknown1a0);
}
static inline int unitTypeIdleAnimMin1(UnitType *t) {
    // tfunit_91030.cpp: idleAnimMin1 is at LP64 offset 4020 (right before idleAnimMax1 @ 4024, partinfo @ 4032).
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(t) + 4020);
}
static inline int unitTypeIdleAnimMax1(UnitType *t) {
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(t) + 4024);
}
static inline int &unitIdleAnimTimer(SquadMember *u) {
    // i386 +0x14 (4 bytes after teamIndex @ 0x10) -> LP64 offset 28 (u->unknown11 + 3).
    return *reinterpret_cast<int *>(u->unknown11 + 3);
}
static inline BuildId *unitContainerRef(SquadMember *u) {
    // Matches unitact_repair_rearm.cpp container @ LP64 offset 40.
    return reinterpret_cast<BuildId *>(u->unknown1c + 4);
}

struct EnterBuildingOrderView {
    int type;
    unsigned int tick;
    BuildId building;
    int posX;
    int posY;
    int field70;
};

extern "C" {
int __fastcall Unit_IsStopped(SquadMember *unit);
int __fastcall Random_NextLevelSeeded(int range);
void __fastcall Unit_StartPartOperation(SquadMember *unit, int delay, int mode);
void __fastcall Unit_ResetIdleAnimTimer(SquadMember *unit);
Building *__fastcall Build_FindRepairBuilding(int team, int flag, int x, int y);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall provisional_sub_64070(BuildId *ref, Building *building);
void __fastcall Build_AddUnitToQueue(Building *building, SquadMember *unit);
int __fastcall Unit_SumPartWeaponCounters(SquadMember *unit);
int __fastcall Unit_SumPartWeaponField(SquadMember *unit);
Building *__fastcall Build_FindRearmBuilding(int team, unsigned char flag, int x, int y);
int __fastcall Unit_GetTransportPassengerCount(SquadMember *unit);
void __fastcall Unit_UnloadPassengers(SquadMember *unit);
int __fastcall provisional_Unitact_c_routine_at_0xa3790(SquadMember *unit, int x, int y, int a, int b);
Building *__fastcall Build_GetAtTile(int x, int y);
unsigned char __fastcall Team_HasMutualRelationship(int teamA, int teamB, int mask);
int __fastcall provisional_sub_6d940(SquadMember *unit, int x, int y, int *outX, int *outY, int radius);
unsigned __fastcall PathRequest_NextId();
void __fastcall UnitPart_ResetMotion(UnitPart *part);
void __fastcall Unit_RequestMove(SquadMember *unit, int x, int y, unsigned request);

extern int g_mapWidth;
extern int g_mapHeight;
extern const char condition_1f6048[];
extern const char path_1f6050[];
extern const char condition_1f6074[];
extern const char path_1f6080[];
extern const char g_moveUnitCondition[];
extern const char g_moveUnitFile[];
extern const char g_moveMinXCondition[];
extern const char g_moveMinXFile[];
extern const char g_moveMinYCondition[];
extern const char g_moveMinYFile[];
extern const char g_moveMaxXCondition[];
extern const char g_moveMaxXFile[];
extern const char g_moveMaxYCondition[];
extern const char g_moveMaxYFile[];
extern int g_gameTick;
extern int g_healthLevelLow;
extern int g_healthLevelMedium;
}

static inline void enterBuilding(SquadMember *u, Building *b, int order) {
    if (!u)
        Game_Assert(163, path_1f6050, condition_1f6048);
    if (!b)
        Game_Assert(164, path_1f6080, condition_1f6074);
    EnterBuildingOrderView *ord = reinterpret_cast<EnterBuildingOrderView *>(&u->order);
    ord->type = order;
    ord->posX = u->x;
    ord->posY = u->y;
    ord->field70 = 0;
    provisional_sub_64070(&ord->building, b);
    Build_AddUnitToQueue(b, u);
}

static inline void moveTo(SquadMember *u, int x, int y) {
    if (!u)
        Game_Assert(491, g_moveUnitFile, g_moveUnitCondition);
    if (x <= 0)
        Game_Assert(492, g_moveMinXFile, g_moveMinXCondition);
    if (y <= 0)
        Game_Assert(493, g_moveMinYFile, g_moveMinYCondition);
    if (x >= g_mapWidth)
        Game_Assert(494, g_moveMaxXFile, g_moveMaxXCondition);
    if (y >= g_mapHeight)
        Game_Assert(495, g_moveMaxYFile, g_moveMaxYCondition);
    unsigned request = PathRequest_NextId();
    for (UnitPart *part = u->parts; part; part = part->next)
        UnitPart_ResetMotion(part);
    Unit_RequestMove(u, x, y, request);
    u->order = 2;
    u->orderTick = (unsigned)g_gameTick;
    u->destinationX = x;
    u->destinationY = y;
    u->moveRequest = request;
    u->field6c = 0;
}

extern "C" void __fastcall provisional_sub_a44b0(SquadMember *u) {
    int interval = unitTypeIdleCheckInterval(u->type);
    u->orderTick = (unsigned)(g_gameTick + interval);

    if ((u->type->flags & 0x40000000u) &&
        (unitIdleAnimTimer(u) -= interval) <= 0 &&
        Unit_IsStopped(u)) {
        int minimum = unitTypeIdleAnimMin1(u->type);
        int range = unitTypeIdleAnimMax1(u->type) - minimum + 1;
        if (range < 1)
            range = 1;
        Unit_StartPartOperation(u, minimum + Random_NextLevelSeeded(range), 2);
        Unit_ResetIdleAnimTimer(u);
        return;
    }

    int percent = (u->type->maxHealth > 0) ? (u->health * 100 / u->type->maxHealth) : 100;
    int limit;
    switch (unitActiveSelfPreservation(u)) {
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

    if (limit >= percent && u->fireState != 1) {
        Building *b = Build_FindRepairBuilding(
            u->teamIndex, (int)(u->type->flags << 21) >> 31, u->x, u->y);
        if (b) {
            if (unitBuildIdGet(unitContainerRef(u)))
                return;
            enterBuilding(u, b, 13);
            return;
        }
    }

    if (!Unit_SumPartWeaponCounters(u) && Unit_SumPartWeaponField(u) && !(u->type->flags & 0x400000u)) {
        Building *b = Build_FindRearmBuilding(u->teamIndex, u->field08 == 0, u->x, u->y);
        if (b) {
            if (unitBuildIdGet(unitContainerRef(u)))
                return;
            enterBuilding(u, b, 14);
            return;
        }
    }

    if ((u->type->flags & 1u) && Unit_GetTransportPassengerCount(u) && !unitSpecialMode(u))
        Unit_UnloadPassengers(u);

    if ((u->flags & 0x100u) &&
        provisional_Unitact_c_routine_at_0xa3790(u, u->x, u->y, -1, -1))
        return;

    Building *cell = Build_GetAtTile(u->x, u->y);
    if (!cell || !cell->type)
        return;

    if ((cell->type->flags & 0xb8u) && !u->motionState && !u->order &&
        Team_HasMutualRelationship(u->teamIndex, cell->team, 4)) {
        int x, y;
        if (provisional_sub_6d940(u, u->x, u->y, &x, &y, 6))
            moveTo(u, x, y);
    }
}
