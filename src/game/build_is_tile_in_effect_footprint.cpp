// Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0xcb880..0xcb9f2 (370 bytes).
// Provisional symbol: provisional_sub_cb880.
// Source unit: D:\Dev\Projects\DarkReign\Build.c (lines 5128 and 5132).
// Checks whether map tile (tileX, tileY) overlaps a building's non-empty
// effect footprint at (buildX, buildY), or is within a 1-tile Chebyshev
// neighborhood of an active effect cell when BuildingType flag 0x2000 at
// +0x27c is set.

#include "game_error.h"
#include "retail_strings.h"

struct EffectCell {
    unsigned char kind;
    unsigned char other;
};

struct Effects {
    const char *spriteName; // +0x00 (8B on LP64)
    short width;            // +0x08
    short height;           // +0x0a
    EffectCell *cells;      // +0x10
};

struct BuildingType {
    unsigned int headerTag;             // +0x000 (arm64: 0)
    void *buildEffects;                 // +0x004 (arm64: 8)
    Effects *effects;                   // +0x008 (arm64: 16)
    char mainImage[13];                 // +0x00c (arm64: 24)
#ifdef DR_PORT_LP64
    unsigned char padding019[700 - 37]; // arm64: flags at 700 (building_full.h)
#else
    unsigned char padding019[0x27c - 0x019];
#endif
    unsigned int flags27c;              // +0x27c (arm64: 700)
};

enum {
    EFFECT_CELL_EMPTY = 31,
    BUILDING_FLAG_ADJACENT_FOOTPRINT = 0x2000
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);

extern const char g_buildFootprintNoEffectsFile[];  // RVA 0x1fb704: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildNoEffectsErrorFmt[];     // RVA 0x1fb728: "No effects for %s"
extern const char g_buildEffposAssertCond[];      // RVA 0x1fb73c: "effpos"
extern const char g_buildEffposAssertFile[];  // RVA 0x1fb744: "D:\\Dev\\Projects\\DarkReign\\Build.c"
}

extern "C" int __fastcall Build_IsTileInEffectFootprint(
    BuildingType *buildingType,
    int buildX,
    int buildY,
    int tileX,
    int tileY)
{
    Effects *effects = buildingType->effects;
    if (!effects) {
        g_errorFile = DR_STR(g_buildFootprintNoEffectsFile, "D:\\Dev\\Projects\\DarkReign\\Build.c");
        g_errorLine = 5128;
        Game_Error(4, DR_STR(g_buildNoEffectsErrorFmt, "No effects for %s"), buildingType->mainImage);
    }

    EffectCell *effpos = effects->cells;
    if (!effpos) {
        DR_ASSERT_FILE_AT(5132, g_buildEffposAssertFile, "D:\\Dev\\Projects\\DarkReign\\Build.c", g_buildEffposAssertCond, "effpos");
    }

    int localX = tileX - buildX;
    int localY = tileY - buildY;

    if (tileX >= buildX && buildX + effects->width > tileX &&
        tileY >= buildY && buildY + effects->height > tileY) {
        if (effpos[localY * effects->width + localX].kind != EFFECT_CELL_EMPTY) {
            return 1;
        }
    }

    if (buildingType->flags27c & BUILDING_FLAG_ADJACENT_FOOTPRINT) {
        if (buildX - 1 <= tileX && buildX + effects->width >= tileX &&
            buildY - 1 <= tileY && buildY + effects->height >= tileY) {
            int checkY;
            int checkX;
            for (checkY = tileY - 1; checkY <= tileY + 1; ++checkY) {
                for (checkX = tileX - 1; checkX <= tileX + 1; ++checkX) {
                    if (checkX >= buildX && checkX < buildX + effects->width &&
                        checkY >= buildY && checkY < buildY + effects->height) {
                        if (effpos[(checkY - buildY) * effects->width + (checkX - buildX)].kind != EFFECT_CELL_EMPTY) {
                            return 1;
                        }
                    }
                }
            }
        }
    }

    return 0;
}
