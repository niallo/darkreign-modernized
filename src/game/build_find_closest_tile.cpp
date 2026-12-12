// Reconstruction of Build.c routine at RVA 0xcaf50..0xcb0d3 (387 bytes)
// Target: GOG 2.1.0.46 DKREIGN.EXE (provisional_sub_caf50)
// Profile: vc42-squad

#include "game_error.h"
#include "retail_strings.h"
#include <stdlib.h>

struct BuildingEffectCell {
    unsigned char effect;
    unsigned char flags;
};

struct BuildingEffectGrid {
    const char *spriteName;
    short width;
    short height;
    BuildingEffectCell *cells;
};

struct BuildingTypeView {
#ifdef DR_PORT_LP64
    unsigned char unknown00[16];
    BuildingEffectGrid *effects;
    char imageName[612 - 24];
#else
    unsigned char unknown00[8];
    BuildingEffectGrid *effects;
    char imageName[0x224 - 0x0c];
#endif
    unsigned lowFlags : 16;
    signed width : 4;
    signed height : 4;
    unsigned highFlags : 8;
};

struct BuildingInstance {
    BuildingTypeView *type;
#ifdef DR_PORT_LP64
    unsigned char unknown04[184 - 8];
#else
    unsigned char unknown04[0x70 - 4];
#endif
    int tileX;
    int tileY;
};

extern "C" {
int __fastcall Map_IsInteriorTile(int x, int y);

extern const char g_buildNoEffectsFile[];
extern const char g_buildNoEffectsFormat[];
extern const char g_buildEffectsSizeFile[];
extern const char g_buildEffectsSizeFormat[];
}

extern "C" void __fastcall Build_FindClosestTile(
    BuildingInstance *building,
    int targetX,
    int targetY,
    int *outX,
    int *outY,
    int requireSpecialEffect)
{
    BuildingTypeView *type = building->type;
    BuildingEffectGrid *effects = type->effects;

    *outX = building->tileX;
    *outY = building->tileY;

    if (!effects) {
        g_errorFile = DR_STR(g_buildNoEffectsFile, "D:\\Dev\\Projects\\DarkReign\\Build.c");
        g_errorLine = 4710;
        Game_Error(4, DR_STR(g_buildNoEffectsFormat, "No effects for %s"), type->imageName);
    }

    if (effects->width != type->width || effects->height != type->height) {
        g_errorFile = DR_STR(g_buildEffectsSizeFile, "D:\\Dev\\Projects\\DarkReign\\Build.c");
        g_errorLine = 4715;
        Game_Error(4, DR_STR(g_buildEffectsSizeFormat, "Incorrect effects size for %s"), type->imageName);
    }

    BuildingEffectCell *cell = effects->cells;
    int bestDistance = abs(*outY - targetY) + abs(*outX - targetX);

    int startX = building->tileX;
    int endX = startX + type->width;
    int y = building->tileY;
    int endY = y + type->height;

    for (; y < endY; ++y) {
        for (int x = startX; x < endX; ++x) {
            unsigned char effect = cell->effect;
            ++cell;

            if (Map_IsInteriorTile(x, y)) {
                if ((!requireSpecialEffect || effect == 3) && (requireSpecialEffect || effect != 31)) {
                    int distance = abs(y - targetY) + abs(x - targetX);
                    if (distance < bestDistance) {
                        bestDistance = distance;
                        *outX = x;
                        *outY = y;
                    }
                }
            }
        }
    }
}
