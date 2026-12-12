// GOG 2.1.0.46 DKREIGN.EXE RVA [0x7e7c0, 0x7e86a) (170 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Endcond.c (line 1250 report on NULL unit list).
// Queue provenance: provisional_sub_7e7c0. Semantic name Endcond_CheckCaptureUnit; original name unknown.
#include "game_report.h"
#include "genllist_types.h"
#include "retail_strings.h"
#include "unit_full.h"

struct EndcondCaptureUnitCondition {
    unsigned char unknown00[12];
    GenList *unitList;
};

extern "C" {
extern const char g_endcondCaptureUnitSourceFile[];
extern const char g_endcondCaptureUnitNullListMessage[];

void __fastcall provisional_sub_6ac30(GenList *list);
int __fastcall GLL_GetCurrentReference(GenList *list);
int __fastcall provisional_sub_6a7a0(GenList *list);
void __fastcall provisional_sub_6ae90(GenList *list);
SquadMember *__fastcall Unit_FindByIdAndTeam(int unitId, int team);

int __fastcall Endcond_CheckCaptureUnit(int team, EndcondCaptureUnitCondition *condition)
{
    int satisfied = 0;

    if (condition->unitList) {
        provisional_sub_6ac30(condition->unitList);
        while (!GLL_OffRight(condition->unitList)) {
            int unitId = GLL_GetCurrentReference(condition->unitList);
            SquadMember *unit = Unit_FindByIdAndTeam(unitId, -1);
            if (unit != NULL && (unit->flags & 1)) {
                provisional_sub_6a7a0(condition->unitList);
            }
            provisional_sub_6ae90(condition->unitList);
        }
        satisfied = GLL_Empty(condition->unitList);
    } else {
        g_reportFile = DR_STR(g_endcondCaptureUnitSourceFile, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
        g_reportLine = 1250;
        Game_Report(2, DR_STR(g_endcondCaptureUnitNullListMessage, "Capture Unit List is NULL"));
    }

    return satisfied != 0;
}
}
