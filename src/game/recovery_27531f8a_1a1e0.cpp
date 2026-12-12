#include "game_tables.h"
// Clean-room reconstruction of GOG 2.1.0.46 DKREIGN.EXE [0x1a1e0, 0x1b69c) (5308 bytes).
// Symbol: @Fog_AddCoverage@24 (Fog.c, lines 1385..1642).
// Profile: vc42-squad.
//
// Sweeps line-of-sight visibility across four quadrants around (x, y) up to
// clamped radius (0..19) using terrain elevation and precomputed shadow-casting
// index tables, updates the coverage low/high bytemaps (39x39 centered at 0x2f8),
// increments per-team visibility tile counters for all allied/shared-sight teams,
// and records the final coverage metadata.

#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"

static const int FOG_MAX_RADIUS = 20;      // MAXR
static const int FOG_MAX_UNIT_ALT = 33;    // MAXUNITALT
static const int FOG_ALT_TABLE_LIMIT = 66; // MAXUNITALT * 2 + 1 - 1
static const int FOG_HIGH_CEILING = 16;
static const int FOG_BYTEMAP_STRIDE = 39;
static const int FOG_BYTEMAP_CENTER = 0x2f8; // 19 * 39 + 19

struct Bytemap;

struct MapElement {
    unsigned short words[7];
};

struct FogCoverage {
    Bytemap *lowMap;        // +0x00
    unsigned char lowMask;  // +0x04
    unsigned char pad05[3];
    Bytemap *highMap;       // +0x08
    unsigned char highMask; // +0x0c
    unsigned char pad0d[3];
    int teamMask;           // +0x10
    int x;                  // +0x14
    int y;                  // +0x18
    int radius;             // +0x1c
};

extern "C" {
// Callees (existing claims)
void __fastcall Mapgrid_MarkDirtyRect(int x0, int y0, int x1, int y1, int teamMask); // RVA 0x1def0
void __fastcall Game_Assert(int line, const char *file, const char *condition);      // RVA 0x28740
unsigned char *__fastcall Bytemap_GetBytes(Bytemap *bytemap);                        // RVA 0x574b0
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);  // RVA 0x6c9c0

// Existing bound globals
extern unsigned char g_fogLowEnabled;                         // RVA 0x1c9ea4
extern unsigned char g_fogHighEnabled;                        // RVA 0x1c9ea8
extern int g_mapWidth;                                        // RVA 0x1e5a7c
extern int g_mapHeight;                                       // RVA 0x1e5a80
extern int altitude[67][20];                                  // RVA 0x215ac0 (+0x500 = altitude[16])
extern unsigned short **g_teamVisibleTiles[9];                // RVA 0x3425c0
extern unsigned short **g_teamHighVisibilityTiles[9];         // RVA 0x3425e4

// Existing bound string symbols
extern const char g_fogTileLookupFile[];                      // RVA 0x1cd910
extern const char g_fogSweepTwiceReport[];                    // RVA 0x1ce104
extern const char g_fogAddCoverageAssertRadius[];             // RVA 0x1ce120
extern const char g_fogAddCoverageAssertLowMap[];             // RVA 0x1ce148
extern const char g_fogAddCoverageAssertHighMap[];            // RVA 0x1ce16c
extern const char g_fogAddCoverageAssertAltSweep1[];          // RVA 0x1ce190
extern const char g_fogAddCoverageAssertAltSweep2[];          // RVA 0x1ce1d0
extern const char g_fogAddCoverageAssertAltSweep3[];          // RVA 0x1ce210
extern const char g_fogAddCoverageAssertAltSweep4[];          // RVA 0x1ce250

