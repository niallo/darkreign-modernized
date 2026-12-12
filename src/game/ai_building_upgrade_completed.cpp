// LP64 override for src/ai_building_upgrade_completed.cpp (AI_BuildingUpgradeCompleted, RVA 0x89780).
// Uses canonical LP64 Building / BuildingType (building_full.h: id=144, team=148, prereqId=632, upgradeType=752).
#include "building_full.h"
#include "retail_strings.h"
#include "team_data.h"
#include <stddef.h>

#ifdef DR_PORT_LP64
static_assert(offsetof(Building, id) == 144, "LP64 Building::id");
static_assert(offsetof(Building, team) == 152, "LP64 Building::team");
static_assert(offsetof(BuildingType, prereqId) == 632, "LP64 BuildingType::prereqId");
static_assert(offsetof(BuildingType, upgradeType) == 752, "LP64 BuildingType::upgradeType");
#endif

extern "C" {
extern const char *g_reportFile;
extern int g_reportLine;

unsigned char __cdecl Game_Report(int category, const char *format, ...);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Aibuild_CompletePendingUnit(int team, int prereqType);

extern const char g_aiBuildingUpgradeReportFile[];
extern const char g_aiBuildingUpgradeReportFormat[];
extern const char g_aiBuildingUpgradeToAssertExpr[];
extern const char g_aiBuildingUpgradeAssertFile[];
}

extern "C" void __fastcall AI_BuildingUpgradeCompleted(Building *building)
{
    if (g_teamData[building->team].type == 2) {
        g_reportFile = DR_STR(g_aiBuildingUpgradeReportFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 1024;
        Game_Report(0x100,
                    DR_STR(g_aiBuildingUpgradeReportFormat,
                           "AI_BuildingUpgradeCompleted Team %d Building %d\n"),
                    building->team,
                    building->id);
        if (!building->type->upgradeType) {
            DR_ASSERT_FILE_AT(1027,
                              g_aiBuildingUpgradeAssertFile,
                              "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                              g_aiBuildingUpgradeToAssertExpr,
                              "building->buildingtype->upgradeto");
        }
        Aibuild_CompletePendingUnit(building->team,
                                    building->type->upgradeType->prereqId);
    }
}
