// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xa620, 0xad52) (1842 bytes).
// Provisional behavioral reconstruction of Terrain.c tile shade-grid builder and
// 3x3 weighted smoothing filter, compiled under vc42-squad (/Gr default __fastcall).
// Only TerrainCellView::flags at +0x8 is observed here; complete record layout is not claimed.

#include <string.h>
#include <stdint.h>
struct TerrainCellView {
    unsigned char unknown_0[8];
    uint32_t flags;
};
static inline uint32_t readTerrainFlags(const void *c) {
    uint32_t v = 0;
    memcpy(&v, static_cast<const unsigned char *>(c) + 8, sizeof(v));
    return v;
}

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern unsigned char *g_paletteShadeTable;
extern int terrain_offsets_add0[8];

extern const char retail_source_path_001c4d34[];
extern const char retail_source_path_001c4d58[];
extern const char retail_source_path_001c4d7c[];
extern const char retail_source_path_001c4da0[];
extern const char retail_source_path_001c4dc4[];
extern const char retail_source_path_001c4de8[];
extern const char retail_source_path_001c4e0c[];
extern const char retail_source_path_001c4e30[];
extern const char retail_source_path_001c4e54[];

TerrainCellView *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
void __cdecl provisional_sub_d837f(unsigned char *dst, const unsigned long *shadeGrid, unsigned char *paletteShadeTable);

static inline unsigned long clampLeftCell(unsigned long center)
{
    return ((center & 0x0001c0UL) >> 6)
         + ((center & 0xe00000UL) >> 6)
         + ((center & 0x007000UL) >> 3);
}

static inline unsigned long clampRightCell(unsigned long center)
{
    return ((center & 0x000007UL) << 6)
         + ((center & 0x000e00UL) << 3)
         + ((center & 0x038000UL) << 6);
}

static inline unsigned long fieldTL(unsigned long v) { return (v & 0xe00000UL) >> 21; }
static inline unsigned long fieldTC(unsigned long v) { return (v & 0x1c0000UL) >> 18; }
static inline unsigned long fieldTR(unsigned long v) { return (v & 0x038000UL) >> 15; }
static inline unsigned long fieldML(unsigned long v) { return (v & 0x007000UL) >> 12; }
static inline unsigned long fieldMR(unsigned long v) { return (v & 0x000e00UL) >> 9; }
static inline unsigned long fieldBL(unsigned long v) { return (v & 0x0001c0UL) >> 6; }
static inline unsigned long fieldBC(unsigned long v) { return (v & 0x000038UL) >> 3; }
static inline unsigned long fieldBR(unsigned long v) { return (v & 0x000007UL); }

static inline unsigned long fieldAvg(unsigned long v)
{
    return (fieldTL(v) + fieldTC(v) + fieldTR(v)
          + fieldML(v) + fieldMR(v)
          + fieldBL(v) + fieldBC(v) + fieldBR(v)) >> 3;
}

