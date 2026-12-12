// Clean-room preservation recovery for GOG 2.1.0.46 DKREIGN.EXE.
// Span: [0x7d110, 0x7d19b) (139 bytes), queue symbol: provisional_sub_7d110.
// Semantic name: Endcond_MarkCriticalDestroyUnit (@Endcond_MarkCriticalDestroyUnit@8).
// Source unit: D:\Dev\Projects\DarkReign\Endcond.c.

#include "retail_strings.h"

extern "C" {

extern const char *g_reportFile;          // RVA 0x327608
extern int g_reportLine;                  // RVA 0x32772c
extern const char *g_errorFile;           // RVA 0x318ac4
extern int g_errorLine;                   // RVA 0x318ac8
extern int g_endcondCriticalDestroyCount; // RVA 0x318b54

extern const char retail_source_path_001ea3d4[]; // RVA 0x1ea3d4
extern const char g_endcondMsgCritUnitMissing[];       // RVA 0x1ea3f8
extern const char retail_source_path_001ea428[];  // RVA 0x1ea428
extern const char g_endcondMsgCritUnitMax[];           // RVA 0x1ea44c

extern void __cdecl Game_Report(int level, const char *fmt, ...); // RVA 0x61c90
extern void __cdecl Game_Error(int level, const char *fmt, ...);  // RVA 0x809b0

struct EndcondCriticalUnit {
    unsigned char pad_00[0x18];
    unsigned int flags;
};

extern EndcondCriticalUnit *__fastcall Unit_FindByIdAndTeam(int unitId, int team); // RVA 0x6cba0

int __fastcall Endcond_MarkCriticalDestroyUnit(int unitId, int unusedParam)
{
    (void)unusedParam;
    EndcondCriticalUnit *unit = Unit_FindByIdAndTeam(unitId, -1);
    if (unit == 0) {
        g_reportFile = DR_STR(retail_source_path_001ea3d4, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
        g_reportLine = 70;
        Game_Report(1, DR_STR(g_endcondMsgCritUnitMissing, "CritTeamDestoryUnit: Unit ID %d does not exist"), unitId);
        return 0;
    }

    if ((unit->flags & 0x200) == 0) {
        if (++g_endcondCriticalDestroyCount == 200) {
            g_errorFile = DR_STR(retail_source_path_001ea428, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
            g_errorLine = 81;
            Game_Error(4, DR_STR(g_endcondMsgCritUnitMax, "Too many team destroy buildings and units!  Max %d"), 200);
        }
        unit->flags |= 0x200;
    }

    return 0;
}

}
