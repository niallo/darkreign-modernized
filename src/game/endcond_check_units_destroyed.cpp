// GOG 2.1.0.46 DKREIGN.EXE RVA [0x7e640, 0x7e6f0) (176 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Endcond.c (line 1176 report on NULL unit list).
// Queue provenance: provisional_sub_7e640. Semantic name Endcond_CheckUnitsDestroyed; original name unknown.
#include "game_report.h"
#include "genllist_types.h"
#include "retail_strings.h"

struct EndcondUnitsDestroyedCondition {
    unsigned char unknown00[12];
    GenList *unitList;
};

extern "C" {
extern const char g_endcondUnitsDestroyedSourceFile[];
extern const char g_endcondUnitsDestroyedNullListMessage[];

void __fastcall provisional_sub_6ac30(GenList *list);
int __fastcall GLL_GetCurrentReference(GenList *list);
int __fastcall provisional_sub_6a7a0(GenList *list);
void __fastcall provisional_sub_6ae90(GenList *list);
void *__fastcall Unit_FindOffMapByIdAndTeam(int unitId, int team);
void *__fastcall Unit_FindByIdAndTeam(int unitId, int team);

int __fastcall Endcond_CheckUnitsDestroyed(int team, EndcondUnitsDestroyedCondition *condition)
{
    int satisfied = 0;

    if (condition->unitList) {
        provisional_sub_6ac30(condition->unitList);
        while (!GLL_OffRight(condition->unitList)) {
            int unitId = GLL_GetCurrentReference(condition->unitList);
            if (!Unit_FindOffMapByIdAndTeam(unitId, -1) && !Unit_FindByIdAndTeam(unitId, -1)) {
                provisional_sub_6a7a0(condition->unitList);
            }
            provisional_sub_6ae90(condition->unitList);
        }
        satisfied = GLL_Empty(condition->unitList);
    } else {
        g_reportFile = DR_STR(g_endcondUnitsDestroyedSourceFile, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
        g_reportLine = 1176;
        Game_Report(2, DR_STR(g_endcondUnitsDestroyedNullListMessage, "Destroy Unit List is NULL"));
    }

    return satisfied != 0;
}
}
