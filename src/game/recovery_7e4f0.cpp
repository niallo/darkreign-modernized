// GOG 2.1.0.46 DKREIGN.EXE RVA [0x7e4f0, 0x7e55f) (111 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Endcond.c (line 1053).
// Queue provenance: provisional_sub_7e4f0.
// Semantic name: Endcond_CheckBuildingDestroyed (original name unknown).
#include "game_report.h"
#include "retail_strings.h"

struct EndcondBuildingTypeCondition {
    int unknown00;
    int unknown04;
    int unknown08;
    const char *typeName;
    int typeId;
    int unknown14;
    int team;
};

extern "C" {
extern const char retail_source_path_001ea804[];
extern const char g_endcondNoSuchBuildingTypeFormat_7e4f0[];

unsigned short __fastcall Prereq_FindTypeId(const char *typeName);
int __fastcall Prereq_GetSlotValue(int typeId, int team);

int __fastcall Endcond_CheckBuildingDestroyed(int team, EndcondBuildingTypeCondition *condition)
{
    int satisfied = 0;

    (void)team;
    if (condition->typeId == 0) {
        condition->typeId = Prereq_FindTypeId(condition->typeName);
        if (condition->typeId == 0) {
            g_reportFile = DR_STR(retail_source_path_001ea804, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
            g_reportLine = 1053;
            Game_Report(
                1,
                DR_STR(g_endcondNoSuchBuildingTypeFormat_7e4f0, "No such building type [%s]"),
                condition->typeName);
            condition->typeId = -1;
        }
    }

    if (condition->typeId != -1) {
        if (Prereq_GetSlotValue(condition->typeId, condition->team) == 0) {
            satisfied = 1;
        }
    }

    return satisfied == 1;
}
}
