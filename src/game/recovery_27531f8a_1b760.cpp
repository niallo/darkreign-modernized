#include "game_tables.h"
// Fog.c building line-of-sight coverage sweep at RVA 0x1b760 ([0x1b760, 0x1cdaa), 5706 bytes).
// Retail symbol: @Fog_AddBuildingCoverageAt@28 under profile vc42-squad.
//
// Computes four-quadrant shadow-cast visibility around (x, y) within radius r (< MAXR=20)
// for a building, accounting for terrain elevation and subtracting the building's own
// footprint cell height offsets so the building does not occlude its own sightlines.
// Marks visible low-altitude and high-altitude tiles in the coverage bytemaps and increments
// per-team visibility reference counts in g_teamVisibleTiles / g_teamHighVisibilityTiles.

#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unit_id.h"

namespace {

static const int FOG_MAX_RADIUS = 20;      // MAXR
static const int FOG_MAX_UNIT_ALT = 33;    // MAXUNITALT
static const int FOG_ALT_TABLE_LIMIT = FOG_MAX_UNIT_ALT * 2 + 1 - 1; // 66
static const int FOG_HIGH_ALT_OFFSET = 16; // &altitude[16] = RVA 0x215fc0
static const int FOG_BYTEMAP_STRIDE = 39;  // 2 * (MAXR - 1) + 1
static const int FOG_BYTEMAP_CENTER = 19 * FOG_BYTEMAP_STRIDE + 19; // 0x2f8
static const int FOG_TEAM_COUNT = 9;
static const int FOG_INVALID_RADIUS = static_cast<int>(0x80000000);

struct Bytemap;

struct MapElement {
    unsigned short words[7];
};

struct FogCoverage {
    Bytemap *lowMap;
    unsigned char lowMask;
    unsigned char pad05[3];
    Bytemap *highMap;
    unsigned char highMask;
    unsigned char pad0d[3];
    int teamMask;
    int centerX;
    int centerY;
    int radius;
};

struct BuildingFootprintCell {
    unsigned char flags;
    unsigned char heightOffset;
};

struct BuildingFootprintMap {
    const char *spriteName;
    short width;
    short unknown06;
    const BuildingFootprintCell *cells;
};

struct FogBuildingType {
    unsigned char unknown00[16];
    const BuildingFootprintMap *footprintMap;
    unsigned char unknown0c[612 - 24];
    unsigned unknown224Low : 16;
    signed footprintWidth : 4;
    signed footprintHeight : 4;
    unsigned unknown224High : 8;
};

struct FogBuilding {
    const FogBuildingType *type;
    unsigned char unknown04[184 - 8];
    int x;
    int y;
    unsigned char unknown78[232 - 192];
    UnitId spyUnits[FOG_TEAM_COUNT];
};

} // namespace

extern "C" {

extern unsigned char g_fogLowEnabled;                               // RVA 0x1c9ea4
extern unsigned char g_fogHighEnabled;                              // RVA 0x1c9ea8
extern int g_mapWidth;                                              // RVA 0x1e5a7c
extern int g_mapHeight;                                             // RVA 0x1e5a80
extern int altitude[67][FOG_MAX_RADIUS];                            // RVA 0x215ac0 (&altitude[16] = 0x215fc0)
extern unsigned short **g_teamVisibleTiles[FOG_TEAM_COUNT];         // RVA 0x3425c0
extern unsigned short **g_teamHighVisibilityTiles[FOG_TEAM_COUNT];  // RVA 0x3425e4


extern const char g_fogTileLookupFile[];            // RVA 0x1cd910
extern const char g_fogSweepTwiceFile[];    // RVA 0x1ce0e4
extern const char g_fogSweepTwiceReport[];          // RVA 0x1ce104
extern const char g_fogAddBuildingAssertRadius[];   // RVA 0x1ce290
extern const char g_fogAddBuildingAssertRadiusFile[];    // RVA 0x1ce298
extern const char g_fogAddBuildingAssertLowMap[];   // RVA 0x1ce2b8
extern const char g_fogAddBuildingAssertLowMapFile[];    // RVA 0x1ce2bc
extern const char g_fogAddBuildingAssertHighMap[];  // RVA 0x1ce2dc
extern const char g_fogAddBuildingAssertHighMapFile[];    // RVA 0x1ce2e0
extern const char g_fogAddBuildingAssertAltSweep1[]; // RVA 0x1ce300
extern const char g_fogAddBuildingAssertAltSweep1File[];    // RVA 0x1ce320
extern const char g_fogAddBuildingAssertAltSweep2[]; // RVA 0x1ce340
extern const char g_fogAddBuildingAssertAltSweep2File[];    // RVA 0x1ce360
extern const char g_fogAddBuildingAssertAltSweep3[]; // RVA 0x1ce380
extern const char g_fogAddBuildingAssertAltSweep3File[];    // RVA 0x1ce3a0
extern const char g_fogAddBuildingAssertAltSweep4[]; // RVA 0x1ce3c0
extern const char g_fogAddBuildingAssertAltSweep4File[];    // RVA 0x1ce3e0

void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
unsigned char *__fastcall Bytemap_GetBytes(Bytemap *bytemap);                   // RVA 0x574b0
void __fastcall Mapgrid_MarkDirtyRect(
    int x0, int y0, int x1, int y1, unsigned char mask);                        // RVA 0x1def0
MapElement *__fastcall Line_MapElementAt(
    int x, int y, const char *file, int line);                                  // RVA 0x6c9c0

} // extern "C"

