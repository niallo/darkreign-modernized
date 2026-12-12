// GOG 2.1.0.46 DKREIGN.EXE RVA [0x7de00,0x7df1b).
// Queue provenance: provisional_sub_7de00. Descriptive name, original unknown.
#include "game_report.h"
#include "retail_strings.h"

struct EndcondRegion {
    int id;
    signed int shape : 8;
    unsigned int shapeFlags : 24;
    int x1;
    int y1;
    int x2;
    int y2;
};

struct EndcondRegionCondition {
    unsigned char unknown00[12];
    EndcondRegion *region;
    unsigned char unknown10[8];
    int remainingTicks;
};

extern "C" {
extern const char g_endcondEvalRegionSourceFile[];
extern const char g_endcondEvalRegionNoPtrMessage[];
int __fastcall provisional_sub_6d4f0(int x, int y, unsigned radius, int team, int relationshipMask);
int __fastcall Unit_AnyWithinRect(int x1, int y1, int x2, int y2, int team, int relationshipMask);

int __fastcall Endcond_EvalRegionCondition(int team, EndcondRegionCondition *condition)
{
    int satisfied = 0;
    EndcondRegion *region = condition->region;
    if (!region) {
        g_reportFile = DR_STR(g_endcondEvalRegionSourceFile, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
        g_reportLine = 685;
        Game_Report(1, DR_STR(g_endcondEvalRegionNoPtrMessage, "NO REGION PTR"));
        return 0;
    }

    int x1 = region->x1 / 24;
    int y1 = region->y1 / 24;
    switch (region->shape) {
    case 0: {
        int x2 = region->x2 / 24;
        int y2 = region->y2 / 24;
        if (!Unit_AnyWithinRect(x1, y1, x2, y2, team, 1) &&
            Unit_AnyWithinRect(x1, y1, x2, y2, team, 4)) {
            if (--condition->remainingTicks <= 0) {
                satisfied = 1;
            }
        }
        break;
    }
    case 1: {
        int radius = region->x2 / 24;
        if (!provisional_sub_6d4f0(x1, y1, radius, team, 1) &&
            provisional_sub_6d4f0(x1, y1, radius, team, 4)) {
            if (--condition->remainingTicks <= 0) {
                satisfied = 1;
            }
        }
        break;
    }
    }
    return satisfied != 0;
}
}
