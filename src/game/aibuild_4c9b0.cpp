// LP64 override for src/aibuild_4c9b0.cpp (Aibuild_CheckAdjacentPlacement, RVA 0x4c9b0).
// Aligns BuildType::width/height (+612) and flags27c (+700) with canonical LP64 BuildingType.
#include "map_element.h"
#include "retail_strings.h"
#include "unit.h"
#include <stddef.h>

struct Effects {
    const char *spriteName;
    short width;
    short height;
    unsigned char *cells;
};

struct BuildType {
    int unknown00;
    void *beffects;
    Effects *effects;
#ifdef DR_PORT_LP64
    unsigned char unknown18[612 - 24];
#else
    unsigned char unknown0c[0x224 - 0x0c];
#endif
    unsigned int unknownBits : 16;
    signed int width : 4;
    signed int height : 4;
    unsigned int unknownBitsHi : 8;
#ifdef DR_PORT_LP64
    unsigned char unknown228[700 - 616];
#else
    unsigned char unknown228[0x27c - 0x228];
#endif
    unsigned int flags27c;
};

#ifdef DR_PORT_LP64
static_assert(offsetof(BuildType, effects) == 16, "LP64 BuildingType::effects");
static_assert(offsetof(BuildType, flags27c) == 700, "LP64 BuildingType::flags");
#endif

struct Building {
    BuildType *type;
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern const char assertion_effects[];
extern const char assertion_position[];
extern const char path_c0[];
extern const char path_ec[];
extern const char path_210[];
extern const char path_234[];
extern const char path_258[];
extern const char path_27c[];
extern const char path_2a0[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
SquadMember *__fastcall Unit_AtTile(int layer, int x, int y);
Building *__fastcall Build_GetAtTile(int x, int y);
}

extern "C" int __fastcall Aibuild_CheckAdjacentPlacement(BuildType *bt, int x, int y)
{
    int hasAdjacent = 0;
    int hasOpenTile = 0;
    int baseHeight = -1;
    int right = x + bt->width;
    int bottom = y + bt->height;

    if (x <= 0 || y <= 0 || right > g_mapWidth || bottom > g_mapHeight)
        return 0;

    if (!bt->effects)
        DR_ASSERT_FILE_AT(2982, path_c0, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c",
                          assertion_effects, "bt->effects");

    unsigned char *effpos = bt->effects->cells;
    if (!effpos)
        DR_ASSERT_FILE_AT(2984, path_ec, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c",
                          assertion_position, "effpos");

    for (int iy = y; bottom > iy; ++iy) {
        if (iy <= 0) {
            effpos += bt->width;
            continue;
        }
        for (int ix = x; right > ix; ++ix, effpos += 2) {
            if (*effpos == 31)
                continue;
            if (ix <= 0 || ix > g_mapWidth)
                return 0;

            MapElement *tile = Line_MapElementAt(
                ix, iy,
                DR_STR(path_210, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c"),
                3009);
            unsigned short word6 = tile->words[6];
            if ((word6 & 0x3e0) != 0x3e0)
                return 0;

            if (baseHeight == -1) {
                baseHeight = word6 & 0x1f;
            } else if ((word6 & 0x1f) != baseHeight) {
                return 0;
            }

            if (Unit_AtTile(1, ix, iy))
                return 0;

            SquadMember *unit = Unit_AtTile(1, ix, iy);
            if (unit && (unit->flags & 8))
                return 0;

            if (!hasOpenTile && (tile->words[2] & 0xf) == 0)
                hasOpenTile = 1;

            if (!hasAdjacent) {
                if (ix == x && ix > 0) {
                    hasAdjacent = (Line_MapElementAt(
                        ix - 1, iy,
                        DR_STR(path_234, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c"),
                        3041)->words[2] & 0xf) != 0;
                    if (!hasAdjacent) {
                        Building *b = Build_GetAtTile(ix - 1, iy);
                        if (b)
                            hasAdjacent = (b->type->flags27c & 0x100) >> 8;
                    }
                } else if (right - ix == 1 && ix < g_mapWidth - 1) {
                    hasAdjacent = (Line_MapElementAt(
                        ix + 1, iy,
                        DR_STR(path_258, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c"),
                        3049)->words[2] & 0xf) != 0;
                    if (!hasAdjacent) {
                        Building *b = Build_GetAtTile(ix + 1, iy);
                        if (b)
                            hasAdjacent = (b->type->flags27c & 0x100) >> 8;
                    }
                } else if (iy == y && iy > 0) {
                    hasAdjacent = (Line_MapElementAt(
                        ix, iy - 1,
                        DR_STR(path_27c, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c"),
                        3057)->words[2] & 0xf) != 0;
                    if (!hasAdjacent) {
                        Building *b = Build_GetAtTile(ix, iy - 1);
                        if (b)
                            hasAdjacent = (b->type->flags27c & 0x100) >> 8;
                    }
                } else if (bottom - iy == 1 && iy < g_mapHeight - 1) {
                    hasAdjacent = (Line_MapElementAt(
                        ix, iy + 1,
                        DR_STR(path_2a0, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c"),
                        3065)->words[2] & 0xf) != 0;
                    if (!hasAdjacent) {
                        Building *b = Build_GetAtTile(ix, iy + 1);
                        if (b)
                            hasAdjacent = (b->type->flags27c & 0x100) >> 8;
                    }
                }
            }
        }
    }

    if (hasOpenTile && hasAdjacent)
        return 1;
    return 0;
}