static inline int Fog_SampleTileAltitude(
    int x,
    int y,
    int dx,
    int dy,
    int altOffset,
    int bx0,
    int by0,
    int bx1,
    int by1,
    const BuildingFootprintMap *footprintMap) {
    int height = 0;
    int mapX = x + dx;
    int mapY = y + dy;
    if (mapX >= 0 && mapX < g_mapWidth && mapY >= 0 && mapY < g_mapHeight) {
        height = Line_MapElementAt(
            mapX,
            mapY,
            DR_STR(g_fogTileLookupFile, "D:\\Dev\\Projects\\DarkReign\\Fog.c"),
            144)->words[6] & 31;
    }

    int alt = height - altOffset;
    if (dx >= bx0 && dy >= by0 && dx < bx1 && dy < by1) {
        int index = (dy - by0) * footprintMap->width + (dx - bx0);
        alt -= footprintMap->cells[index].heightOffset;
    }
    return alt;
}

static inline void Fog_PropagateShadow(
    int r2,
    int terrainSlope[FOG_MAX_RADIUS][FOG_MAX_RADIUS],
    int maxSlope[FOG_MAX_RADIUS][FOG_MAX_RADIUS],
    const SpanGrid &shadowTable,
    const unsigned short *cellIndices) {
    const int *terrainFlat = &terrainSlope[0][0];
    const int *maxFlat = &maxSlope[0][0];
    int a;
    int b;

    maxSlope[0][0] = terrainSlope[0][0];
    for (a = 0; a * a < r2; ++a) {
        for (b = 0; a * a + b * b < r2; ++b) {
            const FogShadowSpan &entry = shadowTable[a][b];
            const unsigned short *ptr = &cellIndices[entry.start];
            const unsigned short *end = ptr + entry.count;
            int slope = maxFlat[*ptr++];
            while (ptr < end) {
                int candidate = terrainFlat[*ptr++];
                if (slope < candidate) {
                    slope = candidate;
                }
            }
            maxSlope[a][b] = slope;
        }
    }
}

static inline void Fog_MarkTilePlane(
    int mapX,
    int mapY,
    int bytemapOffset,
    unsigned char *bytemap,
    unsigned int bitMask,
    int teamMask,
    unsigned short **teamPlanes[FOG_TEAM_COUNT]) {
    if (mapX < 0 || mapX >= g_mapWidth || mapY < 0 || mapY >= g_mapHeight) {
        return;
    }
    if (bytemap[bytemapOffset] & bitMask) {
        g_reportFile = DR_STR(g_fogSweepTwiceFile, "D:\\Dev\\Projects\\DarkReign\\Fog.c");
        g_reportLine = 1385;
        Game_Report(1, DR_STR(g_fogSweepTwiceReport, "Fog_Sweeping a unit twice!"));
    }
    bytemap[bytemapOffset] |= static_cast<unsigned char>(bitMask);
    if (teamMask != 0) {
        unsigned short ***plane = teamPlanes;
        int mask = teamMask;
        do {
            if (mask & 1) {
                unsigned short *cell = &(*plane)[mapY][mapX];
                unsigned short val = static_cast<unsigned short>(*cell | 0x8000);
                *cell = val;
                *cell = static_cast<unsigned short>(val + 1);
            }
            mask >>= 1;
            ++plane;
        } while (mask != 0);
    }
}

