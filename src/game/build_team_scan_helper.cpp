// Port LP64 override for src/build_team_scan_helper.cpp (Unitproc_UpdateIdleWander).
// Uses canonical LP64 SquadMember (unit_state.h) with wanderTimer @ 940 and
// homeRef @ 944 (matching unitinit_728f0.cpp), and canonical UnitType (unit_type.h).
#include "building_full.h"
#include "team_data_full.h"
#include "unit.h"
#include "unit_type.h"

namespace {

static inline int AbsInt(int value)
{
    return (value < 0) ? -value : value;
}

enum {
    TEAM_TYPE_AI = 2,
    WANDER_IN_RANGE_DELAY = 100
};

struct BuildTeamIterator {
    alignas(8) unsigned storage[32];
};

static inline int utInt(const UnitType *t, int i386Off) {
    return *reinterpret_cast<const int *>(t->unknownce8 + (i386Off - 0xce8));
}

static inline int &wanderTimerOf(SquadMember *u) {
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(u) + 940);
}

static inline BuildingIdSlot *homeRefOf(SquadMember *u) {
    return reinterpret_cast<BuildingIdSlot *>(reinterpret_cast<unsigned char *>(u) + 944);
}

} // namespace

extern "C" {
extern int g_mapWidth;  // RVA 0x1e5a7c
extern int g_mapHeight; // RVA 0x1e5a80

Building *__fastcall BuildId_Get(BuildingIdSlot *ref);                                     // RVA 0x64160
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *it, int team, int relationMask); // RVA 0x6bf30
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *it);                        // RVA 0x6c0a0
int __fastcall Random_NextLevelSeeded(int range);                                          // RVA 0x94690
void __fastcall Unit_MoveTo(SquadMember *unit, int targetX, int targetY);                  // RVA 0xa1430
}

extern "C" void __fastcall Unitproc_UpdateIdleWander(SquadMember *unit)
{
    if (unit->order != 0)
        return;

    int &timer = wanderTimerOf(unit);
    if (timer == 0)
        return;

    if (g_teamData[unit->teamIndex].type == TEAM_TYPE_AI)
        return;

    timer--;
    if (timer != 0)
        return;

    Building *home = BuildId_Get(homeRefOf(unit));
    if (home == 0) {
        BuildTeamIterator iterator;
        int bestDist = 0x7fffffff;
        BuildTeamIterator_Start(&iterator, unit->teamIndex, 0);
        Building *candidate;
        while ((candidate = BuildTeamIterator_Next(&iterator)) != 0) {
            int dx = AbsInt(candidate->tileX + candidate->type->width / 2 - unit->x);
            int dy = AbsInt(candidate->tileY + candidate->type->height / 2 - unit->y);
            int dist = (dy < dx) ? dy : dx;
            if (dist < bestDist) {
                bestDist = dist;
                home = candidate;
            }
        }
    }

    if (home != 0) {
        int radius = utInt(unit->type, 0xd2c);
        int dx = AbsInt(home->tileX + home->type->width / 2 - unit->x);
        int dy = AbsInt(home->tileY + home->type->height / 2 - unit->y);
        if (dx <= radius && dy <= radius) {
            timer = WANDER_IN_RANGE_DELAY;
            return;
        }
    }

    int interval = utInt(unit->type, 0xd28);
    timer = Random_NextLevelSeeded(interval) - interval / 2 + interval;
    if (timer < 1)
        timer = 1;

    int targetX = unit->x;
    int targetY = unit->y;
    if (home != 0) {
        int homeX = home->tileX + home->type->width / 2;
        int homeY = home->tileY + home->type->height / 2;
        int step = utInt(unit->type, 0xd20);
        if (homeX > unit->x + step)
            targetX = unit->x + step;
        else if (homeX < unit->x - step)
            targetX = unit->x - step;

        if (homeY > unit->y + step)
            targetY = unit->y + step;
        else if (homeY < unit->y - step)
            targetY = unit->y - step;
    }

    int jitter = utInt(unit->type, 0xd24);
    targetX += Random_NextLevelSeeded(jitter * 2 + 1) - jitter;
    targetY += Random_NextLevelSeeded(jitter * 2 + 1) - jitter;

    if (targetX < 1)
        targetX = 1;
    if (targetY < 1)
        targetY = 1;
    if (targetX >= g_mapWidth)
        targetX = g_mapWidth - 1;
    if (targetY >= g_mapHeight)
        targetY = g_mapHeight - 1;

    Unit_MoveTo(unit, targetX, targetY);
}