// Proposed C-linkage bindings (existing bare inventory aliases lack leading underscore)
extern const char g_fogSweepTwiceFile[];                      // RVA 0x1ce0e4 (retail_source_path_001ce0e4)
extern const char g_fogAddCoverageAssertRadiusFile[];         // RVA 0x1ce128 (retail_source_path_001ce128)
extern const char g_fogAddCoverageAssertLowMapFile[];         // RVA 0x1ce14c (retail_source_path_001ce14c)
extern const char g_fogAddCoverageAssertHighMapFile[];        // RVA 0x1ce170 (retail_source_path_001ce170)
extern const char g_fogAddCoverageAssertAltSweep1File[];      // RVA 0x1ce1b0 (retail_source_path_001ce1b0)
extern const char g_fogAddCoverageAssertAltSweep2File[];      // RVA 0x1ce1f0 (retail_source_path_001ce1f0)
extern const char g_fogAddCoverageAssertAltSweep3File[];      // RVA 0x1ce230 (retail_source_path_001ce230)
extern const char g_fogAddCoverageAssertAltSweep4File[];      // RVA 0x1ce270 (retail_source_path_001ce270)
}

static inline int Fog_GetTileHeightAt(int tileX, int tileY) {
    if (tileX >= 0 && tileX < g_mapWidth && tileY >= 0 && tileY < g_mapHeight) {
        return Line_MapElementAt(
                   tileX, tileY,
                   DR_STR(g_fogTileLookupFile, "D:\\Dev\\Projects\\DarkReign\\Fog.c"),
                   144)
                   ->words[6] &
               0x1f;
    }
    return 0;
}

static inline void Fog_PropagateShadow(
    int radiusSq,
    int altLo[20][20],
    int shadow[20][20],
    const SpanGrid &table,
    const unsigned short *cellIndices) {
    const int *altLoFlat = &altLo[0][0];
    int *shadowFlat = &shadow[0][0];
    int row;
    int col;
    shadow[0][0] = altLo[0][0];
    for (row = 0; row * row < radiusSq; ++row) {
        for (col = 0; row * row + col * col < radiusSq; ++col) {
            int start = table[row][col].start;
            int count = table[row][col].count;
            const unsigned short *cursor = &cellIndices[start];
            int maxShadow = shadowFlat[*cursor++];
            const unsigned short *end = cursor + count - 1;
            while (cursor < end) {
                int candidate = altLoFlat[*cursor];
                if (candidate > maxShadow) {
                    maxShadow = candidate;
                }
                ++cursor;
            }
            shadow[row][col] = maxShadow;
        }
    }
}

static inline void Fog_MarkVisibleTile(
    int tileX,
    int tileY,
    int dx,
    int dy,
    unsigned char *bytemap,
    int mask,
    int teamMask,
    unsigned short ***teamTiles) {
    if (tileX >= 0 && tileX < g_mapWidth && tileY >= 0 && tileY < g_mapHeight) {
        int offset = dy * FOG_BYTEMAP_STRIDE + dx + FOG_BYTEMAP_CENTER;
        if (bytemap[offset] & mask) {
            g_reportFile = DR_STR(g_fogSweepTwiceFile, "D:\\Dev\\Projects\\DarkReign\\Fog.c");
            g_reportLine = 1385;
            Game_Report(1, DR_STR(g_fogSweepTwiceReport, "Fog_Sweeping a unit twice!"));
        }
        bytemap[offset] |= (unsigned char)mask;
        if (teamMask) {
            int remaining = teamMask;
            unsigned short ***plane = teamTiles;
            do {
                if (remaining & 1) {
                    unsigned short *cell = &(*plane)[tileY][tileX];
                    *cell |= 0x8000;
                    ++(*cell);
                }
                remaining >>= 1;
                ++plane;
            } while (remaining);
        }
    }
}

