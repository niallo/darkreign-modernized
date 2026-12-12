#include "retail_strings.h"
#include "unit.h"
#include "unit_part.h"
#include "unit_type.h"

extern "C" {
extern unsigned g_gameTick;
extern int g_viewTeam;
extern void *phaseEffectA;
extern void *phaseEffectB;

extern const char g_moveTypeCondition[];
extern const char g_moveTypeFile[];
extern const char prepareUnit[];
extern const char prepareFile[];
extern const char prepareType[];
extern const char prepareTypeFile[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall UnitPart_ResetMotion(UnitPart *part);
void __fastcall Unit_BeginMove(SquadMember *unit, int x, int y, unsigned request);
void __fastcall Parts_SetTurnTarget(UnitPart *part, unsigned direction);
void __fastcall UnitPart_EngageTarget(UnitPart *part, const void *target);
void __fastcall UnitPart_FireAtTarget(UnitPart *part, const void *target);
void __fastcall provisional_sub_a0d50(SquadMember *unit);
int __fastcall Unit_MoveLevelForType(int moveType);
SquadMember *__fastcall Unit_AtTile(int level, int x, int y);
void __fastcall Unit_RemoveFromTile(SquadMember *unit);
void __fastcall Unit_AddToTile(SquadMember *unit);
void __fastcall PhaseEffect_AddUnit(const SquadMember *unit);
void __fastcall Unit_StartPartOperation(SquadMember *unit, int value, int mode);
void __fastcall Gamemsg_Play(void *effect);
void __fastcall Unit_RefreshMotion(SquadMember *unit);
}

static inline int setMoveType(SquadMember *unit, int moveType) {
    if (!unit)
        DR_ASSERT_FILE_AT(
            1323, g_moveTypeFile, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c",
            g_moveTypeCondition, "u");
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

/*
 * Retail RVA 0x44e30 (656 B, [0x44e30, 0x450c0)), legacy binding @provisional_sub_44e30@4.
 * Unitmove.c: executes a deferred motion/part/phase action queued in unit->pendingAction.
 */
extern "C" void __fastcall Unit_ExecutePendingAction(SquadMember *unit) {
    UnitPart *part;

    UnitPart_ResetMotion(unit->parts);

    switch (unit->pendingAction) {
    case 0:
        unit->motionState = 0;
        break;
    case 1:
        unit->motionState = 0;
        for (part = unit->parts; part; part = part->next)
            UnitPart_ResetMotion(part);
        Unit_RefreshMotion(unit);
        break;
    case 2:
        unit->waitUntil = unit->pendingDelayOrX + g_gameTick;
        unit->motionState = 4;
        Unit_RefreshMotion(unit);
        break;
    case 3:
        Unit_BeginMove(unit, static_cast<int>(unit->pendingDelayOrX), unit->pendingY,
                       unit->pendingMoveRequest);
        break;
    case 4: {
        unsigned direction = unit->pendingDelayOrX;
        for (part = unit->parts; part; part = part->next)
            Parts_SetTurnTarget(part, direction);
        unit->motionState = 0;
        Unit_RefreshMotion(unit);
        break;
    }
    case 5:
        for (part = unit->parts; part; part = part->next)
            UnitPart_EngageTarget(part, &unit->pendingDelayOrX);
        unit->motionState = 6;
        Unit_RefreshMotion(unit);
        break;
    case 6:
        for (part = unit->parts; part; part = part->next)
            UnitPart_FireAtTarget(part, &unit->pendingDelayOrX);
        unit->motionState = 7;
        Unit_RefreshMotion(unit);
        break;
    case 7:
        unit->motionState = 2;
        unit->waitUntil = g_gameTick + 100;
        Unit_RefreshMotion(unit);
        break;
    case 8:
        if (!unit)
            DR_ASSERT_FILE_AT(
                1366, prepareFile, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c",
                prepareUnit, "u");
        if (!unit->type)
            DR_ASSERT_FILE_AT(
                1367, prepareTypeFile, "D:\\Dev\\Projects\\DarkReign\\Unitmove.c",
                prepareType, "u->type");
        provisional_sub_a0d50(unit);
        if (!setMoveType(unit, 4)) {
            unit->motionState = 0;
        } else {
            unit->flags |= 8;
            PhaseEffect_AddUnit(unit);
            Unit_StartPartOperation(
                unit,
                *reinterpret_cast<const int *>(unit->type->unknownce8 + (0xf5c - 0xce8)),
                2);
            unit->motionState = 8;
            if (unit->teamIndex == g_viewTeam) {
                Gamemsg_Play(phaseEffectA);
                Gamemsg_Play(phaseEffectB);
            }
        }
        Unit_RefreshMotion(unit);
        break;
    case 9:
        unit->motionState = 9;
        Unit_RefreshMotion(unit);
        break;
    }

    unit->pendingAction = 0;
    Unit_RefreshMotion(unit);
}
