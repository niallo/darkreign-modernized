// LP64 override for src/unitact_process_order.cpp (UnitAct_ProcessOrder).
// Uses canonical LP64 SquadMember and UnitType layouts.

#include "dr_types.h"
#include "unit.h"
#include "unit_type.h"
#include <stdlib.h>
#include <string.h>

struct UnitOrderTrailNode {
    int reserved00[3];
    int waitDelay;
};

struct UnitOrderTrailOwner {
    int reserved00[4];
    int activeStage;
};

struct UnitOrderTrail {
    UnitOrderTrailOwner *owner;
    int stage;
};

static inline unsigned char &unitTrailWaitFlag(SquadMember *u) {
    return *reinterpret_cast<unsigned char *>(&u->destinationX);
}
static inline UnitOrderTrailNode *&unitTrailNode(SquadMember *u) {
    return *reinterpret_cast<UnitOrderTrailNode **>(&u->trailWaypoint);
}
static inline int &unitOrderMode(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknownc8);
}
static inline unsigned char &unitPhaseProgress(SquadMember *u) {
    return u->unknown1c8[18];
}
static inline SquadMember *&unitFollowTarget(SquadMember *u) {
    return *reinterpret_cast<SquadMember **>(&u->destinationX);
}
static inline int &unitFollowRetries(SquadMember *u) {
    return *reinterpret_cast<int *>(&u->moveRequest);
}

extern "C" {
extern int g_gameTick;

int __fastcall UnitId_IsValid(void *unitIdSlot);
void __fastcall Unit_ApplyDisguise(SquadMember *unit, int disguiseType, int disguiseTeam);
void __fastcall provisional_sub_41c60(SquadMember *unit, int arg);
void __fastcall provisional_sub_41cf0(SquadMember *unit);
void __fastcall Unit_RequestMove(SquadMember *unit, int destX, int destY, int requestId);
void __fastcall Unit_RequestDelay(SquadMember *unit, int delay);
void __fastcall Unit_StopMotion(SquadMember *unit);
int __fastcall Unit_IsStopped(SquadMember *unit);
int __fastcall provisional_Trail_c_routine_at_0x56f40(UnitOrderTrail *trail, unsigned short x, unsigned short y);
int __fastcall PathRequest_NextId(void);
void __fastcall provisional_Unitmisc_c_routine_at_0x6cd50(SquadMember *unit);
void __fastcall provisional_sub_6cdf0(SquadMember *unit);
void __fastcall provisional_Unitmisc_c_routine_at_0x6e3b0(SquadMember *transport, SquadMember *passenger);
int __fastcall Unit_CanTransportUnit(SquadMember *transport, SquadMember *passenger);
int __fastcall provisional_Unitmisc_c_routine_at_0x6f210(SquadMember *unit, void *building);
void __fastcall Unit_ToggleAlternateType(SquadMember *unit);
void __fastcall provisional_sub_a0d50(SquadMember *unit);
void __fastcall UnitAct_ProcessOrder4(SquadMember *unit);
void __fastcall UnitAct_ProcessTerraform(SquadMember *unit);
void __fastcall provisional_Unitact_c_routine_at_0xa3790(SquadMember *unit, int fromX, int fromY, int toX, int toY);
void __fastcall provisional_sub_a44b0(SquadMember *unit);
void __fastcall InstallationServiceDispatch(SquadMember *unit, int orderType);
void __fastcall provisional_Unitact_c_routine_at_0xa4da0(SquadMember *unit);
void __fastcall UnitAct_StepTrailOrder(SquadMember *unit);
int __fastcall UnitAct_ProcessBuildOrder(SquadMember *unit);
void __fastcall provisional_Unitact_c_routine_at_0xa5b70(SquadMember *unit);
void __fastcall UnitAct_MoveToBuilding(SquadMember *unit);
void __fastcall Unitact_ActionHelper(SquadMember *unit);
void __fastcall UnitAct_SabotageBuilding(SquadMember *unit);
void __fastcall UnitAct_ProcessPowerSpike(SquadMember *unit);
void __fastcall UnitAct_ProcessEmpPulse(SquadMember *unit);
void *__fastcall Building_FindAtTile(int x, int y);
}

