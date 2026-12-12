// GOG 2.1.0.46 DKREIGN.EXE: RVA [0xc5550, 0xc5592) (66 bytes).
// Queue symbol: provisional_sub_c5550 (Build.c).
// Validates buildingType and forwards to Build_InitInstance with initFlag = 1.
#include "retail_strings.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Build_InitInstance(void *building, void *buildingType,
                                  int tileX, int tileY, int team, int facing,
                                  int initFlag); // RVA 0xc4f40

extern const char g_buildInitTypeAssertCond[];    // RVA 0x1faf10
extern const char retail_source_path_001faf14[];  // RVA 0x1faf14
}

extern "C" int __fastcall Build_CreateInstance(void *building, void *buildingType,
                                               int tileX, int tileY, int team,
                                               int facing)
{
    if (!buildingType) {
        DR_ASSERT_AT(1738, retail_source_path_001faf14,
                     g_buildInitTypeAssertCond, "bt");
    }

    return Build_InitInstance(building, buildingType, tileX, tileY, team, facing, 1);
}
