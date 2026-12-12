// LP64 override for src/mapgrid_unlink_node.cpp (Mapgrid_VisitBuildingsInRect & Mapgrid_RemoveOverviewArea).
// Uses LP64 4096B MapgridCell stride and OverviewArea layout from building_full.h.

#include "game_report.h"
#include <stddef.h>

struct OverlayCell {
    unsigned char effect, unknown;
};
struct Overlay {
    const char *spriteName;
    short width, height;
    OverlayCell *cells;
};
struct MapgridOverlayBuildingTypeView {
    char unknown00[16];
    Overlay *overlay;
    char bottomImageName[612 - 24];
    unsigned low : 16;
    signed width : 4;
    signed height : 4;
    unsigned high : 8;
};
struct MapgridOverlayBuilding {
    MapgridOverlayBuildingTypeView *type;
    char unknown04[184 - 8];
    int x, y;
    char unknown78[600 - 192];
    MapgridOverlayBuilding *next;
};
struct BuildingGridCell {
    char unknown00[144];
    MapgridOverlayBuilding *buildings[9];
    char unknown90[4096 - 144 - 72];
};
extern "C" {
extern unsigned char **g_mapgridRows;
extern int g_mapgridHeight, g_mapgridWidth;
extern int g_mapgridMaxFootprintWidth, g_mapgridMaxFootprintHeight;
extern char retail_source_path_001ce6dc[], mapgridOverlayFormat[];
}

typedef void (__fastcall *Visit)(MapgridOverlayBuilding *, void *);
#define lesser(a, b) ((a) < (b) ? (a) : (b))
#define greater(a, b) ((a) > (b) ? (a) : (b))

extern "C" void __fastcall Mapgrid_VisitBuildingsInRect(Visit visit, void *context,
    int left, int top, int right, int bottom) {
    int y;
    int endX, startX;
    int endY = lesser((bottom + 15) / 16, g_mapgridHeight);
    startX = greater((left - g_mapgridMaxFootprintWidth) / 16, 0);
    endX = lesser((right + 15) / 16, g_mapgridWidth);
    int startY = greater((top - g_mapgridMaxFootprintHeight) / 16, 0);
    for (y = startY; y < endY; ++y) {
        for (int x = startX; x < endX; ++x) {
            for (int team = 0; team < 9; ++team) {
                MapgridOverlayBuilding *b = reinterpret_cast<BuildingGridCell *>(g_mapgridRows[y])[x].buildings[team];
                while (b) {
                    MapgridOverlayBuilding *next = b->next;
                    int bx = b->x, by = b->y;
                    MapgridOverlayBuildingTypeView *type = b->type;
                    int ex = bx + type->width, ey = by + type->height;
                    if (bx >= left && top <= by && right >= ex && bottom >= ey) {
                        visit(b, context);
                    } else if (bx < right && bottom > by && left < ex && top < ey) {
                        int firstX = greater(bx, left) - bx;
                        int firstY = greater(top, by) - by;
                        int lastX = lesser(right, ex) - bx;
                        int lastY = lesser(bottom, ey) - by;
                        Overlay *overlay = type->overlay;
                        if (!overlay) {
                            g_reportFile = retail_source_path_001ce6dc;
                            g_reportLine = 1101;
                            Game_Report(1, mapgridOverlayFormat, b->type->bottomImageName);
                            continue;
                        }
                        unsigned char found = 0;
                        for (int row = firstY; row < lastY && !found; ++row) {
                            for (int col = firstX; col < lastX; ++col) {
                                unsigned char effect = overlay->cells[row * overlay->width + col].effect;
                                if (effect != 31 && effect != 4) {
                                    found = 1;
                                    break;
                                }
                            }
                        }
                        if (found)
                            visit(b, context);
                    }
                    b = next;
                }
            }
        }
    }
}

// Matches OverviewArea in port/include_overrides/building_full.h:
// prev(0), next(8), gridPrev(16), gridNext(24), buildingId(32..47), tileX(48), tileY(52).
struct GridNode {
    GridNode *listPrev, *listNext;
    GridNode *previous, *next;
    int buildingId;
    void *buildingPtr;
    int x, y;
};
static_assert(offsetof(GridNode, previous) == 16, "gridPrev offset");
static_assert(offsetof(GridNode, x) == 48, "tileX offset");

struct GridCell {
    char unknown00[216];
    GridNode *head;
    char unknown98[4096 - 224];
};
extern "C" {
extern int g_mapWidth, g_mapHeight;
extern unsigned char **g_mapgridRows;
extern const char retail_mapgrid_file_1ce5ec[], retail_mapgrid_format_1ce610[];
}
extern "C" void __fastcall provisional_sub_1e180(GridNode *node) {
    int x = node->x;
    int y = node->y;
    if (x < 0 || x >= g_mapWidth || y < 0 || y >= g_mapHeight) {
        g_reportFile = retail_mapgrid_file_1ce5ec;
        g_reportLine = 797;
        Game_Report(1, retail_mapgrid_format_1ce610, x, y, g_mapWidth, g_mapHeight);
        return;
    }
    GridCell *cell = reinterpret_cast<GridCell *>(g_mapgridRows[y / 16]) + x / 16;
    if (node->previous)
        node->previous->next = node->next;
    else
        cell->head = node->next;
    if (node->next)
        node->next->previous = node->previous;
    node->next = 0;
    node->previous = 0;
}
