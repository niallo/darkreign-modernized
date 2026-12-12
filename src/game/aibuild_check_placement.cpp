// LP64 override for src/aibuild_check_placement.cpp (provisional_sub_4c6c0).
// Aligns BuildType::width/height (+612) with canonical LP64 BuildingType.
#include "map_element.h"
#include "unit.h"
#include <stddef.h>

struct BuildEffects {
    unsigned char *ebits;
    int anchorX, anchorY;
    int left, top, right, bottom;
    int width;
};

struct EffectCell {
    unsigned char kind, other;
};

struct Effects {
    const char *spriteName;
    short width;
    short height;
    EffectCell *cells;
};

struct BuildType {
    int unknown;
    BuildEffects *beffects;
    Effects *effects;
#ifdef DR_PORT_LP64
    unsigned char unknown18[612 - 24];
#else
    unsigned char unknown0c[0x224 - 0xc];
#endif
    unsigned int unknownBits : 16;
    signed int width : 4;
    signed int height : 4;
};

#ifdef DR_PORT_LP64
static_assert(offsetof(BuildType, beffects) == 8, "LP64 BuildingType::beffects");
static_assert(offsetof(BuildType, effects) == 16, "LP64 BuildingType::effects");
#endif

extern "C" {
extern int g_mapWidth, g_mapHeight;
extern const char retail_source_path_001d80b4[], retail_source_path_001d80ec[];
extern const char retail_source_path_001d8110[], retail_source_path_001d8134[];
extern const char retail_source_path_001d8164[], retail_source_path_001d8190[];
extern const char conditionBeffects[], conditionEbits[], conditionEffects[], conditionEffpos[];
void __fastcall Game_Assert(int, const char *, const char *);
MapElement *__fastcall Line_MapElementAt(int, int, const char *, int);
SquadMember *__fastcall Unit_AtTile(int, int, int);
}

extern "C" int __fastcall provisional_sub_4c6c0(BuildType *bt, int x, int y)
{
    if (!bt->beffects)
        Game_Assert(2823, retail_source_path_001d80b4, conditionBeffects);
    if (!bt->beffects->ebits)
        Game_Assert(2824, retail_source_path_001d80ec, conditionEbits);
    BuildEffects *effects = bt->beffects;
    --x;
    --y;
    if (x + effects->left <= 0 || y + effects->top <= 0 ||
        x + effects->right > g_mapWidth || y + effects->bottom > g_mapHeight)
        return 0;
    if (effects->anchorX == -1)
        return 1;
    int anchorX = x + effects->anchorX;
    int anchorY = y + effects->anchorY;
    int terrain = Line_MapElementAt(anchorX, anchorY,
                                    retail_source_path_001d8110, 2852)->words[6] & 31;
    int stride = (effects->width + 7) / 8;
    int row;
    int bottom = effects->bottom + y;
    unsigned char *bits = effects->ebits + stride * effects->top;
    for (row = effects->top + y; bottom > row; ++row) {
        int column = x;
        for (int remaining = stride; remaining--; column += 8, ++bits) {
            if (column > g_mapWidth)
                continue;
            int tileX;
            unsigned char mask;
            if (column < 0) {
                int skip = -column;
                if (skip >= 8)
                    continue;
                mask = *bits >> skip;
                tileX = 0;
            } else {
                mask = *bits;
                tileX = column;
            }
            MapElement *tile = Line_MapElementAt(tileX, row, retail_source_path_001d8134, 2896);
            if (reinterpret_cast<unsigned char *>(tile)[11] & mask)
                return 0;
            while (mask && tileX < g_mapWidth) {
                if ((mask & 1) && (tile->words[6] & 31) != terrain)
                    return 0;
                mask >>= 1;
                ++tileX;
                ++tile;
            }
        }
    }
    ++x;
    ++y;
    int right = bt->width + x;
    bottom = bt->height + y;
    if (bottom > g_mapHeight)
        bottom = g_mapHeight;
    if (!bt->effects)
        Game_Assert(2927, retail_source_path_001d8164, conditionEffects);
    int ix, iy;
    EffectCell *effpos = bt->effects->cells;
    if (!effpos)
        Game_Assert(2929, retail_source_path_001d8190, conditionEffpos);
    for (iy = y; bottom > iy; ++iy) {
        for (ix = x; right > ix; ++ix, ++effpos) {
            if (effpos->kind != 31) {
                if (Unit_AtTile(1, ix, iy))
                    return 0;
                SquadMember *unit = Unit_AtTile(1, ix, iy);
                if (unit && (unit->flags & 8))
                    return 0;
            }
        }
    }
    return 1;
}
