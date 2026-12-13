#include "player_path.h"
// LP64 override for src/unitact_a5b70.cpp (provisional_Unitact_c_routine_at_0xa5b70).
// Uses canonical LP64 SquadMember (unit.h), UnitType (unit_type.h), and 32-byte TargetRecord.
#include <stdlib.h>
#include "unit.h"
#include "unit_type.h"

struct alignas(8) ActTarget32 {
    unsigned char raw[32];
};

struct ActTilePos {
    int x;
    int y;
};

struct ActOrderView {
    int type;                       // offset 112
    unsigned int tick;              // offset 116
    ActTarget32 target;             // offset 120..151 (32B, align 8)
    int originX;                    // offset 152
    int originY;                    // offset 156
    int field7c;                    // offset 160
    int field80;                    // offset 164
    int field84;                    // offset 168
    int field88;                    // offset 172
    int field8c;                    // offset 176
};

static inline ActOrderView *unitOrderView(SquadMember *u) {
    return reinterpret_cast<ActOrderView *>(&u->order);
}
static inline int unitActiveTenacity(const SquadMember *u) {
    return *reinterpret_cast<const int *>(u->unknownc8);
}

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern unsigned int g_gameTick;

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

int __fastcall Fog_IsTileRectVisible(int x0, int y0, int x1, int y1, int team);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Unit_CheckShotCandidate(SquadMember *unit, void *target, int flag);
int __fastcall List_FindFirstMatchingEntry(SquadMember *unit, void *target);
int __fastcall UnitAct_CanEngageTarget(SquadMember *unit, void *target);
void __fastcall Unit_RequestMove(SquadMember *unit, int x, int y, unsigned int request);
void __fastcall Unit_EngageTarget(SquadMember *unit, void *target);
void __fastcall Unit_StopMotion(SquadMember *unit);
int __fastcall provisional_sub_6c430(int x, int y, int z, int tx, int ty, int tz);
unsigned int __fastcall PathRequest_NextId();
int __fastcall Unit_FogTerrainModifier(SquadMember *unit);
int __fastcall Random_NextLevelSeeded(int range);
void __fastcall provisional_sub_a0d50(SquadMember *unit);
void __fastcall Unit_MoveTo(SquadMember *unit, int x, int y);
int __fastcall provisional_Unitact_c_routine_at_0xa3790(
    SquadMember *unit, int originX, int originY, int a, int b);
void __fastcall provisional_Unitact_c_routine_at_0xa6650(
    SquadMember *unit, int x, int y, unsigned int request);
int __fastcall Target_IsValid(void *target);
void __fastcall Target_TilePosition(void *target, ActTilePos *out);
int __fastcall Target_TerrainModifier(void *target);
}

#define MOVE_TO_CHECKED(unit, destx, desty) \
    do { \
        int _dx = (destx); \
        int _dy = (desty); \
        if (!(unit)) \
            Game_Assert(491, g_moveUnitFile, g_moveUnitCondition); \
        if (_dx <= 0) \
            Game_Assert(492, g_moveMinXFile, g_moveMinXCondition); \
        if (_dy <= 0) \
            Game_Assert(493, g_moveMinYFile, g_moveMinYCondition); \
        if (_dx >= g_mapWidth) \
            Game_Assert(494, g_moveMaxXFile, g_moveMaxXCondition); \
        if (_dy >= g_mapHeight) \
            Game_Assert(495, g_moveMaxYFile, g_moveMaxYCondition); \
        provisional_Unitact_c_routine_at_0xa6650((unit), _dx, _dy, PathRequest_NextId()); \
    } while (0)

#define FINISH_ATTACK_INLINED(unit, ord) \
    do { \
        provisional_sub_a0d50(unit); \
        if (provisional_Unitact_c_routine_at_0xa3790( \
                (unit), (ord)->originX, (ord)->originY, -1, -1)) \
            return; \
        if (unitActiveTenacity(unit) == 1 && !(unit)->queuedOrderType && \
            ((unit)->x != (ord)->originX || (unit)->y != (ord)->originY)) { \
            MOVE_TO_CHECKED((unit), (ord)->originX, (ord)->originY); \
            return; \
        } \
        Unit_StopMotion(unit); \
        provisional_sub_a0d50(unit); \
        return; \
    } while (0)

#define FINISH_ATTACK_CALL_MOVETO(unit, ord) \
    do { \
        provisional_sub_a0d50(unit); \
        if (provisional_Unitact_c_routine_at_0xa3790( \
                (unit), (ord)->originX, (ord)->originY, -1, -1)) \
            return; \
        if (unitActiveTenacity(unit) == 1 && !(unit)->queuedOrderType && \
            ((unit)->x != (ord)->originX || (unit)->y != (ord)->originY)) { \
            Unit_MoveTo((unit), (ord)->originX, (ord)->originY); \
            return; \
        } \
        Unit_StopMotion(unit); \
        provisional_sub_a0d50(unit); \
        return; \
    } while (0)

