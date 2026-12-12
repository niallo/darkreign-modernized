// Reconstruction of AI_BuildingRemoveUnderUpgrade from Ai.c (lines 1123-1127).
// Target: GOG 2.1.0.46 decoded DKREIGN.EXE [0x89920, 0x899b5), 149 bytes.
// Existing binding: @AI_BuildingRemoveUnderUpgrade@4.
// Compiler profile: vc42-squad.

#include "building_full.h"
#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"

extern "C" {
extern int g_aiInitialized;                                   // RVA 0x1eb7e4
extern const char g_aiBuildingRemoveUnderUpgradeReportFile[]; // RVA 0x1ec4f4
extern const char g_aiBuildingRemoveUnderUpgradeFmt[];        // RVA 0x1ec514
extern const char g_aiAssertBuildingUpgradeTo[];              // RVA 0x1ec548
extern const char g_aiBuildingRemoveUnderUpgradeAssertFile[]; // RVA 0x1ec56c

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Aibuild_CompletePendingUnit(int team, int prereqId);

void __fastcall AI_BuildingRemoveUnderUpgrade(Building *building)
{
    if (!g_aiInitialized) {
        return;
    }

    if (g_teamData[building->team].type == 2) {
        g_reportFile = DR_STR(
            g_aiBuildingRemoveUnderUpgradeReportFile,
            "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 1123;
        Game_Report(
            256,
            DR_STR(
                g_aiBuildingRemoveUnderUpgradeFmt,
                "AI_BuildingRemoveUnderUpgrade Team %d Building %d\n"),
            building->team,
            building->id);

        if (!building->type->upgradeType) {
            DR_ASSERT_FILE_AT(
                1127,
                g_aiBuildingRemoveUnderUpgradeAssertFile,
                "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                g_aiAssertBuildingUpgradeTo,
                "building->buildingtype->upgradeto");
        }

        Aibuild_CompletePendingUnit(
            building->team,
            building->type->upgradeType->prereqId);
    }
}
}
