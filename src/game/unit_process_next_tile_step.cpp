// LP64 override for src/unit_process_next_tile_step.cpp (Unit_ProcessNextTileStep, RVA 0x44110).
// Uses canonical LP64 SquadMember (unit.h), UnitType (unit_type.h), and 32-byte ActTarget32
// at offset 120 (&unit->order + 8), matching unit_check_motion_range.cpp and unitact_a5b70.cpp.

#include "retail_strings.h"
#include "unit.h"
#include "unit_part.h"
#include "unit_type.h"

struct alignas(8) ActTarget32 {
    int type;
    int pad04;
    SquadMember *unit;
    int unitId;
    unsigned char raw[12];
};
static_assert(sizeof(ActTarget32) == 32, "ActTarget32 must be 32 bytes on LP64");

struct ActOrderView {
    int type;                       // offset 112
    unsigned int tick;              // offset 116
    ActTarget32 target;             // offset 120..151 (32B, align 8)
    int chaseOriginX;               // offset 152
    int chaseOriginY;               // offset 156
    int guardX;                     // offset 160
    int guardY;                     // offset 164
    int shotFlags;                  // offset 168
    int shotLimit;                  // offset 172
};

static inline ActOrderView *unitOrderView(SquadMember *u) {
    return reinterpret_cast<ActOrderView *>(&u->order);
}
static inline int &unitChaseMode(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknownc8 + 0);
}
static inline int &unitActionMode(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknownc8 + 4);
}
static inline int &unitHeldState(SquadMember *u) {
    // i386 +0x100 -> SquadMember::unknowne4 + (0x100 - 0xe4) + 4B pointer alignment after morphUnitType (+0xfc)
    // morphUnitType is at 328 (8B -> 336), so heldState is at 336, heldTimer at 340, heldProgress at 344.
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(u) + 336);
}
static inline int &unitHeldTimer(SquadMember *u) {
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(u) + 340);
}
static inline int &unitHeldProgress(SquadMember *u) {
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(u) + 344);
}
static inline int &unitPixelX(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknown134 + 0);
}
static inline int &unitPixelY(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknown134 + 4);
}
static inline int &unitStopTileX(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknown1c8 + 8);
}
static inline int &unitStopTileY(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknown1c8 + 12);
}
static inline unsigned char &unitMoveFlag1d8(SquadMember *u) {
    return u->unknown1c8[0x1d8 - 0x1c8];
}
static inline unsigned char &unitMoveFlag1d9(SquadMember *u) {
    return u->unknown1c8[0x1d9 - 0x1c8];
}
static inline unsigned char &unitMoveFlag1da(SquadMember *u) {
    return u->unknown1c8[0x1da - 0x1c8];
}
static inline int unitTypeCaptureTime(const UnitType *t) {
    // tfunit_91030.cpp: grabValue (i386 +0xe44) -> LP64 +16 after empExplosion/terraformExplosion ptrs.
    return *reinterpret_cast<const int *>(t->unknownce8 + (0xe44 - 0xce8) + 16);
}
static inline int unitTypeCrushPower(const UnitType *t) {
    return *reinterpret_cast<const int *>(t->unknownce8 + (0xef0 - 0xce8) + 16);
}
static inline int unitTypeCrushDefense(const UnitType *t) {
    return *reinterpret_cast<const int *>(t->unknownce8 + (0xef4 - 0xce8) + 16);
}
static inline void *unitTypeCrushSound(UnitType *t) {
    return const_cast<unsigned char *>(t->unknownce8 + (0xef8 - 0xce8) + 16);
}

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern int g_viewTeam;
extern unsigned char g_teamLockRelationships;
extern void *g_relationshipPathEffect;
extern void *g_msgUnitCaptured;

extern const char retail_source_path_001d58ec[];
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

