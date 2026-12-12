// Clean-room preservation recovery for GOG 2.1.0.46 DKREIGN.EXE.
// Span: [0x7d1a0, 0x7d228) (136 bytes), queue symbol: provisional_sub_7d1a0.
// Semantic name: Endcond_MarkCriticalDestroyBuilding (@Endcond_MarkCriticalDestroyBuilding@8).
// Source unit: D:\Dev\Projects\DarkReign\Endcond.c.

#include "retail_strings.h"

extern "C" {

extern const char *g_reportFile;          // RVA 0x327608
extern int g_reportLine;                  // RVA 0x32772c
extern const char *g_errorFile;           // RVA 0x318ac4
extern int g_errorLine;                   // RVA 0x318ac8
extern int g_endcondCriticalDestroyCount; // RVA 0x318b54

extern const char retail_source_path_001ea480[]; // RVA 0x1ea480
extern const char g_endcondMsgCritBldgMissing[];       // RVA 0x1ea4a4
extern const char retail_source_path_001ea4dc[];  // RVA 0x1ea4dc
extern const char g_endcondMsgCritBldgMax[];           // RVA 0x1ea500

extern void __cdecl Game_Report(int level, const char *fmt, ...); // RVA 0x61c90
extern void __cdecl Game_Error(int level, const char *fmt, ...);  // RVA 0x809b0

struct EndcondCriticalBuilding {
    unsigned char pad_00[0x114];
    unsigned int flags;
};

extern EndcondCriticalBuilding *__fastcall Resource_FindById(int buildingId); // RVA 0xcb4e0

int __fastcall Endcond_MarkCriticalDestroyBuilding(int buildingId, int unusedParam)
{
    (void)unusedParam;
    EndcondCriticalBuilding *building = Resource_FindById(buildingId);
    if (building == 0) {
        g_reportFile = DR_STR(retail_source_path_001ea480, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
        g_reportLine = 102;
        Game_Report(1, DR_STR(g_endcondMsgCritBldgMissing, "CritTeamDestoryBuilding: Building ID %d does not exist"), buildingId);
        return 0;
    }

    if ((building->flags & 0x8) == 0) {
        if (++g_endcondCriticalDestroyCount == 200) {
            g_errorFile = DR_STR(retail_source_path_001ea4dc, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
            g_errorLine = 114;
            Game_Error(4, DR_STR(g_endcondMsgCritBldgMax, "Too many team destroy buildings and units!  Max %d"), 200);
        }
        building->flags |= 0x8;
    }

    return 0;
}

}
