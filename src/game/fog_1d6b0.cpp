// LP64 override for src/fog_1d6b0.cpp (Mapgrid_FindPrimaryBuildingInRange, RVA 0x1d6b0).
// Uses canonical LP64 Building/BuildingType (building_full.h) and MapgridBuildingCell (matching mapgrid_unlink.cpp).

#include "building_full.h"
#include "unit.h"

struct MapgridBuildingLinks {
    Building *next;
    Building *previous;
};

struct MapgridBuildingCell {
    int unitCounts[9];
    int buildingCounts[9];
    SquadMember *unitHeads[9];
    Building *buildingHeads[9];
    void *overviewHead;
    void *overlayHead;
    SquadMember *classes[9][16];
    Building *firstHeads[9][16];
    Building *secondHeads[9][16];
};

static inline int btWidth(const BuildingType *bt) { return bt->width; }
static inline int btHeight(const BuildingType *bt) { return bt->height; }
static inline int btFirstRadius(const BuildingType *bt) {
    // i386: flags @ 0x27c, unknown280 @ 0x280, firstMask @ 0x284, firstRadius @ 0x288 -> BuildingType::unknown284 + 4
    return *reinterpret_cast<const int *>(bt->unknown284 + 4);
}
static inline MapgridBuildingLinks *bldgFirstLinks(Building *b) {
    // Building::unknown16c begins right after overviewArea (LP64 offset 616), matching mapgrid_unlink.cpp.
    return reinterpret_cast<MapgridBuildingLinks *>(b->unknown16c);
}

extern "C" {
extern MapgridBuildingCell **g_mapgridRows;
extern int g_mapgridWidth;
extern int g_mapgridHeight;
extern int g_mapgridMaxFootprintWidth;
extern int g_mapgridMaxFootprintHeight;
extern int g_gridBuildingRadii[16];

Building *__fastcall Mapgrid_FindPrimaryBuildingInRange(
    int classIndex, int team, int x, int y) {
    int radius = g_gridBuildingRadii[classIndex];
    int minX = (x - g_mapgridMaxFootprintWidth - radius) / 16;
    minX = (minX > 0) ? minX : 0;

    int maxX = (x + radius) / 16 + 1;
    maxX = (maxX < g_mapgridWidth) ? maxX : g_mapgridWidth;

    int maxY = (y + radius) / 16 + 1;
    maxY = (maxY < g_mapgridHeight) ? maxY : g_mapgridHeight;

    int minY = (y - g_mapgridMaxFootprintHeight - radius) / 16;
    minY = (minY > 0) ? minY : 0;

    int found = 0;
    Building *building = 0;
    for (int yCell = minY; !found && yCell < maxY; ++yCell) {
        for (int xCell = minX; !found && xCell < maxX; ++xCell) {
            building = g_mapgridRows[yCell][xCell].firstHeads[team][classIndex - 1];
            while (!found && building) {
                int dx = x - (building->tileX + btWidth(building->type) / 2);
                if (dx < 0) dx = -dx;
                int dy = y - (building->tileY + btHeight(building->type) / 2);
                if (dy < 0) dy = -dy;
                int r = btFirstRadius(building->type);
                if (dx <= r && dy <= r) {
                    found = 1;
                } else {
                    building = bldgFirstLinks(building)[classIndex].next;
                }
            }
        }
    }
    return building;
}
}
