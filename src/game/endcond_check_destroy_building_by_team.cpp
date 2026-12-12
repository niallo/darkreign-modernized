// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x7e420, 0x7e4ef) (207 B).
// Source unit: D:\Dev\Projects\DarkReign\Endcond.c (line 1028 report on NULL building list).
// Queue provenance: provisional_sub_7e420. Semantic name: Endcond_CheckDestroyBuildingByTeam.
// Caller 0x7f643 supplies team in ECX, condition in EDX; no stack cleanup.
#include "game_report.h"
#include "genllist_types.h"
#include "retail_strings.h"

struct EndcondDeadItem {
    int itemId;
    int killerTeam;
};

struct EndcondDestroyBuildingByTeamCondition {
    unsigned char unknownPrefix[12];
    GenList *buildingList;
    unsigned char unknownOptions[8];
    int targetKillerTeam;
};

extern "C" {
extern EndcondDeadItem g_endcondDeadItems[];
extern int g_endcondDeadItemCount;
extern const char g_endcondSourceFile[];
extern const char g_endcondDestroyBuildingByTeamNullListMessage[];
void __fastcall provisional_sub_6ac30(GenList *list);
int __fastcall GLL_GetCurrentReference(GenList *list);
int __fastcall provisional_sub_6a7a0(GenList *list);
void __fastcall provisional_sub_6ae90(GenList *list);
}

// Existing bound Endcond.c string storage at 0x1ea77c + 0x44 == 0x1ea7c0,
// avoiding a duplicate-RVA alias for retail_source_path_001ea7c0.
#define ENDCOND_BY_TEAM_SOURCE_FILE (g_endcondSourceFile + 0x44)

static inline int Endcond_FindBuildingKillerTeam(int itemId)
{
    for (int i = 0; i < g_endcondDeadItemCount; ++i) {
        if (g_endcondDeadItems[i].itemId == itemId) {
            return g_endcondDeadItems[i].killerTeam;
        }
    }
    return -1;
}

extern "C" int __fastcall Endcond_CheckDestroyBuildingByTeam(
    int team, EndcondDestroyBuildingByTeamCondition *condition)
{
    int satisfied = 0;
    if (condition->buildingList) {
        provisional_sub_6ac30(condition->buildingList);
        while (!GLL_OffRight(condition->buildingList)) {
            int itemId = GLL_GetCurrentReference(condition->buildingList);
            if (Endcond_FindBuildingKillerTeam(itemId) == condition->targetKillerTeam) {
                provisional_sub_6a7a0(condition->buildingList);
            }
            provisional_sub_6ae90(condition->buildingList);
        }
        satisfied = GLL_Empty(condition->buildingList);
    } else {
        g_reportFile = ENDCOND_BY_TEAM_SOURCE_FILE; // RVA 0x1ea7c0: "D:\\Dev\\Projects\\DarkReign\\Endcond.c"
        g_reportLine = 1028;
        Game_Report(2, DR_STR(g_endcondDestroyBuildingByTeamNullListMessage, "Destroy Building list is NULL"));
    }
    return satisfied != 0;
}
