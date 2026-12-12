#include "state_views.h"
// LP64 override for src/unitmove_update.cpp (@UnitMove_Update@4).
// Uses canonical LP64 SquadMember, UnitType, UnitPart, Building, and Path layouts.

#include "building_full.h"
#include "path.h"
#include "retail_strings.h"
#include "unit.h"
#include "unit_part.h"
#include "unit_part_draw.h"
#include "unit_type.h"
#include <stddef.h>
#include <stdlib.h>

static inline int &unitPixelX(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknown134 + 0);
}
static inline int &unitPixelY(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknown134 + 4);
}
static inline int &unitSavedPendingAction(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknown190);
}
static inline Path *unitPath(SquadMember *u) {
    return reinterpret_cast<Path *>(reinterpret_cast<unsigned char *>(u) + 1024);
}
static inline int &unitPrevTileX(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknown1c8 + 8);
}
static inline int &unitPrevTileY(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknown1c8 + 12);
}
static inline unsigned char &unitCurSpeed(SquadMember *u) {
    return u->unknown1c8[16];
}
static inline unsigned char &unitTargetSpeed(SquadMember *u) {
    return u->unknown1c8[17];
}
static inline unsigned char &unitStepProgress(SquadMember *u) {
    return u->unknown1c8[18];
}
static inline unsigned char &unitDesiredFacing(SquadMember *u) {
    return u->unknown1c8[20];
}
static inline unsigned char &unitPathReady(SquadMember *u) {
    return u->unknown1e8[0];
}
static inline int partDefaultAnimId(UnitPart *p) {
    return partDrawView(p).draw.frame;
}

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern int g_gameTick;
extern int g_viewTeam;
extern void *g_msgPhaseVehicleAvail;

extern const char g_stopMoveDestMinXCond[];
extern const char retail_source_path_001d57f4[];
extern const char g_stopMoveDestMinYCond[];
extern const char retail_source_path_001d5834[];
extern const char g_stopMoveDestMaxXCond[];
extern const char retail_source_path_001d587c[];
extern const char g_stopMoveDestMaxYCond[];
extern const char retail_source_path_001d58c4[];
extern const char g_requestMoveUnitCondition[];
extern const char g_requestMoveUnitFile[];
extern const char g_requestMoveMinXCondition[];
extern const char g_requestMoveMinXFile[];
extern const char g_requestMoveMinYCondition[];
extern const char g_requestMoveMinYFile[];
extern const char g_requestMoveMaxXCondition[];
extern const char g_requestMoveMaxXFile[];
extern const char g_requestMoveMaxYCondition[];
extern const char g_requestMoveMaxYFile[];
extern const char g_unitMoveUpdateDestMinXLine2372Condition[];
extern const char g_unitMoveUpdateDestMinYLine2373Condition[];
extern const char g_unitMoveUpdateDestMaxXLine2374Condition[];
extern const char g_unitMoveUpdateDestMaxYLine2375Condition[];
extern const char g_unitMoveUpdateDestMinXLine2405Condition[];
extern const char g_unitMoveUpdateDestMinYLine2406Condition[];
extern const char g_unitMoveUpdateDestMaxXLine2407Condition[];
extern const char g_unitMoveUpdateDestMaxYLine2408Condition[];
extern const char g_unitMoveUpdateCase8ClearUnitCondition[];
extern const char g_unitMoveUpdateCase8ClearUnitTypeCondition[];
extern const char g_unitMoveUpdateCase8SetUnitCondition[];
extern const char g_unitMoveUpdateCase8SetUnitTypeCondition[];
extern const char g_unitMoveUpdateCase8PostUnitCondition[];
extern const char g_unitMoveUpdateCase9UnitCondition[];

