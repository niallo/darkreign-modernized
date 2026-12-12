// The admitted Mapgrid routine provides the cell layout and a same-object control.
#include "unit.h"
#include "unit_type.h"
#include "game_report.h"

extern "C" {
extern unsigned char **g_mapgridRows;
extern int g_mapWidth, g_mapHeight;
char g_mapgridUnlinkFile[] = "D:\\Dev\\Projects\\DarkReign\\Mapgrid.c";
char g_mapgridUnlinkFormat[] = "Coordinate (%d,%d) out of range (0,0,%d,%d)";
}

struct MapgridLinks {
    SquadMember *next;
    SquadMember *previous;
};

static inline MapgridLinks &links(SquadMember *unit) {
    return *reinterpret_cast<MapgridLinks *>(reinterpret_cast<char *>(unit) + 752);
}

struct MapgridCell {
    int counts[9];
    int buildingCounts[9];
    SquadMember *heads[9];
    void *buildingHeads[9];
    void *overviewHead;
    void *overlayHead;
    SquadMember *classes[9][16];
    unsigned char padTail[4096 - 72 - 72 - 72 - 16 - 9 * 16 * 8];
};

extern "C" void __fastcall Fog_NotifyUnitRemoved(SquadMember *unit, int x, int y) {
    if (x < 0 || x >= g_mapWidth || y < 0 || y >= g_mapHeight) {
        g_reportFile = g_mapgridUnlinkFile;
        g_reportLine = 601;
        Game_Report(1, g_mapgridUnlinkFormat, x, y, g_mapWidth, g_mapHeight);
        return;
    }
    MapgridCell *cell = reinterpret_cast<MapgridCell *>(g_mapgridRows[y / 16]) + x / 16;
    int team = unit->teamIndex;
    if (!links(unit).previous)
        cell->heads[team] = links(unit).next;
    else
        links(links(unit).previous).next = links(unit).next;
    if (links(unit).next)
        links(links(unit).next).previous = links(unit).previous;
    links(unit).previous = 0;
    links(unit).next = 0;
    --cell->counts[team];
    if (unit->type->flags & 0x20000) {
        unsigned int mask = *reinterpret_cast<const unsigned int *>(unit->type->unknownce8 + (0xd30 - 0xce8));
        if (mask) {
            SquadMember **head = cell->classes[team];
            for (int idx = 0; mask && idx < 16; ++idx, mask >>= 1, ++head) {
                if (mask & 1) {
                    MapgridLinks *pair = reinterpret_cast<MapgridLinks *>(reinterpret_cast<char *>(unit) + 1088) + idx;
                    if (pair->previous) {
                        MapgridLinks *prevPair = reinterpret_cast<MapgridLinks *>(reinterpret_cast<char *>(pair->previous) + 1088) + idx;
                        prevPair->next = pair->next;
                    } else {
                        *head = pair->next;
                    }
                    if (pair->next) {
                        MapgridLinks *nextPair = reinterpret_cast<MapgridLinks *>(reinterpret_cast<char *>(pair->next) + 1088) + idx;
                        nextPair->previous = pair->previous;
                    }
                    pair->next = 0;
                    pair->previous = 0;
                }
            }
        }
    }
}

#include "unitinit.h"
#include <string.h>

struct GridBuildingType {
    unsigned char unknown0[612];
    volatile unsigned footprint;          // arm64: 612 (i386 +0x224)
    char unknown228[700 - 616];
    unsigned flags;                       // arm64: 700 (i386 +0x27c)
    int unknown280;                       // arm64: 704 (i386 +0x280)
    volatile int firstMask, firstRadius, secondMask, secondRadius; // arm64: 708..723
    char unknown294[816 - 724];           // total sizeof == 816
};

extern "C" {
extern int g_mapgridWidth, g_mapgridHeight;
extern int g_mapgridMaxFootprintWidth, g_mapgridMaxFootprintHeight;
extern int g_mapgridOriginX, g_mapgridOriginY, g_mapgridState;
extern int g_gridBuildingRadii[16], g_gridUnitRadii[16];
extern int g_gridBuildingTypeCount;
extern GridBuildingType *g_gridBuildingTypes;
extern const char g_gridAllocCondition[], g_gridAllocFile[];
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
}

