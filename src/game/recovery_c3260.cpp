// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA [0xc3260, 0xc32de) (126 bytes).
// Queue symbol: @provisional_sub_c3260@0.
// Source file clue: D:\Dev\Projects\DarkReign\Build.c (line 147 / 0x93).
// Initializes global building lists, clears build-unit progress table to -1,
// initializes building state table, and allocates the 200-entry building
// definition table (0x2cc bytes per entry).

#include <string.h>
#include "retail_strings.h"

#pragma intrinsic(memset)

extern const char *g_errorFile; // RVA 0x318ac4 (?g_errorFile@@3PBDB)
extern int g_errorLine;         // RVA 0x318ac8 (?g_errorLine@@3HA)

extern "C" {
extern int g_buildingUpdateCursor;         // RVA 0x1fa908
extern int g_buildingUpdateRemainder;      // RVA 0x1fa910
extern int g_buildUnitProgressTable[200];  // RVA 0x30e608
extern int g_gridBuildingTypeCount;                       // RVA 0x31791c
extern int g_buildingCount;                    // RVA 0x317920
extern void *g_buildingList;               // RVA 0x31792c
extern void *g_gridBuildingTypes;          // RVA 0x31793c
extern char retail_source_path_001fa91c[]; // RVA 0x1fa91c
extern char g_strBuildingType[];           // RVA 0x1fa940 ("buildingtype")

void __fastcall provisional_Buildid_064040(int *cursor); // RVA 0x64040
void __fastcall Building_InitStateTable(void);           // RVA 0xcd120
void *__fastcall Game_AllocateZeroed(int count, int size); // RVA 0x26260
void __cdecl Game_Error(int code, ...);                  // RVA 0x809b0

void __fastcall Build_Init(void) {
    g_buildingList = 0;
    g_buildingCount = 0;
    g_buildingUpdateRemainder = 0;
    provisional_Buildid_064040(&g_buildingUpdateCursor);
    memset(g_buildUnitProgressTable, 0xff, sizeof(g_buildUnitProgressTable));
    Building_InitStateTable();
    g_gridBuildingTypes = Game_AllocateZeroed(200, 816);
    if (g_gridBuildingTypes == 0) {
        g_errorFile = DR_STR(retail_source_path_001fa91c, "D:\\Dev\\Projects\\DarkReign\\Build.c");
        g_errorLine = 147;
        Game_Error(3, DR_STR(g_strBuildingType, "buildingtype"));
    }
    g_gridBuildingTypeCount = 0;
}
}
