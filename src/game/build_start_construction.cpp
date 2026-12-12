// Clean-room reconstruction for GOG 2.1.0.46 DKREIGN.EXE
// Decoded SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Target span: [0xc4e70, 0xc4f34) (196 bytes)
// Queue symbol: @Build_StartConstruction@16
// Source unit: Build.c (Game_Assert at lines 1694 and 1671; allocation error at line 419).

#include <string.h>

#include "building_full.h"
#include "game_error.h"
#include "retail_strings.h"

extern "C" {

// Externally bound Build.c diagnostic string literals (see retail_strings.h):
extern const char g_buildCreateAssertTypeCond[];   // RVA 0x1faec0: "bt"
extern const char g_buildCreateAssertTypeFile[];   // RVA 0x1faec4: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildAllocTypeAssertCond[];    // RVA 0x1fae98: "bt"
extern const char g_buildAllocTypeAssertFile[];    // RVA 0x1fae9c: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildAllocErrorFile[];         // RVA 0x1faa00: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildAllocErrorName[];         // RVA 0x1faa24: "building"

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void *__fastcall Game_AllocateZeroed(unsigned count, unsigned size);

}  // extern "C"

static inline Building *Build_AllocRecord() {
    Building *b;
    if (g_buildingFreeList) {
        b = g_buildingFreeList;
        g_buildingFreeList = b->nextGlobal;
        memset(b, 0, sizeof(Building));
    } else {
        b = static_cast<Building *>(Game_AllocateZeroed(1, sizeof(Building)));
        if (!b) {
            g_errorFile = DR_STR(g_buildAllocErrorFile, "D:\\Dev\\Projects\\DarkReign\\Build.c");
            g_errorLine = 419;
            Game_Error(3, DR_STR(g_buildAllocErrorName, "building"));
        }
        ++g_buildingAllocatedCount;
    }
    return b;
}

static inline Building *Build_CreateInternal(
    BuildingType *bt,
    int team,
    int id,
    int tileX,
    int tileY,
    int immediate) {
    if (!bt) {
        DR_ASSERT_FILE_AT(
            1671,
            g_buildAllocTypeAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildAllocTypeAssertCond,
            "bt");
    }
    Building *b = Build_AllocRecord();
    Build_InitInstance(b, bt, team, id, tileX, tileY, immediate);
    return b;
}

extern "C" Building *__fastcall Build_StartConstruction(
    BuildingType *bt,
    int team,
    int tileX,
    int tileY) {
    if (!bt) {
        DR_ASSERT_FILE_AT(
            1694,
            g_buildCreateAssertTypeFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildCreateAssertTypeCond,
            "bt");
    }
    return Build_CreateInternal(bt, team, -1, tileX, tileY, 0);
}
