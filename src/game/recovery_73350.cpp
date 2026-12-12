// Port LP64 override for src/recovery_73350.cpp (UnitInit_CanPlaceAtTile).
// Uses canonical LP64 UnitType::moveLevel (unit_type.h) instead of i386 +0xf4.
#include "retail_strings.h"
#include "unit_type.h"

extern "C" {
extern char g_unitInitCanPlaceCondition[];
extern char retail_source_path_001e7554[];

void __fastcall Game_Assert(int line, const char *file, const char *expr);
int __fastcall Map_IsInteriorTile(int tileX, int tileY);
void *__fastcall Unit_AtTile(int moveLayer, int tileX, int tileY);
}

extern "C" int __fastcall UnitInit_CanPlaceAtTile(UnitType *ut, int tileX, int tileY) {
    if (!ut) {
        DR_ASSERT_AT(932, retail_source_path_001e7554, g_unitInitCanPlaceCondition, "ut");
    }

    if (!Map_IsInteriorTile(tileX, tileY)) {
        return 0;
    }

    return Unit_AtTile(ut->moveLevel, tileX, tileY) == 0;
}
