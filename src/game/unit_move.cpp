#include "player_path.h"
#include "unit.h"

#include "unit_part.h"

extern "C" {
extern unsigned g_gameTick;
void __fastcall UnitPart_ResetMotion(UnitPart *part);
void __fastcall Unit_RefreshMotion(SquadMember *unit);
extern int g_mapWidth;
extern int g_mapHeight;
void __fastcall Unit_BeginMove(SquadMember *unit, int x, int y, unsigned request);

extern const char g_requestMoveUnitCondition[] = "u";
extern const char g_requestMoveUnitFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmove.c";
extern const char g_requestMoveMinXCondition[] = "x > 0";
extern const char g_requestMoveMinXFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmove.c";
extern const char g_requestMoveMinYCondition[] = "y > 0";
extern const char g_requestMoveMinYFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmove.c";
extern const char g_requestMoveMaxXCondition[] = "x < mapsizex";
extern const char g_requestMoveMaxXFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmove.c";
extern const char g_requestMoveMaxYCondition[] = "y < mapsizey";
extern const char g_requestMoveMaxYFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmove.c";
}

extern "C" void __fastcall Unit_StopMotion(SquadMember *unit) {
    PlayerPath::cancel(unit);
    if (unit->motionState != 1 && !(unit->flags & 8)) {
        UnitPart_ResetMotion(unit->parts);
        unit->motionState = 0;
        for (UnitPart *part = unit->parts; part; part = part->next)
            UnitPart_ResetMotion(part);
        Unit_RefreshMotion(unit);
    } else {
        unit->pendingAction = 1;
    }
}

extern "C" void __fastcall Game_Assert(int line, const char *file, const char *condition);

extern "C" {
void __fastcall Unit_QueuePath(SquadMember *unit);

extern const char g_beginMoveMinXCondition[] = "x > 0";
extern const char g_beginMoveMinXFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmove.c";
extern const char g_beginMoveMinYCondition[] = "y > 0";
extern const char g_beginMoveMinYFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmove.c";
extern const char g_beginMoveMaxXCondition[] = "x < mapsizex";
extern const char g_beginMoveMaxXFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmove.c";
extern const char g_beginMoveMaxYCondition[] = "y < mapsizey";
extern const char g_beginMoveMaxYFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmove.c";
extern const char g_beginMoveTileMinXCondition[] = "u->move.desttilepos.x>0";
extern const char g_beginMoveTileMinXFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmove.c";
extern const char g_beginMoveTileMinYCondition[] = "u->move.desttilepos.y>0";
extern const char g_beginMoveTileMinYFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmove.c";
extern const char g_beginMoveTileMaxXCondition[] = "u->move.desttilepos.x<mapsizex";
extern const char g_beginMoveTileMaxXFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmove.c";
extern const char g_beginMoveTileMaxYCondition[] = "u->move.desttilepos.y<mapsizey";
extern const char g_beginMoveTileMaxYFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmove.c";
}

extern "C" void __fastcall Unit_BeginMove(SquadMember *unit, int x, int y, unsigned request) {
    if (x <= 0)
        Game_Assert(1781, g_beginMoveMinXFile, g_beginMoveMinXCondition);
    if (y <= 0)
        Game_Assert(1782, g_beginMoveMinYFile, g_beginMoveMinYCondition);
    if (x >= g_mapWidth)
        Game_Assert(1783, g_beginMoveMaxXFile, g_beginMoveMaxXCondition);
    if (y >= g_mapHeight)
        Game_Assert(1784, g_beginMoveMaxYFile, g_beginMoveMaxYCondition);

    if (unit->field08 == 2) {
        unit->moveDestinationX = unit->x;
        unit->moveDestinationY = unit->y;
        if (unit->moveDestinationX <= 0)
            Game_Assert(1791, g_beginMoveTileMinXFile, g_beginMoveTileMinXCondition);
        if (unit->moveDestinationY <= 0)
            Game_Assert(1792, g_beginMoveTileMinYFile, g_beginMoveTileMinYCondition);
        if (unit->moveDestinationX >= g_mapWidth)
            Game_Assert(1793, g_beginMoveTileMaxXFile, g_beginMoveTileMaxXCondition);
        if (unit->moveDestinationY >= g_mapHeight)
            Game_Assert(1794, g_beginMoveTileMaxYFile, g_beginMoveTileMaxYCondition);
        unit->motionState = 0;
        unit->activeMoveRequest = request;
    } else {
        unit->moveDestinationX = x;
        unit->moveDestinationY = y;
        unit->activeMoveRequest = request;
        if (unit->x == x && unit->y == y)
            unit->motionState = 0;
        else
            Unit_QueuePath(unit);
    }
    Unit_RefreshMotion(unit);
}

