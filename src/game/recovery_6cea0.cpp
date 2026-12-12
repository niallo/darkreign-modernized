// LP64 override for src/recovery_6cea0.cpp (unitDisplayLayer).
// SquadMember::type is an 8-byte pointer on LP64, so moveMode (field08) is at offset 12.

#include "retail_strings.h"

struct UnitDisplayRecord {
    void *type;
    int id;
    int moveMode;
};

extern "C" {
extern char g_unitLayerCheckCondition[];
extern char g_unitLayerCheckFile[];
extern char g_unitLayerModeFile[];
extern char g_unitLayerModeFormat[];
extern const char* g_reportFile;
extern int g_reportLine;

void __fastcall Game_Assert(int line, const char* file, const char* expr);
void __cdecl Game_Report(int level, const char* fmt, ...);
}

extern "C" int __fastcall unitDisplayLayer(UnitDisplayRecord* u) {
    if (!u) {
        DR_ASSERT_AT(329, g_unitLayerCheckFile, g_unitLayerCheckCondition, "u");
    }

    switch (u->moveMode) {
        case 0:
            return 5;
        case 1:
            return 2;
        case 2:
            return 4;
        case 3:
            return 2;
        case 4:
            return 0;
        default:
            g_reportFile = DR_STR(g_unitLayerModeFile, "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c");
            g_reportLine = 354;
            Game_Report(1, DR_STR(g_unitLayerModeFormat, "Unknown move mode [%d]"), u->moveMode);
            return 0;
    }
}
