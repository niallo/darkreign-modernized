// Clean-room reconstruction of GOG 2.1.0.46 DKREIGN.EXE [0x1cdc0, 0x1cfa4) (484 bytes).
// Symbol: @Fog_ClearCoverage@4 (Fog.c, lines 2102..2106).
// Profile: vc42-squad.

#include "retail_strings.h"

struct Bytemap;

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
void __fastcall Mapgrid_MarkDirtyRect(int x0, int y0, int x1, int y1, int teamMask);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
unsigned char *__fastcall Bytemap_GetBytes(Bytemap *bytemap);

extern unsigned char g_fogLowEnabled;
extern unsigned char g_fogHighEnabled;
extern unsigned short **g_teamVisibleTiles[9];
extern unsigned short **g_teamHighVisibilityTiles[9];

extern const char g_fogClearCoverageAssertLowMap[];
extern const char g_fogClearCoverageAssertLowFile[];
extern const char g_fogClearCoverageAssertHighMap[];
extern const char g_fogClearCoverageAssertHighFile[];

void __fastcall Fog_ClearCoverage(FogCoverage *coverage) {
    if (!g_fogHighEnabled && !g_fogLowEnabled)
        return;

    int cx = coverage->x;
    int cy = coverage->y;
    unsigned char *blo = Bytemap_GetBytes(coverage->lowMap);
    unsigned lowMask = coverage->lowMask;
    if (!blo)
        Game_Assert(2102, DR_STR(g_fogClearCoverageAssertLowFile, "D:\\Dev\\Projects\\DarkReign\\Fog.c"),
                    DR_STR(g_fogClearCoverageAssertLowMap, "blo"));

    unsigned char *bhi = Bytemap_GetBytes(coverage->highMap);
    unsigned highMask = coverage->highMask;
    if (!bhi)
        Game_Assert(2106, DR_STR(g_fogClearCoverageAssertHighFile, "D:\\Dev\\Projects\\DarkReign\\Fog.c"),
                    DR_STR(g_fogClearCoverageAssertHighMap, "bhi"));

    int r = coverage->radius;
    Mapgrid_MarkDirtyRect(cx - r, cy - r, cx + r, cy + r, coverage->teamMask);

    for (int dy = -r; dy <= r; ++dy) {
        int ty = cy + dy;
        int rowOff = dy * 39;
        for (int dx = -r; dx <= r; ++dx) {
            int tx = cx + dx;
            int idx = rowOff + dx + 0x2f8;
            if (blo[idx] & lowMask) {
                int mask = coverage->teamMask;
                int t = 0;
                while (mask != 0) {
                    if (mask & 1)
                        --g_teamVisibleTiles[t][ty][tx];
                    mask >>= 1;
                    ++t;
                }
                blo[idx] &= (unsigned char)~lowMask;
            }
            if (bhi[idx] & highMask) {
                int mask = coverage->teamMask;
                int t = 0;
                while (mask != 0) {
                    if (mask & 1)
                        --g_teamHighVisibilityTiles[t][ty][tx];
                    mask >>= 1;
                    ++t;
                }
                bhi[idx] &= (unsigned char)~highMask;
            }
        }
    }

    coverage->radius = 0;
    coverage->teamMask = 0;
}
}