extern "C" int __fastcall UnitAct_ProcessOrder(SquadMember *unit) {
    if (!(unit->flags & 8) && (int)unit->orderTick <= g_gameTick) {
        if (unit->order == 0) {
            if (unit->queuedOrderType != 0) {
                unit->order = unit->queuedOrderType;
                memcpy(&unit->orderTick, unit->pendingOrder + 4, 52);
                unit->queuedOrderType = 0;
                if (unit->order == 18) {
                    unitOrderMode(unit) = 2;
                    unit->specialOrderFlag = unit->destinationX;
                }
            }
        }

        switch (unit->order) {
    case 0:
        provisional_sub_a44b0(unit);
        return 1;

    case 1:
        provisional_Unitact_c_routine_at_0xa5b70(unit);
        return 1;

    case 2:
        if (unit->motionState == 3 || unit->motionState == 4) {
            provisional_Unitact_c_routine_at_0xa3790(
                unit,
                unit->x,
                unit->y,
                unit->destinationX,
                unit->destinationY
            );
            return 1;
        }
        if (Unit_IsStopped(unit)) {
            if ((int)unit->field6c < 10) {
                unit->field6c++;
                if (abs(unit->x - unit->destinationX) > 3 ||
                    abs(unit->y - unit->destinationY) > 3) {
                    Unit_RequestMove(
                        unit,
                        unit->destinationX,
                        unit->destinationY,
                        PathRequest_NextId()
                    );
                    unit->orderTick = (unsigned)(g_gameTick + 50);
                    return 1;
                }
            } else {
                unit->field6c++;
            }
            provisional_sub_a0d50(unit);
        }
        return 1;

    case 3:
        return UnitAct_ProcessBuildOrder(unit);

    case 4:
        UnitAct_ProcessOrder4(unit);
        return 1;

    case 5:
        UnitAct_SabotageBuilding(unit);
        return 1;

    case 6:
        UnitAct_ProcessTerraform(unit);
        return 1;

    case 7:
        UnitAct_ProcessPowerSpike(unit);
        return 1;

    case 8:
        UnitAct_ProcessEmpPulse(unit);
        return 1;

    case 9:
        if (Unit_IsStopped(unit)) {
            if (unit->type->buildingSrcDstCount != 0) {
                UnitOrderTrail *tr = reinterpret_cast<UnitOrderTrail *>(unit->trail);
                if (tr != 0 && provisional_Trail_c_routine_at_0x56f40(
                        tr,
                        (unsigned short)unit->x,
                        (unsigned short)unit->y)) {
                    void *building = Building_FindAtTile(unit->x, unit->y);
                    if (building != 0) {
                        if (!provisional_Unitmisc_c_routine_at_0x6f210(unit, building)) {
                            return 1;
                        }
                    } else if (tr->owner && tr->owner->activeStage == tr->stage) {
                        provisional_Unitmisc_c_routine_at_0x6cd50(unit);
                        Unit_StopMotion(unit);
                        provisional_sub_a0d50(unit);
                        return 1;
                    }
                }
            }
            if (unitTrailNode(unit) != 0) {
                if (unitTrailWaitFlag(unit) != 0 &&
                    unitTrailNode(unit)->waitDelay != 0) {
                    unitTrailWaitFlag(unit) = 0;
                    Unit_RequestDelay(unit, unitTrailNode(unit)->waitDelay);
                    return 1;
                }
                UnitAct_StepTrailOrder(unit);
                if (unitTrailNode(unit) == 0) {
                    provisional_sub_a0d50(unit);
                }
            }
        }
        return 1;

    case 10: {
        SquadMember *target = unitFollowTarget(unit);
        if (Unit_IsStopped(unit)) {
            if (!UnitId_IsValid(&unit->destinationX)) {
                provisional_sub_a0d50(unit);
                return 1;
            }
            if (unit->moveLevel == target->moveLevel &&
                abs(unit->x - target->x) <= 1 &&
                abs(unit->y - target->y) <= 1) {
                provisional_sub_a0d50(unit);
                if (Unit_CanTransportUnit(target, unit)) {
                    provisional_Unitmisc_c_routine_at_0x6e3b0(target, unit);
                }
            } else if (unitFollowRetries(unit) <= 5) {
                Unit_RequestMove(unit, target->x, target->y, PathRequest_NextId());
                unitFollowRetries(unit)++;
            } else {
                provisional_sub_a0d50(unit);
            }
        }
        return 1;
    }

    case 11:
        UnitAct_MoveToBuilding(unit);
        return 1;

    case 12:
        Unitact_ActionHelper(unit);
        return 1;

    case 13:
        InstallationServiceDispatch(unit, 13);
        return 1;

    case 14:
        InstallationServiceDispatch(unit, 14);
        return 1;

    case 15:
        if (unit->destinationY-- <= 0) {
            provisional_sub_41cf0(unit);
            provisional_sub_41c60(unit, unit->destinationX);
            provisional_sub_a0d50(unit);
        }
        return 1;

    case 16:
        if ((int)(unit->moveRequest--) <= 0) {
            provisional_sub_41cf0(unit);
            Unit_ApplyDisguise(unit, unit->destinationX, unit->destinationY);
            provisional_sub_a0d50(unit);
        }
        return 1;

    case 17:
        if (unit->destinationX-- <= 0) {
            provisional_sub_41cf0(unit);
            provisional_sub_a0d50(unit);
        }
        return 1;

    case 18:
        provisional_Unitact_c_routine_at_0xa4da0(unit);
        return 1;

    case 19:
        if (unitPhaseProgress(unit) == 0 || unitPhaseProgress(unit) == 100) {
            Unit_ToggleAlternateType(unit);
            provisional_sub_a0d50(unit);
        }
        return 1;

    case 20:
        if (unitPhaseProgress(unit) == 0 || unitPhaseProgress(unit) == 100) {
            provisional_sub_6cdf0(unit);
            provisional_sub_a0d50(unit);
        }
        return 1;

    case 21:
        Unit_StopMotion(unit);
        provisional_sub_a0d50(unit);
        return 1;
        }
    }

    return 1;
}
