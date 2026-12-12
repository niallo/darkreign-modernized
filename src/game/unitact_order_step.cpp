// LP64 override for src/unitact_order_step.cpp (UnitAct_StepTrailOrder).
// Uses canonical LP64 SquadMember and UnitType layouts matching Unit_BeginLocalTrail.

#include <stdlib.h>
#include "retail_strings.h"
#include "unit.h"
#include "unit_type.h"

struct ProjectileTarget {
    int words[8];
};

struct TrailOrderWaypoint {
    int kind;
    int x;
    int y;
    int param;
    TrailOrderWaypoint *next;
    TrailOrderWaypoint *previous;
};

struct TrailOrderList {
    TrailOrderWaypoint *head;
    TrailOrderWaypoint *tail;
};

static inline unsigned char &unitOrderWaitFlag(SquadMember *u) {
    return *reinterpret_cast<unsigned char *>(&u->destinationX);
}
static inline int &unitTrailDirection(SquadMember *u) {
    return u->destinationY;
}
static inline int &unitTrailMode(SquadMember *u) {
    return *reinterpret_cast<int *>(&u->moveRequest);
}
static inline TrailOrderList *&unitOrderTrail(SquadMember *u) {
    return *reinterpret_cast<TrailOrderList **>(&u->field6c);
}
static inline TrailOrderWaypoint *&unitCurrentWaypoint(SquadMember *u) {
    return *reinterpret_cast<TrailOrderWaypoint **>(&u->trailWaypoint);
}

extern "C" {
extern const char *g_reportFile;
extern int g_reportLine;
extern char g_unitActReportFile[];
extern char g_unitActInvalidWaypointFormat[];

int __fastcall Unit_CheckShotCandidateDefault(SquadMember *unit, ProjectileTarget *target);
int __fastcall UnitAct_CanEngageTarget(SquadMember *unit, ProjectileTarget *target);
void __fastcall Unit_RequestMove(SquadMember *unit, int x, int y, unsigned int request);
void __fastcall Unit_RequestAttackTarget(SquadMember *unit, ProjectileTarget *target);
TrailOrderWaypoint *__fastcall Trail_NextWaypoint(
    TrailOrderList *trail, TrailOrderWaypoint *current, int mode, int *direction);
unsigned char __cdecl Game_Report(int level, const char *format, ...);
unsigned int __fastcall PathRequest_NextId();
void __fastcall Target_InitFromEntity(
    ProjectileTarget *target, int mode, SquadMember *unit, Building *building, int x, int y);
Building *__fastcall Building_FindAtTile(int x, int y);
}

extern "C" void __fastcall UnitAct_StepTrailOrder(SquadMember *unit)
{
    int stepped = 0;
    int actionIssued = 0;
    TrailOrderWaypoint *waypoint = unitCurrentWaypoint(unit);
    TrailOrderWaypoint *startWaypoint = waypoint;

    if (!waypoint)
        return;

    do {
        while (waypoint && waypoint->kind == 0 &&
               ((unit->type->buildingSrcDstCount &&
                 waypoint->x == unit->x && waypoint->y == unit->y) ||
                (!(unit->type->buildingSrcDstCount &&
                   Building_FindAtTile(waypoint->x, waypoint->y)) &&
                 abs(waypoint->x - unit->x) <= 3 &&
                 abs(waypoint->y - unit->y) <= 3))) {
            if (waypoint == startWaypoint && stepped)
                break;
            unitCurrentWaypoint(unit) = waypoint = Trail_NextWaypoint(
                unitOrderTrail(unit), unitCurrentWaypoint(unit),
                unitTrailMode(unit), &unitTrailDirection(unit));
            stepped = 1;
        }

        if ((waypoint == startWaypoint || !waypoint) && stepped) {
            unitCurrentWaypoint(unit) = 0;
            return;
        }

        if (waypoint->x == 0xffff || waypoint->y == 0xffff) {
            g_reportFile = DR_STR(g_unitActReportFile, "D:\\Dev\\Projects\\DarkReign\\Unitact.c");
            g_reportLine = 1298;
            Game_Report(
                2,
                DR_STR(g_unitActInvalidWaypointFormat, "Invalid waypoint %d, %d"),
                waypoint->x,
                waypoint->y);
            unitCurrentWaypoint(unit) = 0;
            return;
        }

        if (waypoint->kind == 0) {
            unitOrderWaitFlag(unit) = 0;
            Unit_RequestMove(unit, waypoint->x, waypoint->y, PathRequest_NextId());
            actionIssued = 1;
        } else {
            TrailOrderWaypoint *moveWaypoint = waypoint;
            while (moveWaypoint && moveWaypoint->kind != 0)
                moveWaypoint = moveWaypoint->previous;

            if (moveWaypoint && (moveWaypoint->x != unit->x || moveWaypoint->y != unit->y)) {
                unitOrderWaitFlag(unit) = 0;
                Unit_RequestMove(unit, moveWaypoint->x, moveWaypoint->y, PathRequest_NextId());
                actionIssued = 1;
            } else {
                if (waypoint->kind == 1) {
                    ProjectileTarget target;
                    unitOrderWaitFlag(unit) = 0;
                    Target_InitFromEntity(&target, 1, 0, 0, waypoint->x, waypoint->y);
                    if (!Unit_CheckShotCandidateDefault(unit, &target) &&
                        UnitAct_CanEngageTarget(unit, &target)) {
                        Unit_RequestAttackTarget(unit, &target);
                    }
                    actionIssued = 1;
                }
                unitCurrentWaypoint(unit) = Trail_NextWaypoint(
                    unitOrderTrail(unit), unitCurrentWaypoint(unit),
                    unitTrailMode(unit), &unitTrailDirection(unit));
            }
        }

        if (waypoint == startWaypoint)
            return;
    } while (!actionIssued);
}