int __fastcall Team_GetRelationship(int teamA, int teamB);
void __fastcall provisional_team_1bb0(int teamA, int teamB, int rel);
void __fastcall provisional_Team_c_routine_at_0x1d20(int attackerTeam, int victimTeam, int x, int y);
void __fastcall Path_Clear(void *path);
int __fastcall UnitId_IsValid(void *unitId);
SquadMember *__fastcall UnitId_GetUnit(void *unitId);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Unit_CheckShotCandidate(SquadMember *unit, void *target, int shotFlags);
void __fastcall Unit_BeginMove(SquadMember *unit, int x, int y, unsigned request);
void __fastcall Unit_ExecutePendingAction(SquadMember *unit);
void __fastcall Gamemsg_Play(void *msgId);
void __fastcall Effect_PlayAt(void *effectId, int x, int y);
int __fastcall Part_CanFireAtTarget(UnitPart *part, void *target);
void __fastcall UnitPart_ResetMotion(UnitPart *part);
void __fastcall Part_RestartDefaultAnim(UnitPart *part);
unsigned __fastcall Line_HypotenuseAt(int dx, int dy, const char *file, int line);
unsigned __fastcall PathRequest_NextId();
SquadMember *__fastcall Unit_AtTile(int level, int x, int y);
void __fastcall provisional_sub_6cdf0(SquadMember *unit);
void __fastcall provisional_Unitmisc_c_routine_at_0x6e3b0(SquadMember *carrier, SquadMember *passenger);
int __fastcall Unit_CanTransportUnit(SquadMember *carrier, SquadMember *passenger);
void __fastcall Unit_UnloadFirstHeldUnit(SquadMember *carrier);
void __fastcall notifyOwner(SquadMember *unit, int reason);
void __fastcall Unit_ToggleAlternateType(SquadMember *unit);
void __fastcall Endcond_RecordDeadItem(int victimId, int attackerTeam);
void __fastcall provisional_sub_a0d50(SquadMember *unit);
void __fastcall Unit_MoveTo(SquadMember *unit, int x, int y);
int __fastcall provisional_Unitact_c_routine_at_0xa3790(
    SquadMember *unit, int x, int y, int destX, int destY);
void __fastcall IgiEvent_PlayPositionalSound(void *sound, int x, int y, int unitId);
int __fastcall Target_IsValid(void *target);
}

static inline int Unit_AbsInt(int v) {
    return v < 0 ? -v : v;
}

static inline int Unit_CanAttackTarget(SquadMember *unit, ActTarget32 *target) {
    if (Target_IsValid(target) && (unit->flags & 0x100)) {
        for (UnitPart *part = unit->parts; part; part = part->next) {
            if (Part_CanFireAtTarget(part, target)) {
                return 1;
            }
        }
        if (target->type == 2) {
            SquadMember *targetUnit = UnitId_GetUnit(&target->unit);
            if (targetUnit && (targetUnit->type->flags & 0x400) &&
                (unit->type->flags & 0x10001)) {
                return 1;
            }
        }
    }
    return 0;
}

static inline void Unit_StopAtCurrentTile(SquadMember *unit) {
    Path_Clear(reinterpret_cast<unsigned char *>(unit) + 1024);
    unitMoveFlag1da(unit) = 0;
    unitMoveFlag1d8(unit) = 0;
    unitMoveFlag1d9(unit) = 0;
    unitPixelX(unit) = unit->x * 24;
    unitPixelY(unit) = unit->y * 24;
    unitStopTileX(unit) = unit->x;
    unitStopTileY(unit) = unit->y;
    Part_RestartDefaultAnim(unit->parts);
    unit->moveDestinationX = unit->x;
    unit->moveDestinationY = unit->y;
    if (unit->moveDestinationX <= 0) {
        DR_ASSERT_FILE_AT(
            791, retail_source_path_001d57f4, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c",
            g_stopMoveDestMinXCond, "u->move.desttilepos.x>0");
    }
    if (unit->moveDestinationY <= 0) {
        DR_ASSERT_FILE_AT(
            792, retail_source_path_001d5834, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c",
            g_stopMoveDestMinYCond, "u->move.desttilepos.y>0");
    }
    if (unit->moveDestinationX >= g_mapWidth) {
        DR_ASSERT_FILE_AT(
            793, retail_source_path_001d587c, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c",
            g_stopMoveDestMaxXCond, "u->move.desttilepos.x<mapsizex");
    }
    if (unit->moveDestinationY >= g_mapHeight) {
        DR_ASSERT_FILE_AT(
            794, retail_source_path_001d58c4, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c",
            g_stopMoveDestMaxYCond, "u->move.desttilepos.y<mapsizey");
    }
    Unit_ExecutePendingAction(unit);
}

