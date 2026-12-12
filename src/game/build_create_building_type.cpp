#include "dr_types.h"
// Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0xc35e0..0xc36b7 (216 bytes).
// Legacy placeholder binding: @tfmap_helper_13@0 -> @Build_CreateBuildingType@0.
// Source unit: D:\Dev\Projects\DarkReign\Build.c (Game_Report at line 183).
// Allocates and initializes the next BuildingType slot (up to 200 types).

#include "building_full.h"
#include "game_report.h"
#include "retail_strings.h"
#include <string.h>

DR_I386_SIZE_CHECK(DrBuildingTypeSizeCheck, sizeof(BuildingType) == 0x2cc);

extern "C" {
extern int g_gridBuildingTypeCount;          // RVA 0x31791c
extern BuildingType *g_gridBuildingTypes;    // RVA 0x31793c
extern char g_buildMaxTypesFile[];           // RVA 0x1fa950: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern char g_buildMaxTypesFormat[];         // RVA 0x1fa974: "max of %d building types defined"

void __fastcall Build_InitBuildingType(BuildingType *bt); // RVA 0xc3410
}

extern "C" BuildingType *__fastcall Build_CreateBuildingType() {
    BuildingType *bt;

    if (g_gridBuildingTypeCount >= 200) {
        g_reportFile = DR_STR(g_buildMaxTypesFile, "D:\\Dev\\Projects\\DarkReign\\Build.c");
        g_reportLine = 183;
        Game_Report(1, DR_STR(g_buildMaxTypesFormat, "max of %d building types defined"), g_gridBuildingTypeCount);
        bt = 0;
    } else {
        memset(&g_gridBuildingTypes[g_gridBuildingTypeCount], 0, sizeof(BuildingType));
        g_gridBuildingTypes[g_gridBuildingTypeCount].headerTag = g_gridBuildingTypeCount;
        g_gridBuildingTypes[g_gridBuildingTypeCount].typeIndex = g_gridBuildingTypeCount;
        int index = g_gridBuildingTypeCount++;
        bt = &g_gridBuildingTypes[index];
    }

    if (!bt) {
        return 0;
    }

    Build_InitBuildingType(bt);
    return bt;
}