static inline void updateRadii(int mask, int radius, int *values) {
    unsigned umask = static_cast<unsigned>(mask);
    for (int i = 1; umask && i < 16; umask >>= 1, ++i) {
        if ((umask & 1) && values[i] < radius)
            values[i] = radius;
    }
}

extern "C" void __fastcall provisional_sub_1d290() {
    g_mapgridWidth = (g_mapWidth + 15) / 16;
    g_mapgridHeight = (g_mapHeight + 15) / 16;
    g_mapgridRows = static_cast<unsigned char **>(Game_Allocate(sizeof(*g_mapgridRows) * g_mapgridHeight));
    if (!g_mapgridRows)
        Game_Assert(68, g_gridAllocFile, g_gridAllocCondition);
    g_mapgridRows[0] = static_cast<unsigned char *>(Game_Allocate(g_mapgridHeight * g_mapgridWidth * sizeof(MapgridCell)));
    int y;
    for (y = 1; y < g_mapgridHeight; ++y)
        g_mapgridRows[y] = g_mapgridRows[y-1] + sizeof(MapgridCell) * g_mapgridWidth;
    memset(g_mapgridRows[0], 0, g_mapgridHeight * g_mapgridWidth * sizeof(MapgridCell));
    g_mapgridMaxFootprintWidth = 0;
    g_mapgridMaxFootprintHeight = 0;
    g_mapgridOriginX = 0;
    g_mapgridOriginY = 0;
    g_mapgridState = 0;
    memset(g_gridBuildingRadii, 0, sizeof(g_gridBuildingRadii));
    memset(g_gridUnitRadii, 0, sizeof(g_gridUnitRadii));
    for (y = 0; y < Units_UnitTypeCount(); ++y) {
        UnitType *type = Units_GetUnitType(y);
        if (type->flags & 0x20000) {
            int mask = *reinterpret_cast<volatile int *>(reinterpret_cast<char *>(type) + 0xd40);
            int radius = *reinterpret_cast<volatile int *>(reinterpret_cast<char *>(type) + 0xd44);
            updateRadii(mask, radius, g_gridUnitRadii);
        }
    }
    for (y = 0; y < g_gridBuildingTypeCount; ++y) {
        GridBuildingType *type = &g_gridBuildingTypes[y];
        if (type->flags & 1) {
            int mask = type->firstMask;
            int radius = type->firstRadius;
            unsigned bits = type->footprint;
            int height = int((bits & 0xfff00000u) << 8);
            int width = int((bits & 0xffff0000u) << 12);
            int chosen;
            if (height < width)
                chosen = int(bits << 12);
            else
                chosen = int(bits << 8);
            radius += chosen >> 28;
            updateRadii(mask, radius, g_gridBuildingRadii);
        }
        if (type->flags & 2) {
            int mask = type->secondMask;
            int radius = type->secondRadius;
            unsigned bits = type->footprint;
            int height = int((bits & 0xfff00000u) << 8);
            int width = int((bits & 0xffff0000u) << 12);
            int chosen;
            if (height < width)
                chosen = int(bits << 12);
            else
                chosen = int(bits << 8);
            radius += chosen >> 28;
            updateRadii(mask, radius, g_gridBuildingRadii);
        }
    }
}

extern "C" {
const char g_gridAllocCondition[] = "mapgrid";
const char g_gridAllocFile[] = "D:\\Dev\\Projects\\DarkReign\\Mapgrid.c";
}

// Append to the Mapgrid owner TU at evidence base 07a59d4a.
struct MapgridBuildingView;

struct MapgridBuildingLinks {
    MapgridBuildingView *next;
    MapgridBuildingView *previous;
};

struct MapgridBuildingView {
    GridBuildingType *type;
    char unknown04[152 - 8];
    int team;
    char unknown54[592 - 156];
    MapgridBuildingView *previous;
    MapgridBuildingView *next;
    void *overviewArea;
    MapgridBuildingLinks firstLinks[16];
    MapgridBuildingLinks secondLinks[16];
};