extern "C" void __fastcall Fog_AddCoverage(
    int x, int y, int radius, int terrainModifier, FogCoverage *coverage, int team) {
    int altHi[20][20];
    int altLo[20][20];
    int shadow[20][20];

    if (radius >= FOG_MAX_RADIUS) {
        DR_ASSERT_FILE_AT(
            1420,
            g_fogAddCoverageAssertRadiusFile, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
            g_fogAddCoverageAssertRadius, "r<MAXR");
    }

    if (!g_fogHighEnabled && !g_fogLowEnabled) {
        return;
    }

    if (radius >= FOG_MAX_RADIUS - 1) {
        radius = FOG_MAX_RADIUS - 1;
    }
    if (radius <= 0) {
        radius = 0;
    }

    int radiusSq = radius * radius;

    unsigned char *blo = Bytemap_GetBytes(coverage->lowMap);
    int lowMask = coverage->lowMask;
    if (!blo) {
        DR_ASSERT_FILE_AT(
            1433,
            g_fogAddCoverageAssertLowMapFile, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
            g_fogAddCoverageAssertLowMap, "blo");
    }

    unsigned char *bhi = Bytemap_GetBytes(coverage->highMap);
    int highMask = coverage->highMask;
    if (!bhi) {
        DR_ASSERT_FILE_AT(
            1438,
            g_fogAddCoverageAssertHighMapFile, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
            g_fogAddCoverageAssertHighMap, "bhi");
    }

    int altOffset = terrainModifier - FOG_MAX_UNIT_ALT;
    altLo[0][0] = (int)0x80000000;
    shadow[0][0] = (int)0x80000000;
    coverage->radius = (int)0x80000000;

    int *highAltRow = altitude[FOG_HIGH_CEILING - altOffset];

    int teamMask = 0;
    for (int teamIndex = 0; teamIndex < 9; ++teamIndex) {
        if (Team_HasMutualRelationship(teamIndex, team, 4) ||
            g_teamData[teamIndex].values44[team] != 0) {
            teamMask |= (1 << teamIndex);
        }
    }

    Mapgrid_MarkDirtyRect(x - radius, y - radius, x + radius, y + radius, teamMask);

    int row;
    int col;

    // Quadrant 1: (+col, +row)
    for (row = 0; row * row < radiusSq; ++row) {
        for (col = 0; row * row + col * col < radiusSq; ++col) {
            int alt = Fog_GetTileHeightAt(x + col, y + row) - altOffset;
            if (alt < 0 || alt >= FOG_ALT_TABLE_LIMIT) {
                DR_ASSERT_FILE_AT(
                    1481,
                    g_fogAddCoverageAssertAltSweep1File, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAddCoverageAssertAltSweep1, "alt>=0 && alt<MAXUNITALT*2+1-1");
            }
            int dist = (row > col) ? row : col;
            altLo[row][col] = altitude[alt][dist];
            altHi[row][col] = altitude[alt + 1][dist];
        }
    }
    Fog_PropagateShadow(radiusSq, altLo, shadow, g_fogShadowIndexTableA, g_fogShadowCellIndicesA.data());
    for (row = 0; row * row < radiusSq; ++row) {
        for (col = 1; row * row + col * col < radiusSq; ++col) {
            if (altHi[row][col] >= shadow[row][col]) {
                Fog_MarkVisibleTile(
                    x + col, y + row, col, row, blo, lowMask, teamMask, g_teamVisibleTiles);
            }
            int dist = (row > col) ? row : col;
            if (highAltRow[dist] >= shadow[row][col]) {
                Fog_MarkVisibleTile(
                    x + col, y + row, col, row, bhi, highMask, teamMask, g_teamHighVisibilityTiles);
            }
        }
    }

    // Quadrant 2: (-row, +col)
    for (row = 0; row * row < radiusSq; ++row) {
        for (col = 0; row * row + col * col < radiusSq; ++col) {
            int alt = Fog_GetTileHeightAt(x - row, y + col) - altOffset;
            if (alt < 0 || alt >= FOG_ALT_TABLE_LIMIT) {
                DR_ASSERT_FILE_AT(
                    1536,
                    g_fogAddCoverageAssertAltSweep2File, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAddCoverageAssertAltSweep2, "alt>=0 && alt<MAXUNITALT*2+1-1");
            }
            int dist = (row > col) ? row : col;
            altLo[row][col] = altitude[alt][dist];
            altHi[row][col] = altitude[alt + 1][dist];
        }
    }
    Fog_PropagateShadow(radiusSq, altLo, shadow, g_fogShadowIndexTableA, g_fogShadowCellIndicesA.data());
    for (row = 0; row * row < radiusSq; ++row) {
        for (col = 1; row * row + col * col < radiusSq; ++col) {
            if (altHi[row][col] >= shadow[row][col]) {
                Fog_MarkVisibleTile(
                    x - row, y + col, -row, col, blo, lowMask, teamMask, g_teamVisibleTiles);
            }
            int dist = (row > col) ? row : col;
            if (highAltRow[dist] >= shadow[row][col]) {
                Fog_MarkVisibleTile(
                    x - row, y + col, -row, col, bhi, highMask, teamMask, g_teamHighVisibilityTiles);
            }
        }
    }

    // Quadrant 3: (-col, -row)
    for (row = 0; row * row < radiusSq; ++row) {
        for (col = 0; row * row + col * col < radiusSq; ++col) {
            int alt = Fog_GetTileHeightAt(x - col, y - row) - altOffset;
            if (alt < 0 || alt >= FOG_ALT_TABLE_LIMIT) {
                DR_ASSERT_FILE_AT(
                    1589,
                    g_fogAddCoverageAssertAltSweep3File, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAddCoverageAssertAltSweep3, "alt>=0 && alt<MAXUNITALT*2+1-1");
            }
            int dist = (row > col) ? row : col;
            altLo[row][col] = altitude[alt][dist];
            altHi[row][col] = altitude[alt + 1][dist];
        }
    }
    Fog_PropagateShadow(radiusSq, altLo, shadow, g_fogShadowIndexTableB, g_fogShadowCellIndicesB.data());
    for (row = 0; row * row < radiusSq; ++row) {
        for (col = 1; row * row + col * col < radiusSq; ++col) {
            if (altHi[row][col] >= shadow[row][col]) {
                Fog_MarkVisibleTile(
                    x - col, y - row, -col, -row, blo, lowMask, teamMask, g_teamVisibleTiles);
            }
            int dist = (row > col) ? row : col;
            if (highAltRow[dist] >= shadow[row][col]) {
                Fog_MarkVisibleTile(
                    x - col, y - row, -col, -row, bhi, highMask, teamMask, g_teamHighVisibilityTiles);
            }
        }
    }

    // Quadrant 4: (+row, -col)
    for (row = 0; row * row < radiusSq; ++row) {
        for (col = 0; row * row + col * col < radiusSq; ++col) {
            int alt = Fog_GetTileHeightAt(x + row, y - col) - altOffset;
            if (alt < 0 || alt >= FOG_ALT_TABLE_LIMIT) {
                DR_ASSERT_FILE_AT(
                    1642,
                    g_fogAddCoverageAssertAltSweep4File, "D:\\Dev\\Projects\\DarkReign\\Fog.c",
                    g_fogAddCoverageAssertAltSweep4, "alt>=0 && alt<MAXUNITALT*2+1-1");
            }
            int dist = (row > col) ? row : col;
            altLo[row][col] = altitude[alt][dist];
            altHi[row][col] = altitude[alt + 1][dist];
        }
    }
    Fog_PropagateShadow(radiusSq, altLo, shadow, g_fogShadowIndexTableB, g_fogShadowCellIndicesB.data());
    for (row = 0; row * row < radiusSq; ++row) {
        for (col = 1; row * row + col * col < radiusSq; ++col) {
            if (altHi[row][col] >= shadow[row][col]) {
                Fog_MarkVisibleTile(
                    x + row, y - col, row, -col, blo, lowMask, teamMask, g_teamVisibleTiles);
            }
            int dist = (row > col) ? row : col;
            if (highAltRow[dist] >= shadow[row][col]) {
                Fog_MarkVisibleTile(
                    x + row, y - col, row, -col, bhi, highMask, teamMask, g_teamHighVisibilityTiles);
            }
        }
    }

    // Center tile (0, 0)
    Fog_MarkVisibleTile(x, y, 0, 0, blo, lowMask, teamMask, g_teamVisibleTiles);
    Fog_MarkVisibleTile(x, y, 0, 0, bhi, highMask, teamMask, g_teamHighVisibilityTiles);

    coverage->radius = radius;
    coverage->teamMask = teamMask;
    coverage->x = x;
    coverage->y = y;
}
