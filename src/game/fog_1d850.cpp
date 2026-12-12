// LP64 override for src/fog_1d850.cpp (Mapgrid_FindSecondaryBuilding, RVA 0x1d850).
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
static inline int btSecondRadius(const BuildingType *bt) {
    // i386: flags @ 0x27c, unknown280 @ 0x280, firstMask @ 0x284, firstRadius @ 0x288, secondMask @ 0x28c, secondRadius @ 0x290
    return *reinterpret_cast<const int *>(bt->unknown284 + 12);
}
static inline MapgridBuildingLinks *bldgSecondLinks(Building *b) {
    // Building::unknown16c starts with firstLinks[16] (256B), followed by secondLinks[16] (256B).
    return reinterpret_cast<MapgridBuildingLinks *>(b->unknown16c) + 16;
}

extern "C" {
extern MapgridBuildingCell **g_mapgridRows;
extern int g_mapgridWidth;
extern int g_mapgridHeight;
extern int g_mapgridMaxFootprintWidth;
extern int g_mapgridMaxFootprintHeight;
extern int g_gridBuildingRadii[16];

Building *__fastcall Mapgrid_FindSecondaryBuilding(
    int classIndex, int team, int tileX, int tileY) {
    int radius = g_gridBuildingRadii[classIndex];
    int minGridX = (tileX - g_mapgridMaxFootprintWidth - radius) / 16;
    if (minGridX < 0) minGridX = 0;

    int maxGridX = (tileX + radius) / 16 + 1;
    if (maxGridX > g_mapgridWidth) maxGridX = g_mapgridWidth;

    int maxGridY = (tileY + radius) / 16 + 1;
    if (maxGridY > g_mapgridHeight) maxGridY = g_mapgridHeight;

    int minGridY = (tileY - g_mapgridMaxFootprintHeight - radius) / 16;
    if (minGridY < 0) minGridY = 0;

    int found = 0;
    Building *building = 0;
    for (int gridY = minGridY; !found && gridY < maxGridY; ++gridY) {
        for (int gridX = minGridX; !found && gridX < maxGridX; ++gridX) {
            building = g_mapgridRows[gridY][gridX].secondHeads[team][classIndex - 1];
            while (!found && building) {
                int dx = tileX - (building->tileX + btWidth(building->type) / 2);
                if (dx < 0) dx = -dx;
                int dy = tileY - (building->tileY + btHeight(building->type) / 2);
                if (dy < 0) dy = -dy;
                int r = btSecondRadius(building->type);
                if (dx <= r && dy <= r) {
                    found = 1;
                } else {
                    building = bldgSecondLinks(building)[classIndex].next;
                }
            }
        }
    }
    return building;
}
}