extern "C" void __fastcall Fog_AddBuildingCoverageAt(
    int x,
    int y,
    int r,
    int terrainModifier,
    FogCoverage *coverage,
    int team,
    FogBuilding *building) {
    int maxSlope[FOG_MAX_RADIUS][FOG_MAX_RADIUS];
    int terrainSlope[FOG_MAX_RADIUS][FOG_MAX_RADIUS];
    int unitSlope[FOG_MAX_RADIUS][FOG_MAX_RADIUS];

    if (r >= FOG_MAX_RADIUS) {
        DR_ASSERT_FILE_AT(
            1717,
            g_fogAddBuildingAssertRadiusFile, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
            g_fogAddBuildingAssertRadius, "r<MAXR");
    }

    if (!g_fogHighEnabled && !g_fogLowEnabled) {
        return;
    }

    int bx0 = building->x - x;
    int by0 = building->y - y;
    const FogBuildingType *buildingType = building->type;
    int bx1 = building->x + buildingType->footprintWidth - x;
    int by1 = building->y + buildingType->footprintHeight - y;

    if (r >= FOG_MAX_RADIUS - 1) {
        r = FOG_MAX_RADIUS - 1;
    }
    if (r <= 0) {
        r = 0;
    }
    int r2 = r * r;

    unsigned char *blo = Bytemap_GetBytes(coverage->lowMap);
    unsigned int lowMask = coverage->lowMask;
    if (!blo) {
        DR_ASSERT_FILE_AT(
            1736,
            g_fogAddBuildingAssertLowMapFile, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
            g_fogAddBuildingAssertLowMap, "blo");
    }

    unsigned char *bhi = Bytemap_GetBytes(coverage->highMap);
    unsigned int highMask = coverage->highMask;
    if (!bhi) {
        DR_ASSERT_FILE_AT(
            1741,
            g_fogAddBuildingAssertHighMapFile, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
            g_fogAddBuildingAssertHighMap, "bhi");
    }

    int altOffset = terrainModifier - FOG_MAX_UNIT_ALT;
    terrainSlope[0][0] = FOG_INVALID_RADIUS;
    maxSlope[0][0] = FOG_INVALID_RADIUS;
    const int *highAltRow = altitude[FOG_HIGH_ALT_OFFSET - altOffset];
    const BuildingFootprintMap *footprintMap = building->type->footprintMap;
    coverage->radius = FOG_INVALID_RADIUS;

    int teamMask = 0;
    for (int t = 0; t < FOG_TEAM_COUNT; ++t) {
        if (Team_HasMutualRelationship(t, team, 4) ||
            g_teamData[t].values44[team] != 0 ||
            UnitId_IsValid(&building->spyUnits[t])) {
            teamMask |= (1 << t);
        }
    }

    Mapgrid_MarkDirtyRect(
        x - r,
        y - r,
        x + r,
        y + r,
        static_cast<unsigned char>(teamMask));

    int a;
    int b;

    // Quadrant 1: dx = +b, dy = +a (a >= 0, b >= 1 in mark pass)
    for (a = 0; a * a < r2; ++a) {
        for (b = 0; a * a + b * b < r2; ++b) {
            int alt = Fog_SampleTileAltitude(x, y, b, a, altOffset, bx0, by0, bx1, by1, footprintMap);
            if (alt < 0 || alt >= FOG_ALT_TABLE_LIMIT) {
                DR_ASSERT_FILE_AT(
                    1795,
                    g_fogAddBuildingAssertAltSweep1File, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAddBuildingAssertAltSweep1, "alt>=0 && alt<MAXUNITALT*2+1-1");
            }
            int d = (a > b) ? a : b;
            terrainSlope[a][b] = altitude[alt][d];
            unitSlope[a][b] = altitude[alt + 1][d];
        }
    }
    Fog_PropagateShadow(
        r2,
        terrainSlope,
        maxSlope,
        g_fogShadowIndexTableA,
        g_fogShadowCellIndicesA.data());
    for (a = 0; a * a < r2; ++a) {
        for (b = 1; a * a + b * b < r2; ++b) {
            int offset = a * FOG_BYTEMAP_STRIDE + b + FOG_BYTEMAP_CENTER;
            if (unitSlope[a][b] >= maxSlope[a][b]) {
                Fog_MarkTilePlane(x + b, y + a, offset, blo, lowMask, teamMask, g_teamVisibleTiles);
            }
            int d = (a > b) ? a : b;
            if (highAltRow[d] >= maxSlope[a][b]) {
                Fog_MarkTilePlane(x + b, y + a, offset, bhi, highMask, teamMask, g_teamHighVisibilityTiles);
            }
        }
    }

    // Quadrant 2: dx = -a, dy = +b (a >= 0, b >= 1 in mark pass)
    for (a = 0; a * a < r2; ++a) {
        for (b = 0; a * a + b * b < r2; ++b) {
            int alt = Fog_SampleTileAltitude(x, y, -a, b, altOffset, bx0, by0, bx1, by1, footprintMap);
            if (alt < 0 || alt >= FOG_ALT_TABLE_LIMIT) {
                DR_ASSERT_FILE_AT(
                    1850,
                    g_fogAddBuildingAssertAltSweep2File, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAddBuildingAssertAltSweep2, "alt>=0 && alt<MAXUNITALT*2+1-1");
            }
            int d = (a > b) ? a : b;
            terrainSlope[a][b] = altitude[alt][d];
            unitSlope[a][b] = altitude[alt + 1][d];
        }
    }
    Fog_PropagateShadow(
        r2,
        terrainSlope,
        maxSlope,
        g_fogShadowIndexTableA,
        g_fogShadowCellIndicesA.data());
    for (a = 0; a * a < r2; ++a) {
        for (b = 1; a * a + b * b < r2; ++b) {
            int offset = b * FOG_BYTEMAP_STRIDE - a + FOG_BYTEMAP_CENTER;
            if (unitSlope[a][b] >= maxSlope[a][b]) {
                Fog_MarkTilePlane(x - a, y + b, offset, blo, lowMask, teamMask, g_teamVisibleTiles);
            }
            int d = (a > b) ? a : b;
            if (highAltRow[d] >= maxSlope[a][b]) {
                Fog_MarkTilePlane(x - a, y + b, offset, bhi, highMask, teamMask, g_teamHighVisibilityTiles);
            }
        }
    }

    // Quadrant 3: dx = -b, dy = -a (a >= 0, b >= 1 in mark pass)
    for (a = 0; a * a < r2; ++a) {
        for (b = 0; a * a + b * b < r2; ++b) {
            int alt = Fog_SampleTileAltitude(x, y, -b, -a, altOffset, bx0, by0, bx1, by1, footprintMap);
            if (alt < 0 || alt >= FOG_ALT_TABLE_LIMIT) {
                DR_ASSERT_FILE_AT(
                    1905,
                    g_fogAddBuildingAssertAltSweep3File, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAddBuildingAssertAltSweep3, "alt>=0 && alt<MAXUNITALT*2+1-1");
            }
            int d = (a > b) ? a : b;
            terrainSlope[a][b] = altitude[alt][d];
            unitSlope[a][b] = altitude[alt + 1][d];
        }
    }
    Fog_PropagateShadow(
        r2,
        terrainSlope,
        maxSlope,
        g_fogShadowIndexTableB,
        g_fogShadowCellIndicesB.data());
    for (a = 0; a * a < r2; ++a) {
        for (b = 1; a * a + b * b < r2; ++b) {
            int offset = -a * FOG_BYTEMAP_STRIDE - b + FOG_BYTEMAP_CENTER;
            if (unitSlope[a][b] >= maxSlope[a][b]) {
                Fog_MarkTilePlane(x - b, y - a, offset, blo, lowMask, teamMask, g_teamVisibleTiles);
            }
            int d = (a > b) ? a : b;
            if (highAltRow[d] >= maxSlope[a][b]) {
                Fog_MarkTilePlane(x - b, y - a, offset, bhi, highMask, teamMask, g_teamHighVisibilityTiles);
            }
        }
    }

    // Quadrant 4: dx = +a, dy = -b (a >= 0, b >= 1 in mark pass)
    for (a = 0; a * a < r2; ++a) {
        for (b = 0; a * a + b * b < r2; ++b) {
            int alt = Fog_SampleTileAltitude(x, y, a, -b, altOffset, bx0, by0, bx1, by1, footprintMap);
            if (alt < 0 || alt >= FOG_ALT_TABLE_LIMIT) {
                DR_ASSERT_FILE_AT(
                    1960,
                    g_fogAddBuildingAssertAltSweep4File, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAddBuildingAssertAltSweep4, "alt>=0 && alt<MAXUNITALT*2+1-1");
            }
            int d = (a > b) ? a : b;
            terrainSlope[a][b] = altitude[alt][d];
            unitSlope[a][b] = altitude[alt + 1][d];
        }
    }
    Fog_PropagateShadow(
        r2,
        terrainSlope,
        maxSlope,
        g_fogShadowIndexTableB,
        g_fogShadowCellIndicesB.data());
    for (a = 0; a * a < r2; ++a) {
        for (b = 1; a * a + b * b < r2; ++b) {
            int offset = -b * FOG_BYTEMAP_STRIDE + a + FOG_BYTEMAP_CENTER;
            if (unitSlope[a][b] >= maxSlope[a][b]) {
                Fog_MarkTilePlane(x + a, y - b, offset, blo, lowMask, teamMask, g_teamVisibleTiles);
            }
            int d = (a > b) ? a : b;
            if (highAltRow[d] >= maxSlope[a][b]) {
                Fog_MarkTilePlane(x + a, y - b, offset, bhi, highMask, teamMask, g_teamHighVisibilityTiles);
            }
        }
    }

    // Origin tile (dx = 0, dy = 0)
    Fog_MarkTilePlane(x, y, FOG_BYTEMAP_CENTER, blo, lowMask, teamMask, g_teamVisibleTiles);
    Fog_MarkTilePlane(x, y, FOG_BYTEMAP_CENTER, bhi, highMask, teamMask, g_teamHighVisibilityTiles);

    coverage->radius = r;
    coverage->teamMask = teamMask;
    coverage->centerX = x;
    coverage->centerY = y;
}