extern "C" void __fastcall Unit_RequestMove(SquadMember *unit, int x, int y, unsigned request) {
    if (!unit)
        Game_Assert(2045, g_requestMoveUnitFile, g_requestMoveUnitCondition);
    if (x <= 0)
        Game_Assert(2046, g_requestMoveMinXFile, g_requestMoveMinXCondition);
    if (y <= 0)
        Game_Assert(2047, g_requestMoveMinYFile, g_requestMoveMinYCondition);
    if (x >= g_mapWidth)
        Game_Assert(2048, g_requestMoveMaxXFile, g_requestMoveMaxXCondition);
    if (y >= g_mapHeight)
        Game_Assert(2049, g_requestMoveMaxYFile, g_requestMoveMaxYCondition);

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

extern "C" {
int __fastcall Unit_MoveLevelForType(int moveType);
SquadMember *__fastcall Unit_AtTile(int level, int x, int y);
void __fastcall Unit_RemoveFromTile(SquadMember *unit);
void __fastcall Unit_AddToTile(SquadMember *unit);

extern const char g_moveTypeCondition[] = "u";
extern const char g_moveTypeFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmove.c";
}

static inline int setMoveType(SquadMember *unit, int moveType) {
    if (!unit)
        Game_Assert(1323, g_moveTypeFile, g_moveTypeCondition);
    if (unit->field08 == moveType)
        return 1;
    int level = Unit_MoveLevelForType(moveType);
    int onMap = (unit->flags & 2) ? -1 : 0;
    if (onMap) {
        if (Unit_AtTile(level, unit->x, unit->y))
            return 0;
        Unit_RemoveFromTile(unit);
    }
    unit->field08 = moveType;
    unit->moveLevel = level;
    if (onMap)
        Unit_AddToTile(unit);
    return 1;
}



extern "C" void __fastcall Unit_RequestDelay(SquadMember *unit, unsigned delay) {
    if (unit->motionState != 1 && !(unit->flags & 8)) {
        UnitPart_ResetMotion(unit->parts);
        unsigned tick = g_gameTick;
        unit->motionState = 4;
        unit->waitUntil = tick + delay;
        Unit_RefreshMotion(unit);
    } else {
        unit->pendingAction = 2;
        unit->pendingDelayOrX = delay;
    }
}

extern "C" int __fastcall Unit_IsStopped(SquadMember *unit) {
    return unit->motionState == 0;
}

extern "C" void __fastcall Unit_ReserveLocalPath(SquadMember *unit) {
    unit->motionState = 2;
    unit->waitUntil = g_gameTick + 100;
}


#include "unit_type.h"
#include <string.h>

extern "C" {
extern const char phaseUnit[], phaseFile[], prepareUnit[], prepareFile[];
extern const char prepareType[], prepareTypeFile[];
int __fastcall provisional_sub_419a0(SquadMember *unit);
void __fastcall provisional_sub_a0d50(SquadMember *unit);
void __fastcall PhaseEffect_AddUnit(const SquadMember *unit);
void __fastcall Unit_StartPartOperation(SquadMember *unit, int value, int mode);
void __fastcall Gamemsg_Play(void *effect);
extern int g_viewTeam;
extern void *phaseEffectA, *phaseEffectB;
}

extern "C" void __fastcall provisional_sub_42210(SquadMember *unit) {
    if (!unit)
        Game_Assert(2163, phaseFile, phaseUnit);
    if (!provisional_sub_419a0(unit))
        return;
    if (unit->motionState != 1 && !(unit->flags & 8)) {
        UnitPart_ResetMotion(unit->parts);
        if (!unit)
            Game_Assert(1366, prepareFile, prepareUnit);
        if (!unit->type)
            Game_Assert(1367, prepareTypeFile, prepareType);
        provisional_sub_a0d50(unit);
        if (!setMoveType(unit, 4)) {
            unit->motionState = 0;
        } else {
            unit->flags |= 8;
            PhaseEffect_AddUnit(unit);
            Unit_StartPartOperation(unit, *reinterpret_cast<const int *>(
                unit->type->unknownce8 + (0xf5c - 0xce8)), 2);
            unit->motionState = 8;
            if (unit->teamIndex == g_viewTeam) {
                Gamemsg_Play(phaseEffectA);
                Gamemsg_Play(phaseEffectB);
            }
        }
        Unit_RefreshMotion(unit);
    } else {
        unit->pendingAction = 8;
    }
}

// Compile with the recovered Unitmove.c functions and their shared inline helper.

extern "C" {
extern const char endPhaseUnit[] = "u";
extern const char endPhaseType[] = "u->type";
extern const char retail_source_path_001d5a44[] = "D:\\Dev\\Projects\\DarkReign\\Unitmove.c";
extern const char retail_source_path_001d5a74[] = "D:\\Dev\\Projects\\DarkReign\\Unitmove.c";
void __fastcall PhaseEffect_RemoveUnit(int unitId);
void __fastcall Unit_RefreshPartLayers(SquadMember *unit);
}

extern "C" int __fastcall Unit_SetMoveType(SquadMember *unit, int moveType) { return setMoveType(unit, moveType); }
extern "C" int __fastcall Unit_EndPhase(SquadMember *unit) {
    if (!unit)
        Game_Assert(1420, retail_source_path_001d5a44, endPhaseUnit);
    if (!unit->type)
        Game_Assert(1421, retail_source_path_001d5a74, endPhaseType);

    if (!setMoveType(unit, unit->type->moveMode))
        return 0;
    unit->flags &= ~8u;
    PhaseEffect_RemoveUnit(unit->id);
    Unit_RefreshMotion(unit);
    Unit_RefreshPartLayers(unit);
    Unit_StartPartOperation(unit, *reinterpret_cast<const int *>(
        unit->type->unknownce8 + (0xf5c - 0xce8)), 3);
    if (unit->order != 2 && unit->order != 1)
        provisional_sub_a0d50(unit);
    if (unit->teamIndex == g_viewTeam) {
        Gamemsg_Play(phaseEffectA);
        Gamemsg_Play(phaseEffectB);
    }
    return 1;
}


// Shared return layout from src/map.cpp.
union CornerCode {
    unsigned value;
    struct {
        unsigned topLeft : 4;
        unsigned topRight : 4;
        unsigned bottomRight : 4;
        unsigned bottomLeft : 4;
        unsigned mode : 2;
        unsigned first : 3;
        unsigned second : 3;
    } bits;
};

extern "C" {
extern const char phaseCheckUnit[], phaseCheckType[];
extern const char retail_source_path_001d5aa0[], retail_source_path_001d5ad0[];
int __fastcall Prereq_GetSlotValue(unsigned short prereq, unsigned char team);
CornerCode __fastcall provisional_sub_3cbf0(int x, int y);
}

extern "C" int __fastcall provisional_sub_419a0(SquadMember *unit) {
    if (!unit)
        Game_Assert(1459, retail_source_path_001d5aa0, phaseCheckUnit);
    if (!unit->type)
        Game_Assert(1460, retail_source_path_001d5ad0, phaseCheckType);
    if (!(unit->flags & 2))
        return 0;
    if (!(unit->type->flags & 0x20000000))
        return 0;
    if (unit->flags & 8)
        return 0;
    const UnitType *type = unit->type;
    int minimum = *reinterpret_cast<const int *>(type->unknownce8 + (0xf08 - 0xce8));
    if (unit->health * 100 / type->maxHealth < minimum)
        return 0;
    const char *building = *reinterpret_cast<const char *const *>(type->unknownce8 + (0xf50 - 0xce8));
    if (!building)
        return 0;
    if (Prereq_GetSlotValue(*reinterpret_cast<const unsigned short *>(building + 0x238), unit->teamIndex) <= 0)
        return 0;
    if (Unit_AtTile(2, unit->x, unit->y))
        return 0;
    CornerCode code = provisional_sub_3cbf0(unit->x, unit->y);
    if (code.bits.topLeft && code.bits.topRight && code.bits.bottomRight && code.bits.bottomLeft)
        return 1;
    return 0;
}

#include "game_report.h"
#include "path.h"

extern "C" {
int __fastcall provisional_sub_6d210(SquadMember *);
int __fastcall provisional_sub_6d240(SquadMember *);
void __fastcall Parts_RotateToAngle(UnitPart *, int);
int __fastcall Path_GetPointFromEnd(Path *, int *, int *, int);
void __fastcall Parts_SetFacingImmediate(UnitPart *, int);
int __fastcall provisional_sub_6a060(UnitPart *);
extern const char retail_source_path_001d5588[];
extern const char g_vectorDirSameTile[];
}

static inline int vectorDir(int x, int y, int nx, int ny) {
    if (x == nx && y == ny) {
        g_reportFile = retail_source_path_001d5588;
        g_reportLine = 91;
        Game_Report(1, g_vectorDirSameTile, x, y, nx, ny);
        return 0;
    }
    if (x == nx) {
        if (y < ny) return 6;
        return 2;
    }
    if (y == ny) {
        if (x < nx) return 0;
        return 4;
    }
    if (x < nx) {
        if (y < ny) return 7;
        return 1;
    }
    if (y < ny) return 5;
    return 3;
}

extern "C" int __fastcall Unit_FaceNextPathTile(SquadMember *unit) {
    if (unit->unknown1c8[0x1da - 0x1c8] > 100 &&
        !provisional_sub_6d210(unit) && !provisional_sub_6d240(unit))
        Parts_RotateToAngle(unit->parts, unit->unknown1c8[0x1dc - 0x1c8]);

    int x, y;
    if (Path_GetPointFromEnd(reinterpret_cast<Path *>(reinterpret_cast<unsigned char *>(unit) + 1024), &x, &y, 0)) {
        unit->unknown1c8[0x1dc - 0x1c8] = static_cast<unsigned char>(vectorDir(unit->x, unit->y, x, y) << 5);
        Parts_SetFacingImmediate(unit->parts, unit->unknown1c8[0x1dc - 0x1c8]);
        if (!provisional_sub_6d240(unit) && !provisional_sub_6a060(unit->parts) &&
            !provisional_sub_6d210(unit))
            return 0;
        return 1;
    }
    return 0;
}
