// Retail provenance: GOG 2.1.0.46 DKREIGN.EXE, Mapgrid.c
// RVA 0x1dbc0..0x1dcf4 (308 bytes), @Fog_NotifyUnitAdded@12 (provisional_call_1dbc0)
// Profile: vc42-squad

#include "unit.h"
#include "unit_type.h"
#include "game_report.h"
#include "retail_strings.h"

struct MapgridLinks {
    SquadMember *next;
    SquadMember *previous;
};

static inline MapgridLinks &mapgridUnitLinks(SquadMember *unit) {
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

extern "C" {
extern unsigned char **g_mapgridRows;
extern int g_mapWidth;
extern int g_mapHeight;

// Retail .data strings (missing bindings in config/bindings.json):
extern const char g_mapgridAddUnitFile[];    // 0x1ce4b8 (retail_source_path_001ce4b8): "D:\\Dev\\Projects\\DarkReign\\Mapgrid.c"
extern const char g_mapgridAddUnitFormat[];  // 0x1ce4dc: "Coordinate (%d,%d) out of range (0,0,%d,%d)"
}

extern "C" void __fastcall Fog_NotifyUnitAdded(SquadMember *unit, int x, int y) {
    if (x < 0 || x >= g_mapWidth || y < 0 || y >= g_mapHeight) {
        g_reportFile = DR_STR(g_mapgridAddUnitFile, "D:\\Dev\\Projects\\DarkReign\\Mapgrid.c");
        g_reportLine = 536;
        Game_Report(
            1,
            DR_STR(g_mapgridAddUnitFormat, "Coordinate (%d,%d) out of range (0,0,%d,%d)"),
            x,
            y,
            g_mapWidth,
            g_mapHeight);
        return;
    }

    MapgridCell *cell = reinterpret_cast<MapgridCell *>(g_mapgridRows[y / 16]) + x / 16;
    int team = unit->teamIndex;
    SquadMember *oldHead = cell->heads[team];
    if (oldHead) {
        mapgridUnitLinks(oldHead).previous = unit;
    }
    mapgridUnitLinks(unit).previous = 0;
    mapgridUnitLinks(unit).next = oldHead;
    ++cell->counts[team];
    cell->heads[team] = unit;

    if (unit->type->flags & 0x20000) {
        unsigned int mask = *reinterpret_cast<const unsigned int *>(unit->type->unknownce8 + (0xd30 - 0xce8));
        if (mask) {
            SquadMember **head = cell->classes[team];
            for (int idx = 0; mask && idx < 16; ++idx, mask >>= 1, ++head) {
                if (mask & 1) {
                    MapgridLinks *pair = reinterpret_cast<MapgridLinks *>(reinterpret_cast<char *>(unit) + 1088) + idx;
                    SquadMember *prevHead = *head;
                    if (prevHead) {
                        MapgridLinks *prevPair = reinterpret_cast<MapgridLinks *>(reinterpret_cast<char *>(prevHead) + 1088) + idx;
                        prevPair->previous = unit;
                    }
                    pair->next = prevHead;
                    pair->previous = 0;
                    *head = unit;
                }
            }
        }
    }
}
