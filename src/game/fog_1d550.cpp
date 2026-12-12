// Mapgrid.c unit class-range query at RVA 0x1d550 ([0x1d550, 0x1d6ac), 348 bytes).
// Provenance: queue symbol provisional_sub_1d550, promoted to semantic symbol
// @Mapgrid_FindUnitInRange@16. Callers at RVAs 0x1da06, 0x1da86 and 0x1db4a
// pass 1-based classIndex in ECX, team index in EDX, and tile coordinates
// (x, y) on the stack, checking the returned SquadMember* for non-null.

#include "unit_full.h"
#include "unit_type.h"

struct MapgridLinks {
    SquadMember *next;
    SquadMember *previous;
};

struct MapgridUnit {
    SquadMember base;
#ifndef DR_PORT_LP64
    unsigned char mapgridHeader[0x238 - sizeof(SquadMember)];
#endif
    MapgridLinks classLinks[16];
};

struct MapgridUnitType {
    unsigned char baseFields[0xd30];
    int classMask;
    int classRadius;
};

struct MapgridCell {
    int unitCounts[9];
    unsigned char buildingCounts[0x48 - 0x24];
    SquadMember *unitHeads[9];
    unsigned char buildingHeads[0xa0 - 0x6c];
    SquadMember *classHeads[9][16];
    unsigned char buildingClassHeads[0x75c - 0xa0 - 9 * 64];
};

extern "C" {
extern MapgridCell **g_mapgridRows;
extern int g_mapgridWidth;
extern int g_mapgridHeight;
extern int g_gridUnitRadii[16];
}

static inline int absDiff(int a, int b) {
    return (a - b >= 0) ? (a - b) : (b - a);
}

static inline int clampMinZero(int value) {
    return value > 0 ? value : 0;
}

static inline int clampMax(int value, int limit) {
    return value < limit ? value : limit;
}

extern "C" SquadMember *__fastcall Mapgrid_FindUnitInRange(
    int classIndex, int team, int x, int y) {
    int maxRadius = g_gridUnitRadii[classIndex];
    int minGridX = clampMinZero((x - maxRadius) / 16);
    int maxGridX = clampMax((x + maxRadius) / 16 + 1, g_mapgridWidth);
    int maxGridY = clampMax((y + maxRadius) / 16 + 1, g_mapgridHeight);
    int found = 0;
    int minGridY = clampMinZero((y - maxRadius) / 16);

    // Retail leaves `unit` uninitialized before the grid loops (VC4.2 loads EAX
    // from [ebp-0x4] before the outer loop); callers always pass valid in-bounds
    // coordinates where minGridX < maxGridX and minGridY < maxGridY.
    SquadMember *unit;
    int gy, gx;
    for (gy = minGridY; !found && gy < maxGridY; ++gy) {
        for (gx = minGridX; !found && gx < maxGridX; ++gx) {
            MapgridCell *cell = &g_mapgridRows[gy][gx];
            for (unit = cell->classHeads[team][classIndex - 1]; !found && unit; ) {
                int dx = absDiff(x, unit->x);
                int radius = reinterpret_cast<MapgridUnitType *>(unit->type)->classRadius;
                if (dx <= radius) {
                    int dy = absDiff(y, unit->y);
                    if (dy <= radius) {
                        found = 1;
                    } else {
                        unit = reinterpret_cast<MapgridUnit *>(unit)->classLinks[classIndex].next;
                    }
                } else {
                    unit = reinterpret_cast<MapgridUnit *>(unit)->classLinks[classIndex].next;
                }
            }
        }
    }
    return unit;
}
