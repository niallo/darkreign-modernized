// LP64 override for src/endcond_check_move_units_to_region.cpp (Endcond_CheckMoveUnitsToRegion).
// Matches ProvisionalCriteria::moveUnits in src/tfendcnd_99190.cpp on LP64:
//   +0: type/pad (4B), +4: union align pad (4B), +8: regionId (4B), +12: ptr align pad (4B),
//   +16: region (8B), +24: unitList (8B), +32: requiredCount (4B), +36: maxRemainingCount (4B).
#include "game_report.h"
#include "genllist_types.h"
#include "retail_strings.h"
#include "unit_full.h"

struct EndcondRegion;

struct EndcondMoveUnitsToRegionCondition {
    unsigned short type;
    unsigned short pad_02;
    unsigned int union_pad;
    int regionId;
    EndcondRegion *region;
    GenList *unitList;
    int unknown10;
    int maxRemainingCount;
};

extern "C" {
extern const char g_endcondMoveUnitsSourceFile[];
extern const char g_endcondMoveUnitsNullListMessage[];

void __fastcall provisional_sub_6ac30(GenList *list);
int __fastcall GLL_GetCurrentReference(GenList *list);
int __fastcall provisional_sub_6a7a0(GenList *list);
void __fastcall provisional_sub_6ae90(GenList *list);
Unit *__fastcall Unit_FindByIdAndTeam(int unitId, int team);
int __fastcall Region_ContainsTile(EndcondRegion *region, int x, int y);

int __fastcall Endcond_CheckMoveUnitsToRegion(int team, EndcondMoveUnitsToRegionCondition *condition)
{
    int satisfied = 0;

    if (condition->unitList) {
        provisional_sub_6ac30(condition->unitList);
        while (!GLL_OffRight(condition->unitList)) {
            int unitId = GLL_GetCurrentReference(condition->unitList);
            Unit *unit = Unit_FindByIdAndTeam(unitId, -1);
            if (unit && Region_ContainsTile(condition->region, unit->x, unit->y)) {
                provisional_sub_6a7a0(condition->unitList);
            }
            provisional_sub_6ae90(condition->unitList);
        }
        satisfied = (condition->unitList->count <= condition->maxRemainingCount);
    } else {
        g_reportFile = DR_STR(g_endcondMoveUnitsSourceFile, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
        g_reportLine = 968;
        Game_Report(2, DR_STR(g_endcondMoveUnitsNullListMessage, "Move Units To Region List is NULL"));
    }

    return satisfied != 0;
}
}