static inline void Unit_RequestMoveInline(
    SquadMember *unit, int x, int y, unsigned request) {
    if (!unit) {
        DR_ASSERT_FILE_AT(
            2045, g_requestMoveUnitFile, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c",
            g_requestMoveUnitCondition, "u");
    }
    if (x <= 0) {
        DR_ASSERT_FILE_AT(
            2046, g_requestMoveMinXFile, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c",
            g_requestMoveMinXCondition, "x > 0");
    }
    if (y <= 0) {
        DR_ASSERT_FILE_AT(
            2047, g_requestMoveMinYFile, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c",
            g_requestMoveMinYCondition, "y > 0");
    }
    if (x >= g_mapWidth) {
        DR_ASSERT_FILE_AT(
            2048, g_requestMoveMaxXFile, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c",
            g_requestMoveMaxXCondition, "x < mapsizex");
    }
    if (y >= g_mapHeight) {
        DR_ASSERT_FILE_AT(
            2049, g_requestMoveMaxYFile, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c",
            g_requestMoveMaxYCondition, "y < mapsizey");
    }
    if (unit->motionState != 1 && !(unit->flags & 8)) {
        UnitPart_ResetMotion(unit->parts);
        Unit_BeginMove(unit, x, y, request);
    } else {
        unit->pendingDelayOrX = static_cast<unsigned>(x);
        unit->pendingY = y;
        unit->pendingAction = 3;
        unit->pendingMoveRequest = request;
    }
}

