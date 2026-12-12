#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x6fd50, 0x6fee0) (400 bytes).
// Lane DRAIN-4673346a-6fd50. Compiler profile: vc42-engine (see result.json).
//   0x6fd50 @Unit_HasBuildingPackage@4      (existing binding)
//   0x6fd60 Unit_CanPlaceBuildingAtCenter   (queue alias provisional_sub_6fd60)
//   0x6fe10 Unit_GetBuildingPlacementOrigin (queue alias provisional_sub_6fe10)
// Original function names are unresolved; the semantic names are provisional.

#include <stddef.h>
#include "building_full.h"

typedef BuildingType BuildingDefinition;

#ifdef DR_PORT_LP64
static_assert(sizeof(BuildingDefinition) == 816, "BuildingDefinition LP64 stride");
#endif

struct BuildOrder {
    int buildingIndex;  // +0x00 index into buildingDefinitions
};

struct PlacementUnit {
    unsigned char unknown_00[0xf8];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_248_0[40];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_248_1[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_248_2[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_248_4[8];
#endif
    BuildOrder *buildOrder;  // +0xf8
    unsigned char unknown_fc[0x12c - 0xfc];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_3[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_5[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_6[8];
#endif
    int x;                   // +0x12c
    int y;                   // +0x130
};

DR_I386_SIZE_CHECK(PlacementUnitBuildOrderCheck, offsetof(PlacementUnit, buildOrder) == 0xf8);
DR_I386_SIZE_CHECK(PlacementUnitXCheck, offsetof(PlacementUnit, x) == 0x12c);
DR_I386_SIZE_CHECK(PlacementUnitYCheck, offsetof(PlacementUnit, y) == 0x130);
DR_I386_SIZE_CHECK(BuildingDefinitionSizeCheck, sizeof(BuildingDefinition) == 0x2cc);

extern "C" {
extern BuildingDefinition *g_gridBuildingTypes;  // RVA 0x31793c (_buildingDefinitions)
extern int g_mapWidth;                          // RVA 0x1e5a7c (_data_1e5a7c): map width in tiles
extern int g_mapHeight;                          // RVA 0x1e5a80 (_data_1e5a80): map height in tiles

int __fastcall Build_CanPlaceBuilding(PlacementUnit *unit, BuildingDefinition *building,
                                      int tileX, int tileY, unsigned char *tileStatusGrid);  // RVA 0xc5c50
}

extern "C" int __fastcall Unit_HasBuildingPackage(PlacementUnit *unit) {
    return unit->buildOrder != 0;
}

// Top-left tile of the pending building footprint centred on the unit,
// clamped so the footprint stays inside the map; then test placement there.
extern "C" int __fastcall Unit_CanPlaceBuildingAtCenter(PlacementUnit *unit) {
    BuildingDefinition *building = &g_gridBuildingTypes[unit->buildOrder->buildingIndex];
    int x = unit->x;
    int width = building->width;
    int height = building->height;
    int y = unit->y;
    x -= width / 2;
    y -= height / 2;
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (width + x >= g_mapWidth) x = g_mapWidth - width - 1;
    if (height + y >= g_mapHeight) y = g_mapHeight - height - 1;
    return Build_CanPlaceBuilding(unit, building, x, y, 0);
}

extern "C" void __fastcall Unit_GetBuildingPlacementOrigin(PlacementUnit *unit, int *outX, int *outY) {
    *outX = unit->x;
    *outY = unit->y;
    BuildingDefinition *building = &g_gridBuildingTypes[unit->buildOrder->buildingIndex];
    *outX -= building->width / 2;
    *outY -= building->height / 2;
    if (*outX < 0) *outX = 0;
    if (*outY < 0) *outY = 0;
    if (*outX + building->width >= g_mapWidth) *outX = g_mapWidth - building->width - 1;
    if (*outY + building->height >= g_mapHeight) *outY = g_mapHeight - building->height - 1;
}