int __fastcall provisional_Unitmisc_c_routine_at_0x70500(SquadMember *unit);
void __fastcall Unit_RefreshMotion(SquadMember *unit);
void __fastcall Unit_RefreshPartLayers(SquadMember *unit);
Building *__fastcall BuildId_Get(void *buildId);
void __fastcall Unit_ExecutePendingAction(SquadMember *unit);
int __fastcall provisional_sub_6d240(SquadMember *unit);
int __fastcall UnitPart_IsIdle(void *part);
int __fastcall provisional_sub_6a060(void *part);
int __fastcall provisional_sub_6d210(SquadMember *unit);
void __fastcall Unit_UpdateMoveCurvePosition(SquadMember *unit);
int __fastcall Unit_FaceNextPathTile(SquadMember *unit);
int __fastcall provisional_sub_43330(SquadMember *unit);
void __fastcall Part_RestartDefaultAnim(void *part);
void __fastcall Anim_Start(void *part, int animId, int speed, int flags);
void __fastcall Game_Assert(int line, const char *file, const char *cond);
void __fastcall Parts_RotateToAngle(void *part, int angle);
void __fastcall Parts_SetFacingImmediate(void *part, int angle);
void __fastcall Unit_QueuePath(SquadMember *unit);
void __fastcall Unit_SyncPositionAndRestartAnim(SquadMember *unit);
Building *__fastcall Building_FindAtTile(int x, int y);
void __fastcall Effect_PlayAt(void *effectId, int x, int y);
int __fastcall Path_GetPointFromEnd(void *path, int *outX, int *outY, int index);
SquadMember *__fastcall Unit_AtTile(int moveLevel, int x, int y);
int __fastcall Unit_TryLocalPath(SquadMember *unit, int attempts);
unsigned __fastcall PathRequest_NextId();
void __fastcall UnitPart_ResetMotion(void *part);
void __fastcall Unit_BeginMove(SquadMember *unit, int x, int y, unsigned reqId);
int __fastcall Prereq_GetSlotValue(unsigned short slotId, unsigned char team);
void __fastcall notifyOwner(SquadMember *unit, int reason);
void __fastcall Unit_EndPhase(SquadMember *unit);

static inline void rampSpeedAndAdvance(SquadMember *u) {
    unsigned char cur = unitCurSpeed(u);
    unsigned char tgt = unitTargetSpeed(u);
    if (cur < tgt) {
        int next = (int)cur + 3;
        unitCurSpeed(u) = (unsigned char)(next < (int)tgt ? next : (int)tgt);
    } else if (cur > tgt) {
        int next = (int)cur - 3;
        unitCurSpeed(u) = (unsigned char)(next > (int)tgt ? next : (int)tgt);
    }
    unitStepProgress(u) = (unsigned char)(unitStepProgress(u) + unitCurSpeed(u));
}

static inline void resetToCurrentTile(SquadMember *u) {
    unitStepProgress(u) = 0;
    unitCurSpeed(u) = 0;
    unitTargetSpeed(u) = 0;
    unitPixelX(u) = u->x * 24;
    unitPixelY(u) = u->y * 24;
    unitPrevTileX(u) = u->x;
    unitPrevTileY(u) = u->y;
    Part_RestartDefaultAnim(u->parts);
}