extern "C" unsigned char __fastcall Unit_ProcessNextTileStep(
    SquadMember *unit, int nextX, int nextY) {
    SquadMember *occupant = Unit_AtTile(unit->moveLevel, nextX, nextY);
    ActOrderView *ord = unitOrderView(unit);

    switch (unit->order) {
    case 1: {
        ActTarget32 *target = &ord->target;
        if (unit->type->flags & 1) {
            if (target->type == 2) {
                SquadMember *targetUnit = UnitId_GetUnit(&target->unit);
                if (targetUnit && occupant == targetUnit) {
                    if (!Unit_CanTransportUnit(unit, targetUnit) && unitHeldState(unit) == 0) {
                        Unit_UnloadFirstHeldUnit(unit);
                    }
                    if (Unit_CanTransportUnit(unit, targetUnit) && unitHeldState(unit) == 0) {
                        unsigned char playedRelMsg = 0;
                        provisional_Unitmisc_c_routine_at_0x6e3b0(unit, targetUnit);
                        occupant = 0;
                        unitHeldState(unit) = 1;
                        unitHeldTimer(unit) = unitTypeCaptureTime(unit->type);
                        unitHeldProgress(unit) = 0;
                        if (unit->teamIndex < 8 && targetUnit->teamIndex < 8) {
                            if (Team_GetRelationship(unit->teamIndex, targetUnit->teamIndex) == 2) {
                                provisional_team_1bb0(
                                    unit->teamIndex, targetUnit->teamIndex, 1);
                                if (static_cast<int>(targetUnit->teamIndex) == g_viewTeam &&
                                    g_teamLockRelationships == 0) {
                                    playedRelMsg = 1;
                                    Gamemsg_Play(g_relationshipPathEffect);
                                }
                            }
                            if (Team_GetRelationship(targetUnit->teamIndex, unit->teamIndex) == 2) {
                                provisional_team_1bb0(
                                    targetUnit->teamIndex, unit->teamIndex, 1);
                                if (static_cast<int>(unit->teamIndex) == g_viewTeam &&
                                    !playedRelMsg && g_teamLockRelationships == 0) {
                                    Gamemsg_Play(g_relationshipPathEffect);
                                }
                            }
                        }
                        if (static_cast<int>(unit->teamIndex) == g_viewTeam) {
                            Effect_PlayAt(g_msgUnitCaptured, unit->x, unit->y);
                        }
                    }
                    provisional_sub_a0d50(unit);
                }
            }
            break;
        }
        if (Target_IsValid(target) && Unit_CanAttackTarget(unit, target)) {
            int shotResult = Unit_CheckShotCandidate(unit, target, ord->shotFlags);
            if (shotResult != 0 &&
                !((unit->type->flags & 0x08000000) && ord->shotLimit > 0 && shotResult == 4)) {
                if (unitChaseMode(unit) == 1) {
                    unsigned maxDist = static_cast<unsigned>(unit->type->seeingRange) * 100;
                    unsigned dist = Line_HypotenuseAt(
                        Unit_AbsInt(nextX - ord->chaseOriginX),
                        Unit_AbsInt(nextY - ord->chaseOriginY),
                        DR_STR(retail_source_path_001d58ec, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c"),
                        953);
                    if (maxDist < dist) {
                        Unit_MoveTo(unit, ord->chaseOriginX, ord->chaseOriginY);
                        return 0;
                    }
                }
                break;
            }
        }
        Unit_StopAtCurrentTile(unit);
        return 0;
    }
    case 2:
    case 9:
    case 18:
        if (unitActionMode(unit) != 0) {
            if (unitActionMode(unit) == 1) {
                if (provisional_Unitact_c_routine_at_0xa3790(
                        unit, unit->x, unit->y, unit->moveDestinationX, unit->moveDestinationY) != 0) {
                    return 0;
                }
            } else {
                if (provisional_Unitact_c_routine_at_0xa3790(unit, unit->x, unit->y, -1, -1) != 0) {
                    return 0;
                }
            }
        }
        break;
    case 10: {
        // Order 10 stores a UnitId at &unit->destinationX (offset 128, matching unitact_process_order.cpp)
        void *followId = &unit->destinationX;
        if (!UnitId_IsValid(followId)) {
            Unit_StopAtCurrentTile(unit);
            return 0;
        }
        SquadMember *followUnit = UnitId_GetUnit(followId);
        if (!followUnit) {
            Unit_StopAtCurrentTile(unit);
            return 0;
        }
        if (followUnit->motionState == 1) {
            if (followUnit->moveDestinationX != unit->moveDestinationX ||
                followUnit->moveDestinationY != unit->moveDestinationY) {
                Unit_RequestMoveInline(
                    unit, followUnit->moveDestinationX, followUnit->moveDestinationY,
                    PathRequest_NextId());
                return 0;
            }
            break;
        }
        if (followUnit->moveLevel == unit->moveLevel &&
            Unit_AbsInt(unit->x - followUnit->x) <= 1 &&
            Unit_AbsInt(unit->y - followUnit->y) <= 1) {
            Unit_StopAtCurrentTile(unit);
            break;
        }
        if (unit->moveDestinationX != followUnit->x ||
            unit->moveDestinationY != followUnit->y) {
            Unit_RequestMoveInline(
                unit, followUnit->x, followUnit->y, PathRequest_NextId());
            return 0;
        }
        break;
    }
    case 19:
        Unit_StopAtCurrentTile(unit);
        Unit_ToggleAlternateType(unit);
        provisional_sub_a0d50(unit);
        return 0;
    case 20:
        Unit_StopAtCurrentTile(unit);
        provisional_sub_6cdf0(unit);
        provisional_sub_a0d50(unit);
        return 0;
    default:
        break;
    }

    if (occupant != 0) {
        if (unitTypeCrushPower(unit->type) > unitTypeCrushDefense(occupant->type) &&
            Team_GetRelationship(unit->teamIndex, occupant->teamIndex) == 1) {
            IgiEvent_PlayPositionalSound(
                unitTypeCrushSound(occupant->type), unit->x, unit->y, unit->id);
            provisional_Team_c_routine_at_0x1d20(unit->teamIndex, occupant->teamIndex, unit->x, unit->y);
            if (unit->flags & 0x200) {
                Endcond_RecordDeadItem(occupant->id, unit->teamIndex);
            }
            notifyOwner(occupant, 0);
        }
    }
    return 1;
}