void __fastcall provisional_sub_a620(int x, int y, unsigned char *dst)
{
    unsigned long out4[4][4];
    unsigned long grid6[6][6];

    unsigned long cell_mc = readTerrainFlags(Line_MapElementAt(x, y, retail_source_path_001c4d34, 469)) & 0xffffffUL;
    unsigned long cell_ml;
    unsigned long cell_mr;
    unsigned long cell_tl;
    unsigned long cell_tc;
    unsigned long cell_tr;
    unsigned long cell_bl;
    unsigned long cell_bc;
    unsigned long cell_br;

    if (x > 0) {
        cell_ml = readTerrainFlags(Line_MapElementAt(x - 1, y, retail_source_path_001c4d58, 471)) & 0xffffffUL;
    } else {
        cell_ml = clampLeftCell(cell_mc);
    }

    if (x < g_mapWidth - 1) {
        cell_mr = readTerrainFlags(Line_MapElementAt(x + 1, y, retail_source_path_001c4d7c, 476)) & 0xffffffUL;
    } else {
        cell_mr = clampRightCell(cell_mc);
    }

    if (y > 0) {
        int ym1 = y - 1;
        cell_tc = readTerrainFlags(Line_MapElementAt(x, ym1, retail_source_path_001c4da0, 484)) & 0xffffffUL;
        if (x > 0) {
            cell_tl = readTerrainFlags(Line_MapElementAt(x - 1, ym1, retail_source_path_001c4dc4, 486)) & 0xffffffUL;
        } else {
            cell_tl = clampLeftCell(cell_tc);
        }
        if (x < g_mapWidth - 1) {
            cell_tr = readTerrainFlags(Line_MapElementAt(x + 1, ym1, retail_source_path_001c4de8, 491)) & 0xffffffUL;
        } else {
            cell_tr = clampRightCell(cell_tc);
        }
    } else {
        // Retail shifts by 5 bits (not 15) on the top-edge fallback; preserved verbatim.
        cell_tl = (cell_ml & 0xff8000UL) >> 5;
        cell_tc = (cell_mc & 0xff8000UL) >> 5;
        cell_tr = (cell_mr & 0xff8000UL) >> 5;
    }

    if (y < g_mapHeight - 1) {
        int yp1 = y + 1;
        cell_bc = readTerrainFlags(Line_MapElementAt(x, yp1, retail_source_path_001c4e0c, 507)) & 0xffffffUL;
        if (x > 0) {
            cell_bl = readTerrainFlags(Line_MapElementAt(x - 1, yp1, retail_source_path_001c4e30, 509)) & 0xffffffUL;
        } else {
            cell_bl = clampLeftCell(cell_bc);
        }
        if (x < g_mapWidth - 1) {
            cell_br = readTerrainFlags(Line_MapElementAt(x + 1, yp1, retail_source_path_001c4e54, 514)) & 0xffffffUL;
        } else {
            cell_br = clampRightCell(cell_bc);
        }
    } else {
        // Retail shifts by 5 bits (not 15) on the bottom-edge fallback; preserved verbatim.
        cell_bl = (cell_ml & 0x0001ffUL) << 5;
        cell_bc = (cell_mc & 0x0001ffUL) << 5;
        cell_br = (cell_mr & 0x0001ffUL) << 5;
    }

    grid6[0][0] = terrain_offsets_add0[fieldBR(cell_tl)];
    grid6[0][1] = terrain_offsets_add0[fieldBL(cell_tc)];
    grid6[0][2] = terrain_offsets_add0[fieldBC(cell_tc)];
    grid6[0][3] = terrain_offsets_add0[fieldBR(cell_tc)];
    grid6[0][4] = terrain_offsets_add0[fieldBL(cell_tr)];
    grid6[0][5] = terrain_offsets_add0[fieldBC(cell_tr)];

    grid6[1][0] = terrain_offsets_add0[fieldTR(cell_ml)];
    grid6[1][1] = terrain_offsets_add0[fieldTL(cell_mc)];
    grid6[1][2] = terrain_offsets_add0[fieldTC(cell_mc)];
    grid6[1][3] = terrain_offsets_add0[fieldTR(cell_mc)];
    grid6[1][4] = terrain_offsets_add0[fieldTL(cell_mr)];
    grid6[1][5] = terrain_offsets_add0[fieldTC(cell_mr)];

    grid6[2][0] = terrain_offsets_add0[fieldMR(cell_ml)];
    grid6[2][1] = terrain_offsets_add0[fieldML(cell_mc)];
    grid6[2][2] = terrain_offsets_add0[fieldAvg(cell_mc)];
    grid6[2][3] = terrain_offsets_add0[fieldMR(cell_mc)];
    grid6[2][4] = terrain_offsets_add0[fieldML(cell_mr)];
    grid6[2][5] = terrain_offsets_add0[fieldAvg(cell_mr)];

    grid6[3][0] = terrain_offsets_add0[fieldBR(cell_ml)];
    grid6[3][1] = terrain_offsets_add0[fieldBL(cell_mc)];
    grid6[3][2] = terrain_offsets_add0[fieldBC(cell_mc)];
    grid6[3][3] = terrain_offsets_add0[fieldBR(cell_mc)];
    grid6[3][4] = terrain_offsets_add0[fieldBL(cell_mr)];
    grid6[3][5] = terrain_offsets_add0[fieldBC(cell_mr)];

    grid6[4][0] = terrain_offsets_add0[fieldTR(cell_bl)];
    grid6[4][1] = terrain_offsets_add0[fieldTL(cell_bc)];
    grid6[4][2] = terrain_offsets_add0[fieldTC(cell_bc)];
    grid6[4][3] = terrain_offsets_add0[fieldTR(cell_bc)];
    grid6[4][4] = terrain_offsets_add0[fieldTL(cell_br)];
    grid6[4][5] = terrain_offsets_add0[fieldTC(cell_br)];

    grid6[5][0] = terrain_offsets_add0[fieldMR(cell_bl)];
    grid6[5][1] = terrain_offsets_add0[fieldML(cell_bc)];
    grid6[5][2] = terrain_offsets_add0[fieldAvg(cell_bc)];
    grid6[5][3] = terrain_offsets_add0[fieldMR(cell_bc)];
    grid6[5][4] = terrain_offsets_add0[fieldML(cell_br)];
    grid6[5][5] = terrain_offsets_add0[fieldAvg(cell_br)];

    for (int r = 1; r < 5; ++r) {
        for (int c = 1; c < 5; ++c) {
            unsigned long centerAndOrtho =
                9UL * grid6[r][c]
                + grid6[r - 1][c]
                + grid6[r + 1][c]
                + grid6[r][c - 1]
                + grid6[r][c + 1];
            unsigned long diag =
                grid6[r - 1][c - 1]
                + grid6[r - 1][c + 1]
                + grid6[r + 1][c - 1]
                + grid6[r + 1][c + 1];
            out4[r - 1][c - 1] = (4UL * centerAndOrtho + 3UL * diag) >> 6;
        }
    }

    provisional_sub_d837f(dst, &out4[0][0], g_paletteShadeTable);
}
}
