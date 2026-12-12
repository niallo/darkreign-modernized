// GOG 2.1.0.46 DKREIGN.EXE RVA [0x7dd00, 0x7ddf2) (242 bytes).
// Source TU clue: D:\Dev\Projects\DarkReign\Endcond.c (line 642).
// Queue provenance: provisional_sub_7dd00. Descriptive name, original unknown.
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
};

extern "C" {
extern const char g_endcondTeamInRegionSourceFile[];
extern const char g_endcondTeamInRegionNoPtrMessage[];
int __fastcall provisional_sub_6d4f0(int x, int y, unsigned radius, int team, int relationshipMask);
int __fastcall Unit_AnyWithinRect(int x1, int y1, int x2, int y2, int team, int relationshipMask);

int __fastcall Endcond_CheckTeamInRegion(int team, EndcondRegionCondition *condition)
{
    int found = 0;
    EndcondRegion *region = condition->region;
    if (!region) {
        g_reportFile = DR_STR(g_endcondTeamInRegionSourceFile,
                              "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
        g_reportLine = 642;
        Game_Report(1, DR_STR(g_endcondTeamInRegionNoPtrMessage, "NO REGION PTR"));
        return 0;
    }

    int x1 = region->x1 / 24;
    int y1 = region->y1 / 24;
    switch (region->shape) {
    case 0: {
        int x2 = region->x2 / 24;
        int y2 = region->y2 / 24;
        if (Unit_AnyWithinRect(x1, y1, x2, y2, team, 0)) {
            found = 1;
        }
        break;
    }
    case 1: {
        int radius = region->x2 / 24;
        if (provisional_sub_6d4f0(x1, y1, radius, team, 0)) {
            found = 1;
        }
        break;
    }
    }
    return found != 0;
}
}
