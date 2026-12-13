#include "player_path.h"
// LP64 override for src/unit_check_motion_range.cpp (UnitAct_OrderAttack).
// Uses canonical LP64 SquadMember (unit.h), UnitType (unit_type.h), and 32-byte TargetRecord.
#include "unit.h"
#include "unit_part.h"
#include "unit_type.h"
#include <string.h>

struct alignas(8) ActTarget32 {
    unsigned char raw[32];
};

struct ActOrderView {
    int type;                       // offset 112
    unsigned int tick;              // offset 116
    ActTarget32 target;             // offset 120..151 (32B, align 8)
    int originX;                    // offset 152
    int originY;                    // offset 156
    int guardX;                     // offset 160
    int guardY;                     // offset 164
    int attackDelay;                // offset 168
    int attackRetries;              // offset 172
};

static inline ActOrderView *unitOrderView(SquadMember *u) {
    return reinterpret_cast<ActOrderView *>(&u->order);
}
static inline int &unitActiveTenacity(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknownc8);
}
static inline int &unitActiveAutonomy(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknownc8 + 4);
}

extern "C" {
extern unsigned int g_gameTick;

int __fastcall Unit_CheckShotCandidateDefault(SquadMember *unit, void *target);
void __fastcall Unit_EngageTarget(SquadMember *unit, void *target);
void __fastcall Unit_StopMotion(SquadMember *unit);
void __fastcall UnitPart_EngageTarget(UnitPart *part, void *target);
int __fastcall UnitPart_IsIdle(UnitPart *part);
void __fastcall Team_AlertIdleUnitsToTarget(int teamIndex, void *target);
int __fastcall Random_NextLevelSeeded(int limit);
void __fastcall provisional_sub_a0d50(SquadMember *unit);

static void orderAttack(
    SquadMember *unit,
    void *target,
    int originX,
    int originY,
    int guardX,
    int guardY, bool direct)
{
    ActOrderView *ord = unitOrderView(unit);

    if (unitActiveAutonomy(unit) == 1 &&
        ord->type != 0 &&
        ord->type != 1 &&
        unit->type->partinfo.count > 1) {
        for (UnitPart *part = unit->parts; part; part = part->next) {
            if (UnitPart_IsIdle(part))
                UnitPart_EngageTarget(part, target);
        }
        return;
    }

    if (!Unit_CheckShotCandidateDefault(unit, target)) {
        // Already in range. A later chase is autonomous.
        direct = false;
        Unit_EngageTarget(unit, target);
    } else if (unitActiveTenacity(unit) == 0) {
        Unit_StopMotion(unit);
        provisional_sub_a0d50(unit);
        return;
    } else {
        Unit_StopMotion(unit);
    }

    PlayerPath::setAttack(unit, direct);
    ord->type = 1;
    memset(&ord->target, 0, sizeof(ActTarget32));
    {
        int kind = 0;
        memcpy(&kind, target, sizeof(kind));
        size_t copyLen = (kind == 1) ? 16 : (kind == 2) ? 24 : 32;
        memcpy(&ord->target, target, copyLen);
    }
    ord->tick = g_gameTick;
    ord->originX = originX;
    ord->originY = originY;
    ord->guardX = guardX;
    ord->guardY = guardY;
    if (unit->type->flags & 0x08000000u)
        ord->attackDelay = Random_NextLevelSeeded(4);
    else
        ord->attackDelay = 0;
    ord->attackRetries = 0;
    Team_AlertIdleUnitsToTarget(unit->teamIndex, target);
}

void __fastcall UnitAct_OrderAttack(SquadMember *unit, void *target,
                                    int x, int y, int gx, int gy) {
    orderAttack(unit, target, x, y, gx, gy, false);
}

void __fastcall UnitAct_OrderPlayerAttack(SquadMember *unit, void *target,
                                          int x, int y, int gx, int gy) {
    orderAttack(unit, target, x, y, gx, gy, true);
}
}