static inline void assertDest317(SquadMember *u) {
    if (u->moveDestinationX <= 0)
        Game_Assert(0x317, DR_STR(retail_source_path_001d57f4, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                    DR_STR(g_stopMoveDestMinXCond, "u->dest.x > 0"));
    if (u->moveDestinationY <= 0)
        Game_Assert(0x318, DR_STR(retail_source_path_001d5834, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                    DR_STR(g_stopMoveDestMinYCond, "u->dest.y > 0"));
    if (u->moveDestinationX >= g_mapWidth)
        Game_Assert(0x319, DR_STR(retail_source_path_001d587c, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                    DR_STR(g_stopMoveDestMaxXCond, "u->dest.x < map.width"));
    if (u->moveDestinationY >= g_mapHeight)
        Game_Assert(0x31a, DR_STR(retail_source_path_001d58c4, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                    DR_STR(g_stopMoveDestMaxYCond, "u->dest.y < map.height"));
}

void __fastcall UnitMove_Update(SquadMember *u) {
    if (u->flags & 0x10) {
        if (!provisional_Unitmisc_c_routine_at_0x70500(u))
            return;
        if (u->motionState == 8) {
            Unit_RefreshMotion(u);
            Unit_RefreshPartLayers(u);
        }
        return;
    }

    Building *bld = BuildId_Get(&u->destinationBuilding);
    if (bld && !g_buildingStateAllowsUpdate[bld->state])
        return;

    switch (u->motionState) {
    case 0:
        if (u->pendingAction)
            Unit_ExecutePendingAction(u);
        return;

    case 1: {
        if (!provisional_sub_6d240(u) &&
            !UnitPart_IsIdle(u->parts) &&
            !provisional_sub_6a060(u->parts) &&
            !provisional_sub_6d210(u)) {
            return;
        }
        if (unitStepProgress(u) != 0 && unitStepProgress(u) < 100) {
            Unit_UpdateMoveCurvePosition(u);
            rampSpeedAndAdvance(u);
            return;
        }
        if (Path_GetLength(unitPath(u)) != 0) {
            if (u->pendingAction != 0) {
                Path_Clear(unitPath(u));
                resetToCurrentTile(u);
                u->moveDestinationX = u->x;
                u->moveDestinationY = u->y;
                assertDest317(u);
                Unit_ExecutePendingAction(u);
                return;
            }
            if (Unit_FaceNextPathTile(u)) {
                if (!provisional_sub_43330(u))
                    return;
                if (unitStepProgress(u) >= 100) {
                    unitStepProgress(u) = (unsigned char)(unitStepProgress(u) - 100);
                    Unit_UpdateMoveCurvePosition(u);
                }
                rampSpeedAndAdvance(u);
                return;
            }
            resetToCurrentTile(u);
            Anim_Start(u->parts, partDefaultAnimId(u->parts), 0x10000, 1);
            return;
        }
        if (u->pendingAction != 0) {
            Path_Clear(unitPath(u));
            resetToCurrentTile(u);
            u->moveDestinationX = u->x;
            u->moveDestinationY = u->y;
            assertDest317(u);
            Unit_ExecutePendingAction(u);
            return;
        }
        if (provisional_sub_6d210(u) || provisional_sub_6d240(u)) {
            Parts_SetFacingImmediate(u->parts, unitDesiredFacing(u));
        } else {
            Parts_RotateToAngle(u->parts, unitDesiredFacing(u));
        }
        resetToCurrentTile(u);
        if (u->motionState == 1 &&
            (abs(u->x - u->moveDestinationX) > 4 || abs(u->y - u->moveDestinationY) > 4)) {
            Unit_QueuePath(u);
            return;
        }
        Path_Clear(unitPath(u));
        Unit_SyncPositionAndRestartAnim(u);
        u->moveDestinationX = u->x;
        u->moveDestinationY = u->y;
        assertDest317(u);
        Unit_ExecutePendingAction(u);
        if ((int)u->teamIndex == g_viewTeam &&
            u->type->unknown1af[0] &&
            u->type->moveMode == 4 &&
            u->type->moveLevel == 2) {
            Building *factory = Building_FindAtTile(u->x, u->y - 1);
            if (factory && UnitId_GetUnit(&factory->attachedUnits[4]) == u && u->order == 12) {
                Effect_PlayAt(g_msgPhaseVehicleAvail, u->x, u->y);
            }
        }
        return;
    }

    case 2: {
        SquadMember *blocker = 0;
        int cancelMove = 0;
        int nx = 0, ny = 0;
        int hasPoint = Path_GetPointFromEnd(unitPath(u), &nx, &ny, 0);
        if (hasPoint) {
            blocker = Unit_AtTile(u->moveLevel, nx, ny);
            if (blocker) {
                if (blocker->motionState == 0) {
                    if (blocker->order == 0) {
                        cancelMove = (Unit_TryLocalPath(blocker, 0) == 0) ? 1 : 0;
                    } else if (blocker->x != u->moveDestinationX || blocker->y != u->moveDestinationY) {
                        hasPoint = 0;
                    }
                } else if (u->type->buildingSrcDstCount) {
                    u->waitUntil = (unsigned)(g_gameTick + 2);
                } else {
                    int bx = 0, by = 0;
                    if (Path_GetPointFromEnd(unitPath(blocker), &bx, &by, 0)) {
                        cancelMove = (u->x == bx && u->y == by) ? 1 : 0;
                    }
                    if (cancelMove) {
                        Unit_ExecutePendingAction(u);
                        return;
                    }
                    if ((int)u->waitUntil <= g_gameTick) {
                        hasPoint = 0;
                    }
                }
            }
        }
        if (cancelMove || u->pendingAction != 0) {
            Unit_ExecutePendingAction(u);
            return;
        }
        if (!hasPoint) {
            unsigned reqId = PathRequest_NextId();
            int dx = u->moveDestinationX;
            int dy = u->moveDestinationY;
            if (!u)
                Game_Assert(0x7fd, DR_STR(g_requestMoveUnitFile, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                            DR_STR(g_requestMoveUnitCondition, "u"));
            if (dx <= 0)
                Game_Assert(0x7fe, DR_STR(g_requestMoveMinXFile, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                            DR_STR(g_requestMoveMinXCondition, "x > 0"));
            if (dy <= 0)
                Game_Assert(0x7ff, DR_STR(g_requestMoveMinYFile, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                            DR_STR(g_requestMoveMinYCondition, "y > 0"));
            if (g_mapWidth <= dx)
                Game_Assert(0x800, DR_STR(g_requestMoveMaxXFile, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                            DR_STR(g_requestMoveMaxXCondition, "x < map.width"));
            if (g_mapHeight <= dy)
                Game_Assert(0x801, DR_STR(g_requestMoveMaxYFile, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                            DR_STR(g_requestMoveMaxYCondition, "y < map.height"));
            if (u->motionState == 1 || (u->flags & 8)) {
                u->pendingDelayOrX = (unsigned)dx;
                u->pendingY = dy;
                u->pendingMoveRequest = reqId;
                u->pendingAction = 3;
            } else {
                UnitPart_ResetMotion(u->parts);
                Unit_BeginMove(u, dx, dy, reqId);
            }
            return;
        }
        if (blocker)
            return;
        u->motionState = 1;
        if (u->moveDestinationX <= 0)
            Game_Assert(0x944, DR_STR(retail_source_path_001d57f4, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                        DR_STR(g_unitMoveUpdateDestMinXLine2372Condition, "u->dest.x > 0"));
        if (u->moveDestinationY <= 0)
            Game_Assert(0x945, DR_STR(retail_source_path_001d57f4, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                        DR_STR(g_unitMoveUpdateDestMinYLine2373Condition, "u->dest.y > 0"));
        if (u->moveDestinationX >= g_mapWidth)
            Game_Assert(0x946, DR_STR(retail_source_path_001d57f4, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                        DR_STR(g_unitMoveUpdateDestMaxXLine2374Condition, "u->dest.x < map.width"));
        if (u->moveDestinationY >= g_mapHeight)
            Game_Assert(0x947, DR_STR(retail_source_path_001d57f4, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                        DR_STR(g_unitMoveUpdateDestMaxYLine2375Condition, "u->dest.y < map.height"));
        return;
    }

    case 3:
        if (u->pendingAction != 0) {
            u->activeMoveRequest = 0;
            Unit_ExecutePendingAction(u);
            return;
        }
        if (unitPathReady(u)) {
            u->activeMoveRequest = 0;
            u->motionState = 1;
        }
        return;

    case 4:
        if (u->pendingAction != 0) {
            Unit_ExecutePendingAction(u);
            return;
        }
        if ((int)u->waitUntil > g_gameTick)
            return;
        u->motionState = (Path_GetLength(unitPath(u)) != 0) ? 1 : 0;
        if (u->motionState == 1) {
            if (u->moveDestinationX <= 0)
                Game_Assert(0x965, DR_STR(retail_source_path_001d57f4, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                            DR_STR(g_unitMoveUpdateDestMinXLine2405Condition, "u->dest.x > 0"));
            if (u->moveDestinationY <= 0)
                Game_Assert(0x966, DR_STR(retail_source_path_001d57f4, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                            DR_STR(g_unitMoveUpdateDestMinYLine2406Condition, "u->dest.y > 0"));
            if (u->moveDestinationX >= g_mapWidth)
                Game_Assert(0x967, DR_STR(retail_source_path_001d57f4, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                            DR_STR(g_unitMoveUpdateDestMaxXLine2407Condition, "u->dest.x < map.width"));
            if (u->moveDestinationY >= g_mapHeight)
                Game_Assert(0x968, DR_STR(retail_source_path_001d57f4, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                            DR_STR(g_unitMoveUpdateDestMaxYLine2408Condition, "u->dest.y < map.height"));
        }
        return;

    case 5:
    case 6:
    case 7: {
        int allIdle = 1;
        UnitPart *p = u->parts;
        while (p && allIdle) {
            allIdle = UnitPart_IsIdle(p);
            p = p->next;
        }
        if ((allIdle & 0xff) || u->pendingAction != 0)
            Unit_ExecutePendingAction(u);
        return;
    }

    case 8: {
        if (u->order == 2 || u->order == 1) {
            int prev = u->pendingAction;
            u->pendingAction = 9;
            unitSavedPendingAction(u) = prev;
            Unit_ExecutePendingAction(u);
            return;
        }
        if (u->pendingAction == 9) {
            unitSavedPendingAction(u) = 0;
            u->pendingAction = 9;
            Unit_ExecutePendingAction(u);
            return;
        }
        if (!u)
            Game_Assert(0x5eb, DR_STR(retail_source_path_001d57f4, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                        DR_STR(g_unitMoveUpdateCase8ClearUnitCondition, "u"));
        if (!u->type)
            Game_Assert(0x5ec, DR_STR(retail_source_path_001d57f4, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                        DR_STR(g_unitMoveUpdateCase8ClearUnitTypeCondition, "u->type"));
        int lowHp = 0;
        if (u->flags & 8) {
            int unphaseHealthPct = *reinterpret_cast<const int *>(u->type->unknownce8 + (0xf08 - 0xce8));
            int pct = (u->health * 100) / u->type->maxHealth;
            lowHp = (pct < unphaseHealthPct) ? 1 : 0;
        }
        if (lowHp) {
            unitSavedPendingAction(u) = 0;
            u->pendingAction = 9;
            Unit_ExecutePendingAction(u);
            return;
        }
        if (!u)
            Game_Assert(0x5ff, DR_STR(retail_source_path_001d57f4, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                        DR_STR(g_unitMoveUpdateCase8SetUnitCondition, "u"));
        if (!u->type)
            Game_Assert(0x600, DR_STR(retail_source_path_001d57f4, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                        DR_STR(g_unitMoveUpdateCase8SetUnitTypeCondition, "u->type"));
        int lostPhase = 0;
        if (u->flags & 8) {
            const unsigned char *phasePrereqObj =
                *reinterpret_cast<const unsigned char *const *>(u->type->unknownce8 + (0xf50 - 0xce8));
            if (!phasePrereqObj) {
                lostPhase = 1;
            } else {
                unsigned short slot = *reinterpret_cast<const unsigned short *>(phasePrereqObj + 0x238);
                lostPhase = (Prereq_GetSlotValue(slot, u->teamIndex) <= 0) ? 1 : 0;
            }
        }
        if (!lostPhase)
            return;
        SquadMember *occ = 0;
        if (!u)
            Game_Assert(0x6e1, DR_STR(retail_source_path_001d57f4, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                        DR_STR(g_unitMoveUpdateCase8PostUnitCondition, "u"));
        if (u->moveLevel == 1) {
            occ = Unit_AtTile(0, u->x, u->y);
        } else if (u->moveLevel == 2) {
            occ = Unit_AtTile(1, u->x, u->y);
        }
        if (occ) {
            notifyOwner(u, 0);
            return;
        }
        unitSavedPendingAction(u) = 0;
        u->pendingAction = 9;
        Unit_ExecutePendingAction(u);
        return;
    }

    case 9: {
        SquadMember *occ = 0;
        if (!u)
            Game_Assert(0x6cc, DR_STR(retail_source_path_001d57f4, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                        DR_STR(g_unitMoveUpdateCase9UnitCondition, "u"));
        if (u->moveLevel == 1) {
            occ = Unit_AtTile(0, u->x, u->y);
        } else if (u->moveLevel == 2) {
            occ = Unit_AtTile(1, u->x, u->y);
            if (!occ)
                occ = Unit_AtTile(0, u->x, u->y);
        }
        if (occ) {
            if (occ->motionState == 0)
                Unit_TryLocalPath(occ, 0);
            return;
        }
        int saved = unitSavedPendingAction(u);
        Unit_EndPhase(u);
        if (saved)
            u->pendingAction = saved;
        Unit_ExecutePendingAction(u);
        return;
    }

    default:
        return;
    }
}
}