extern "C" void __fastcall provisional_Unitact_c_routine_at_0xa5b70(SquadMember *unit)
{
    ActOrderView *ord = unitOrderView(unit);
    ActTarget32 *target = &ord->target;
    if (!Target_IsValid(target)) {
        FINISH_ATTACK_INLINED(unit, ord);
    }

    int motionState = unit->motionState;
    if (motionState == 0) {
        const bool direct = PlayerPath::takeAttack(unit);
        if (!UnitAct_CanEngageTarget(unit, target)) {
            FINISH_ATTACK_INLINED(unit, ord);
        }
        int status = Unit_CheckShotCandidate(unit, target, ord->field84);
        if (status == 0) {
            Unit_EngageTarget(unit, target);
            return;
        }
        if (unit->field08 == 2) {
            Unit_StopMotion(unit);
            provisional_sub_a0d50(unit);
            return;
        }
        if (unitActiveTenacity(unit) == 0) {
            FINISH_ATTACK_INLINED(unit, ord);
        }
        if (ord->field88++ > 0 &&
            (unit->type->flags & 0x08000000u) &&
            status == 4) {
            FINISH_ATTACK_INLINED(unit, ord);
        }

        ActTilePos targetPos;
        Target_TilePosition(target, &targetPos);
        int unitFogMod = Unit_FogTerrainModifier(unit);
        int targetFogMod = Target_TerrainModifier(target);

        if (!Fog_IsTileRectVisible(targetPos.x, targetPos.y,
                     targetPos.x + 2, targetPos.y + 2,
                     unit->teamIndex)) {
            int canSee = 0;
            if (!(unit->flags & 0x40)) {
                int dx = unit->x - targetPos.x;
                if (dx < 0)
                    dx = targetPos.x - unit->x;
                int sight = unit->type->seeingRange;
                if (sight >= dx) {
                    int dy = unit->y - targetPos.y;
                    if (dy < 0)
                        dy = targetPos.y - unit->y;
                    if (sight >= dy) {
                        if (provisional_sub_6c430(unit->x, unit->y, unitFogMod,
                                                  targetPos.x, targetPos.y, targetFogMod))
                            canSee = 1;
                    }
                }
            }
            if (!canSee) {
                FINISH_ATTACK_INLINED(unit, ord);
            }
        }

        if (status == 2) {
            int destX = unit->x * 2 - targetPos.x;
            if (destX <= 1)
                destX = 1;
            int maxX = g_mapWidth - 1;
            if (destX >= maxX)
                destX = maxX;
            int destY = unit->y * 2 - targetPos.y;
            if (destY <= 1)
                destY = 1;
            int maxY = g_mapHeight - 1;
            if (destY >= maxY)
                destY = maxY;
            unsigned int req = PathRequest_NextId();
            if (direct) PlayerPath::markApproach(unit, req);
            Unit_RequestMove(unit, destX, destY, req);
            return;
        }

        if (status >= 3 && status <= 4) {
            int range = List_FindFirstMatchingEntry(unit, target);
            if (range < 0)
                range = 0;
            int offsetX, offsetY;
            if ((unit->type->flags & 0x08000000u) ||
                (abs(unit->x - targetPos.x) <= range &&
                 abs(unit->y - targetPos.y) <= range)) {
                offsetX = 0;
                offsetY = 0;
            } else {
                offsetX = Random_NextLevelSeeded(range * 2 + 1) - range;
                offsetY = Random_NextLevelSeeded(range * 2 + 1) - range;
            }
            int destX = targetPos.x + offsetX;
            if (destX <= 1)
                destX = 1;
            int maxX = g_mapWidth - 1;
            if (destX >= maxX)
                destX = maxX;
            int destY = targetPos.y + offsetY;
            if (destY <= 1)
                destY = 1;
            int maxY = g_mapHeight - 1;
            if (destY >= maxY)
                destY = maxY;
            unsigned int req = PathRequest_NextId();
            if (direct) PlayerPath::markApproach(unit, req);
            Unit_RequestMove(unit, destX, destY, req);
            return;
        }

        FINISH_ATTACK_INLINED(unit, ord);
    }

    if (motionState == 6) {
        ord->tick = g_gameTick + 5;
        if (!UnitAct_CanEngageTarget(unit, target)) {
            FINISH_ATTACK_CALL_MOVETO(unit, ord);
        }
        int status = Unit_CheckShotCandidate(unit, target, ord->field84);
        if (status == 0)
            return;
        if ((unit->type->flags & 0x08000000u) && status == 4) {
            FINISH_ATTACK_INLINED(unit, ord);
        }
        Unit_StopMotion(unit);
    }
}