struct MapgridBuildingCell {
    int unitCounts[9];
    int buildingCounts[9];
    SquadMember *unitHeads[9];
    MapgridBuildingView *buildingHeads[9];
    void *overviewHead;
    void *overlayHead;
    SquadMember *classes[9][16];
    MapgridBuildingView *firstHeads[9][16];
    MapgridBuildingView *secondHeads[9][16];
};

extern "C" {
char g_mapgridRemoveBuildingFile[] = "D:\\Dev\\Projects\\DarkReign\\Mapgrid.c";
char g_mapgridRemoveBuildingFormat[] = "Coordinate (%d,%d) out of range (0,0,%d,%d)";
}

extern "C" void __fastcall RemoveBuildingAt(MapgridBuildingView *building, int x, int y) {
    if (x >= 0) {
      int boundWidth = g_mapWidth;
      if (boundWidth > x) {
       if (y >= 0) {
        int boundHeight = g_mapHeight;
        if (boundHeight > y) {
        MapgridCell *row = reinterpret_cast<MapgridCell *>(g_mapgridRows[y / 16]);
        MapgridBuildingCell *cell = reinterpret_cast<MapgridBuildingCell *>(row + x / 16);
        int team = building->team;
        if (building->previous)
            building->previous->next = building->next;
        else
            cell->buildingHeads[team] = building->next;
        if (building->next)
            building->next->previous = building->previous;
        building->previous = 0;
        building->next = 0;
        --cell->buildingCounts[team];

        if (building->type->flags & 1) {
            int mask = building->type->firstMask;
            if (mask) {
                MapgridBuildingView **head;
                MapgridBuildingLinks *pair;
                int offset;
                int headTeam = team;
                pair = building->firstLinks + 1;
                head = cell->firstHeads[headTeam];
                offset = sizeof(MapgridBuildingLinks);
                do {
                    if (mask & 1) {
                        MapgridBuildingView *previous = pair->previous;
                        MapgridBuildingView *next = pair->next;
                        if (previous)
                            reinterpret_cast<MapgridBuildingLinks *>(
                                reinterpret_cast<char *>(previous->firstLinks) + offset)->next = next;
                        else
                            *head = next;
                        if (pair->next)
                            reinterpret_cast<MapgridBuildingLinks *>(
                                reinterpret_cast<char *>(pair->next->firstLinks) + offset)->previous = pair->previous;
                        pair->next = 0;
                        pair->previous = 0;
                    }
                    mask >>= 1;
                    ++head;
                    ++pair;
                    offset += sizeof(MapgridBuildingLinks);
                } while (mask);
            }
        }

        if (building->type->flags & 2) {
            int mask = building->type->secondMask;
            if (mask) {
                MapgridBuildingView **head = cell->secondHeads[team];
                MapgridBuildingLinks *pair = building->secondLinks + 1;
                int offset = sizeof(MapgridBuildingLinks);
                do {
                    if (mask & 1) {
                        if (pair->previous)
                            reinterpret_cast<MapgridBuildingLinks *>(
                                reinterpret_cast<char *>(pair->previous->secondLinks) + offset)->next = pair->next;
                        else
                            *head = pair->next;
                        if (pair->next)
                            reinterpret_cast<MapgridBuildingLinks *>(
                                reinterpret_cast<char *>(pair->next->secondLinks) + offset)->previous = pair->previous;
                        pair->next = 0;
                        pair->previous = 0;
                    }
                    mask >>= 1;
                    ++head;
                    ++pair;
                    offset += sizeof(MapgridBuildingLinks);
                } while (mask);
            }
        }
        return;
    }
    }
    }
    }

    int height = g_mapHeight;
    int width = g_mapWidth;
    g_reportFile = g_mapgridRemoveBuildingFile;
    g_reportLine = 929;
    Game_Report(1, g_mapgridRemoveBuildingFormat, x, y, width, height);
}
