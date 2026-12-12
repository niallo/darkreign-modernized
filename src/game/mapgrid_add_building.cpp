// LP64 override for src/mapgrid_add_building.cpp (AddBuildingAt).
// Uses LP64 Building/BuildingType offsets and 4096B MapgridCell stride matching
// port/overrides/mapgrid_unlink.cpp.

#include "game_report.h"
#include <stddef.h>

struct MapgridBuildingType {
    unsigned char unknown00[612];
    unsigned low : 16;
    signed width : 4;
    signed height : 4;
    unsigned high : 8;
    char unknown228[700 - 616];
    unsigned flags;
    int unknown280;
    int firstMask;
    int firstRadius;
    int secondMask;
    int secondRadius;
};

struct MapgridBuildingView;

struct MapgridBuildingLinks {
    MapgridBuildingView *next;
    MapgridBuildingView *previous;
};

struct MapgridBuildingView {
    MapgridBuildingType *type;
    char unknown04[152 - 8];
    int team;
    char unknown54[592 - 156];
    MapgridBuildingView *previous;
    MapgridBuildingView *next;
    void *overviewArea;
    MapgridBuildingLinks firstLinks[16];
    MapgridBuildingLinks secondLinks[16];
};

static_assert(offsetof(MapgridBuildingView, team) == 152, "team offset");
static_assert(offsetof(MapgridBuildingView, previous) == 592, "previous offset");
static_assert(offsetof(MapgridBuildingView, firstLinks) == 616, "firstLinks offset");

struct MapgridCellStride {
    char raw[4096];
};

struct MapgridBuildingCell {
    int unitCounts[9];
    int buildingCounts[9];
    void *unitHeads[9];
    MapgridBuildingView *buildingHeads[9];
    void *overviewHead;
    void *overlayHead;
    void *classes[9][16];
    MapgridBuildingView *firstHeads[9][16];
    MapgridBuildingView *secondHeads[9][16];
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern unsigned char **g_mapgridRows;
extern int g_mapgridMaxFootprintWidth;
extern int g_mapgridMaxFootprintHeight;
extern const char g_buildingGridFile[];
extern const char g_buildingGridFormat[];
}

extern "C" void __fastcall AddBuildingAt(MapgridBuildingView *building, int x, int y) {
    if (x < 0 || x >= g_mapWidth || y < 0 || y >= g_mapHeight) {
        int height = g_mapHeight;
        int width = g_mapWidth;
        g_reportFile = g_buildingGridFile;
        g_reportLine = 830;
        Game_Report(1, g_buildingGridFormat, x, y, width, height);
        return;
    }

    int maxW = g_mapgridMaxFootprintWidth;
    int w = building->type->width;
    g_mapgridMaxFootprintWidth = (w > maxW) ? w : maxW;

    int maxH = g_mapgridMaxFootprintHeight;
    int h = building->type->height;
    g_mapgridMaxFootprintHeight = (h > maxH) ? h : maxH;

    MapgridCellStride *row = reinterpret_cast<MapgridCellStride *>(g_mapgridRows[y / 16]);
    MapgridBuildingCell *cell = reinterpret_cast<MapgridBuildingCell *>(row + x / 16);
    int team = building->team;

    MapgridBuildingView *oldHead = cell->buildingHeads[team];
    if (oldHead)
        oldHead->previous = building;
    building->next = oldHead;
    building->previous = 0;
    ++cell->buildingCounts[team];
    cell->buildingHeads[team] = building;

    if (building->type->flags & 1) {
        unsigned int mask = static_cast<unsigned int>(building->type->firstMask);
        if (mask) {
            MapgridBuildingView **head = cell->firstHeads[team];
            MapgridBuildingLinks *pair = building->firstLinks + 1;
            int offset = sizeof(MapgridBuildingLinks);
            for (int bit = 0; mask && bit < 15; ++bit) {
                if (mask & 1u) {
                    MapgridBuildingView *prevHead = *head;
                    if (prevHead) {
                        reinterpret_cast<MapgridBuildingLinks *>(
                            reinterpret_cast<char *>(prevHead->firstLinks) + offset)->previous = building;
                    }
                    pair->next = prevHead;
                    pair->previous = 0;
                    *head = building;
                }
                mask >>= 1;
                ++pair;
                offset += sizeof(MapgridBuildingLinks);
                ++head;
            }
        }
    }

    if (building->type->flags & 2) {
        unsigned int mask = static_cast<unsigned int>(building->type->secondMask);
        if (mask) {
            MapgridBuildingView **head = cell->secondHeads[team];
            MapgridBuildingLinks *pair = building->secondLinks + 1;
            int offset = sizeof(MapgridBuildingLinks);
            for (int bit = 0; mask && bit < 15; ++bit) {
                if (mask & 1u) {
                    MapgridBuildingView *prevHead = *head;
                    if (prevHead) {
                        reinterpret_cast<MapgridBuildingLinks *>(
                            reinterpret_cast<char *>(prevHead->secondLinks) + offset)->previous = building;
                    }
                    pair->next = prevHead;
                    pair->previous = 0;
                    *head = building;
                }
                mask >>= 1;
                ++pair;
                offset += sizeof(MapgridBuildingLinks);
                ++head;
            }
        }
    }
}
