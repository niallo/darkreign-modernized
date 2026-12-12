#include "building_id.h"
#include "game_report.h"
#include "unit_id.h"

struct TargetRecord {
    int kind;
    union {
        struct { int x, y; } ground;
        UnitId unit;
        struct { BuildId id; int x, y; } building;
    } data;
};

struct TargetBuildingDefinition {
    char unknown00[0xc8];
    char description[0x80];
};

extern "C" {
extern int g_mapWidth, g_mapHeight;
void __fastcall provisional_sub_64070(BuildId *, Building *);
void __fastcall Game_ReportStack();
char retail_source_path_001fa428[] = "D:\\Dev\\Projects\\DarkReign\\Target.c";
char retail_source_path_001fa470[] = "D:\\Dev\\Projects\\DarkReign\\Target.c";
char invalidFireMode[] = "Requested invalid fire mode [%d]";
char groundTargetName[] = "Ground";
char suspiciousTarget[] = "PLEASE REPORT THIS! : Suspicious (%s, %d, %d)";
}

static inline int inMapBounds(int width, int x, int y)
{
    return x >= 0 && width > x && y >= 0 && g_mapHeight > y;
}

extern "C" void __fastcall Target_InitFromEntity(TargetRecord *target, int mode,
    SquadMember *unit, Building *building, int x, int y)
{
    if (mode <= 0 || mode >= 4) {
        g_reportFile = retail_source_path_001fa428;
        g_reportLine = 32;
        Game_Report(1, invalidFireMode, mode);
        return;
    }
    if ((mode == 1 || mode == 3) &&
        !inMapBounds(g_mapWidth, x, y)) {
        g_reportFile = retail_source_path_001fa470;
        g_reportLine = 46;
        Game_Report(1, suspiciousTarget, mode == 1 ? groundTargetName :
            (*reinterpret_cast<TargetBuildingDefinition **>(building))->description, x, y);
        Game_ReportStack();
    }
    target->kind = mode;
    switch (mode) {
    case 1:
        target->data.ground.x = x;
        target->data.ground.y = y;
        break;
    case 2:
        UnitId_Set(&target->data.unit, unit);
        break;
    case 3:
        provisional_sub_64070(&target->data.building.id, building);
        target->data.building.x = x;
        target->data.building.y = y;
        break;
    }
}
