// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA 0x7e380..0x7e416 (150 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Endcond.c (line 998 report on NULL building list).
// Queue provenance: provisional_sub_7e380. Semantic name: Endcond_CheckDestroyBuilding.

#include "game_report.h"
#include "genllist_types.h"
#include "retail_strings.h"

struct EndcondDestroyBuildingCondition {
    unsigned char unknown00[12];
    GenList *buildingList;
};

extern "C" {

extern const char g_endcondSourceFile[];                 // RVA 0x1ea77c: "D:\\Dev\\Projects\\DarkReign\\Endcond.c"
extern const char g_endcondDestroyBuildingNullListMsg[]; // RVA 0x1ea7a0: "Destroy Building list is NULL"

void __fastcall provisional_sub_6ac30(GenList *list);          // RVA 0x6ac30
int __fastcall GLL_GetCurrentReference(GenList *list);   // RVA 0x6ab30
void *__fastcall Resource_FindById(int buildingId);      // RVA 0xcb4e0
int __fastcall provisional_sub_6a7a0(GenList *list);         // RVA 0x6a7a0
void __fastcall provisional_sub_6ae90(GenList *list);             // RVA 0x6ae90

int __fastcall Endcond_CheckDestroyBuilding(int team, EndcondDestroyBuildingCondition *condition)
{
    int satisfied = 0;

    if (condition->buildingList) {
        provisional_sub_6ac30(condition->buildingList);
        while (!GLL_OffRight(condition->buildingList)) {
            int buildingId = GLL_GetCurrentReference(condition->buildingList);
            if (!Resource_FindById(buildingId)) {
                provisional_sub_6a7a0(condition->buildingList);
            }
            provisional_sub_6ae90(condition->buildingList);
        }
        satisfied = GLL_Empty(condition->buildingList);
    } else {
        g_reportFile = DR_STR(g_endcondSourceFile, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
        g_reportLine = 998;
        Game_Report(2, DR_STR(g_endcondDestroyBuildingNullListMsg, "Destroy Building list is NULL"));
    }

    return satisfied != 0;
}

}
