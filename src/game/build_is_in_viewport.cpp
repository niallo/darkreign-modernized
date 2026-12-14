#include "battle_camera.h"
// LP64 override for src/build_is_in_viewport.cpp (@Build_IsInViewport@4).
// Uses canonical LP64 Building and BuildingType from building_full.h.

#include "building_full.h"

extern "C" {
extern int g_mapViewTileX; // RVA 0x1d3df8
extern int g_mapViewTileY; // RVA 0x1d3dfc

int __fastcall Build_IsInViewport(const Building *building) {
    int tileX = building->tileX;
    int tileY = building->tileY;
    int height = building->type->height;
    int width = building->type->width;

    if (tileX + width < g_mapViewTileX ||
        tileX > g_mapViewTileX + BattleTilesX() ||
        tileY + height < g_mapViewTileY ||
        tileY > g_mapViewTileY + BattleTiles()) {
        return 0;
    }
    return 1;
}
}
