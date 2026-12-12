// GOG 2.1.0.46 DKREIGN.EXE RVA [0x7e6f0, 0x7e7bf) (207 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Endcond.c (line 1207 report on NULL unit list).
// Queue provenance: provisional_sub_7e6f0. Semantic name Endcond_CheckDestroyUnit; original name unknown.
#include "game_report.h"
#include "genllist_types.h"
#include "retail_strings.h"

struct EndcondDeadItem {
    int itemId;
    int killerTeam;
};

struct EndcondDestroyUnitCondition {
    unsigned char unknown00[12];
    GenList *unitList;
    unsigned char unknown10[8];
    int targetKillerTeam;
};

extern "C" {
extern EndcondDeadItem g_endcondDeadItems[];
extern int g_endcondDeadItemCount;
extern const char g_endcondDestroyUnitSourceFile[];
extern const char g_endcondDestroyUnitNullListMessage[];

void __fastcall provisional_sub_6ac30(GenList *list);
int __fastcall GLL_GetCurrentReference(GenList *list);
int __fastcall provisional_sub_6a7a0(GenList *list);
void __fastcall provisional_sub_6ae90(GenList *list);

static inline int Endcond_FindDeadItemKillerTeam(int itemId)
{
    for (int i = 0; i < g_endcondDeadItemCount; ++i) {
        if (g_endcondDeadItems[i].itemId == itemId) {
            return g_endcondDeadItems[i].killerTeam;
        }
    }
    return -1;
}

int __fastcall Endcond_CheckDestroyUnit(int team, EndcondDestroyUnitCondition *condition)
{
    int satisfied = 0;

    if (condition->unitList) {
        provisional_sub_6ac30(condition->unitList);
        while (!GLL_OffRight(condition->unitList)) {
            int itemId = GLL_GetCurrentReference(condition->unitList);
            if (Endcond_FindDeadItemKillerTeam(itemId) == condition->targetKillerTeam) {
                provisional_sub_6a7a0(condition->unitList);
            }
            provisional_sub_6ae90(condition->unitList);
        }
        satisfied = GLL_Empty(condition->unitList);
    } else {
        g_reportFile = DR_STR(g_endcondDestroyUnitSourceFile, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
        g_reportLine = 1207;
        Game_Report(2, DR_STR(g_endcondDestroyUnitNullListMessage, "Destroy Unit List is NULL"));
    }

    return satisfied != 0;
}
}
