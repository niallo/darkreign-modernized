// GOG 2.1.0.46 DKREIGN.EXE RVA [0x7e9c0, 0x7ea2c) (108 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Endcond.c (line 1395).
// Queue provenance: provisional_sub_7e9c0.
// Semantic name: Endcond_CheckStealPlans (original name unknown).
#include "game_report.h"
#include "retail_strings.h"

struct EndcondStealPlansCondition {
    int unknown00;
    const char *typeName;
    unsigned short typeId;
    unsigned char team;
    unsigned char padding0b;
};

extern "C" {
extern const char retail_source_path_001ea944[];
extern const char g_endcondStealPlansUnknownTypeFormat[];

unsigned short __fastcall Prereq_FindTypeId(const char *typeName);
unsigned char __fastcall Prereq_GetTeamState(unsigned short typeId, unsigned char team);

int __fastcall Endcond_CheckStealPlans(int team, EndcondStealPlansCondition *condition)
{
    (void)team;
    if (condition->typeId == 0) {
        unsigned short id = Prereq_FindTypeId(condition->typeName);
        if (id == 0) {
            g_reportFile = DR_STR(retail_source_path_001ea944, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
            g_reportLine = 1395;
            Game_Report(
                1,
                DR_STR(g_endcondStealPlansUnknownTypeFormat, "Unknown unit or building type %s in Steal Plans"),
                condition->typeName);
            condition->typeId = 0xffff;
        } else {
            condition->typeId = id;
        }
    }

    if (condition->typeId != 0xffff) {
        if (Prereq_GetTeamState(condition->typeId, condition->team) != 0) {
            return 1;
        }
    }

    return 0;
}
}
