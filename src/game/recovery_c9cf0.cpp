// LP64 override for src/recovery_c9cf0.cpp (Build_CanHoldUnit).
// Uses canonical LP64 Building / BuildingType (building_full.h).

#include <stddef.h>
#include "building_full.h"
#include "retail_strings.h"

struct Unit;

static_assert(offsetof(Building, unitList) == 472, "Building::unitList LP64 offset");
static_assert(offsetof(BuildingType, flags) == 700, "BuildingType::flags LP64 offset");

static inline unsigned char buildingTypeMaxGarrisonUnits(const BuildingType *bt) {
    // i386 +0x274 (8 bytes before flags @ 0x27c) -> LP64 offset 692 (700 - 8).
    return *(reinterpret_cast<const unsigned char *>(&bt->flags) - 8);
}

static inline unsigned char buildingTypeMaxGarrisonUnitSize(const BuildingType *bt) {
    // i386 +0x275 (7 bytes before flags @ 0x27c) -> LP64 offset 693 (700 - 7).
    return *(reinterpret_cast<const unsigned char *>(&bt->flags) - 7);
}

extern "C" const char retail_source_path_001fb430[];
extern "C" const char retail_source_path_001fb458[];
extern "C" const char g_buildAssertExpr_b[];
extern "C" const char g_buildAssertExpr_u[];

extern "C" void __fastcall Game_Assert(int line, const char *file, const char *expr);
extern "C" int __fastcall Unit_SumCargoWeight(Unit *u);

extern "C" int __fastcall Build_CanHoldUnit(Building *b, Unit *u) {
    if (!b) {
        DR_ASSERT_FILE_AT(4058, retail_source_path_001fb430, "D:\\Dev\\Projects\\DarkReign\\Build.c", g_buildAssertExpr_b, "b");
    }
    if (!u) {
        DR_ASSERT_FILE_AT(4059, retail_source_path_001fb458, "D:\\Dev\\Projects\\DarkReign\\Build.c", g_buildAssertExpr_u, "u");
    }
    if (UnitList_GetCount(&b->unitList) < (int)buildingTypeMaxGarrisonUnits(b->type) &&
        Unit_SumCargoWeight(u) <= (int)buildingTypeMaxGarrisonUnitSize(b->type)) {
        return 1;
    }
    return 0;
}
