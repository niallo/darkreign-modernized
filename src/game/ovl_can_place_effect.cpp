// LP64 override for src/ovl_can_place_effect.cpp (Ovl_CanPlaceEffect, RVA 0x77350).
// On LP64, OverlayEffect::name is an 8-byte char* (not 4-byte int reserved0),
// so width, height, and cells sit at +8, +10, and +16.

#include "game_error.h"
#include "retail_strings.h"

struct OvlEffectCell {
    unsigned char type;
    unsigned char flags;
};

struct OvlEffectInfo {
    char *name;
    short width;
    short height;
    const OvlEffectCell *cells;
};

struct OvlMapElement {
    unsigned char data[12];
    unsigned short flags;
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern const char retail_source_path_001e8630[];
extern const char retail_source_path_001e8664[];
extern const char g_ovlNoEffectsFormat[];

OvlEffectInfo *__fastcall provisional_overlay_lookup_at_16510(const char *effectName);
OvlMapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
void *__fastcall Unit_AtTile(int level, int x, int y);
}

extern "C" int __fastcall Ovl_CanPlaceEffect(
    const char *effectName,
    int startX,
    int startY,
    unsigned char *outGrid,
    int ignoreTerrain
) {
    OvlEffectInfo *effect = provisional_overlay_lookup_at_16510(effectName);
    if (!effect) {
        g_errorFile = DR_STR(retail_source_path_001e8630, "D:\\Dev\\Projects\\DarkReign\\Ovl.c");
        g_errorLine = 1215;
        Game_Error(4, DR_STR(g_ovlNoEffectsFormat, "No effects for %s"), effectName);
    }

    int canPlace = 1;
    const OvlEffectCell *cellPtr = effect->cells;
    int outOfBounds = 0;

    for (int y = startY; y < startY + effect->height; ++y) {
        for (int x = startX; x < startX + effect->width; ++x) {
            if (!outGrid && !canPlace) {
                return 0;
            }

            unsigned char cellType = cellPtr->type;
            cellPtr++;

            unsigned char *outCell;
            if (outGrid) {
                outCell = outGrid + (y - startY) * effect->width + (x - startX);
            }

            if (!outOfBounds) {
                if (x <= 0 || y <= 0 || x >= g_mapWidth || y >= g_mapHeight) {
                    outOfBounds = 1;
                }
            }

            if (cellType == 0x1f) {
                if (outGrid) {
                    *outCell = 0;
                }
            } else if (outOfBounds) {
                if (outGrid) {
                    *outCell = 2;
                }
            } else if (!ignoreTerrain &&
                       (Line_MapElementAt(
                            x,
                            y,
                            DR_STR(retail_source_path_001e8664, "D:\\Dev\\Projects\\DarkReign\\Ovl.c"),
                            1278)->flags & 0x3e0) != 0x3e0) {
                canPlace = 0;
                if (outGrid) {
                    *outCell = 8;
                }
            } else if (Unit_AtTile(1, x, y)) {
                canPlace = 0;
                if (outGrid) {
                    *outCell = 6;
                }
            } else {
                if (outGrid) {
                    *outCell = 1;
                }
            }
        }
    }

    if (outOfBounds) {
        canPlace = 0;
    }

    return canPlace;
}
