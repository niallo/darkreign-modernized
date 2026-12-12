// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA [0x76450, 0x76686) (566 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c (lines 697, 709, 737, 748).
// Provisional queue symbol: provisional_sub_76450 (@provisional_76450@12).
// Semantic name: Ovl_ApplyOverlayEffect.

#include "game_error.h"
#include "map_element.h"
#include "retail_strings.h"

struct OverlayEffect {
    char *name;
    short width;
    short height;
    signed char *pairs;
};

union CornerCode {
    unsigned value;
    struct {
        unsigned topLeft : 4;
        unsigned topRight : 4;
        unsigned bottomRight : 4;
        unsigned bottomLeft : 4;
    } bits;
};

struct TileHeightBits {
    unsigned short height : 5;
};

extern "C" {
int __fastcall Map_IsInteriorTile(int x, int y);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
OverlayEffect *__fastcall provisional_overlay_lookup_at_16510(const char *name);
void __fastcall Map_SetTileEffect(int x, int y, int terrainType);
CornerCode __fastcall provisional_sub_3cbf0(int x, int y);
void __fastcall Build_ClearTeamPlacementCache(void);
extern unsigned char g_suppressDisplayState;

// Retail .data strings in Ovl.c (each call site references a distinct copy in retail):
extern const char g_ovlApplyEffectSourcePathLine697[]; // RVA 0x1e83dc
extern const char g_ovlApplyEffectSourcePathLine709[]; // RVA 0x1e83fc
extern const char g_ovlApplyEffectSourcePathLine737[]; // RVA 0x1e841c
extern const char g_ovlApplyEffectSourcePathLine748[]; // RVA 0x1e843c
extern const char g_ovlNoOverlayEffectsFormat[];       // RVA 0x1e845c
}

extern "C" int __fastcall Ovl_ApplyOverlayEffect(const char *name, int tileX, int tileY)
{
    int originalHeight;
    int maxHeight = 0;

    if (Map_IsInteriorTile(tileX, tileY)) {
        originalHeight = Line_MapElementAt(
            tileX,
            tileY,
            DR_STR(g_ovlApplyEffectSourcePathLine697, "D:\\Dev\\Projects\\DarkReign\\Ovl.c"),
            697)->words[6] & 0x1f;
    } else {
        originalHeight = 0;
    }

    OverlayEffect *effect = provisional_overlay_lookup_at_16510(name);
    if (effect) {
        signed char *pairPtr = effect->pairs;
        for (int dy = 0; dy < effect->height; ++dy) {
            int curY = tileY + dy;
            for (int dx = 0; dx < effect->width; ++dx) {
                int curX = tileX + dx;
                if (Map_IsInteriorTile(curX, curY)) {
                    MapElement *tile = Line_MapElementAt(
                        curX,
                        curY,
                        DR_STR(g_ovlApplyEffectSourcePathLine709, "D:\\Dev\\Projects\\DarkReign\\Ovl.c"),
                        709);
                    int terrainType = *pairPtr++;
                    signed char heightDelta = *pairPtr++;
                    if (heightDelta != 0) {
                        originalHeight = tile->words[6] & 0x1f;
                    }
                    int newHeight = (tile->words[6] & 0x1f) + heightDelta;
                    if (newHeight <= 0) {
                        newHeight = 0;
                    }
                    if (newHeight >= 16) {
                        newHeight = 16;
                    }
                    if (!g_suppressDisplayState) {
                        ((TileHeightBits *)&tile->words[6])->height = (unsigned short)newHeight;
                    }
                    if (terrainType != 31) {
                        Map_SetTileEffect(curX, curY, terrainType);
                        if (maxHeight <= newHeight) {
                            maxHeight = newHeight;
                        }
                    }
                }
            }
        }

        if (!g_suppressDisplayState) {
            for (int dy = 0; dy < effect->height; ++dy) {
                int curY = tileY + dy;
                for (int dx = 0; dx < effect->width; ++dx) {
                    int curX = tileX + dx;
                    if (Map_IsInteriorTile(curX, curY)) {
                        MapElement *tile = Line_MapElementAt(
                            curX,
                            curY,
                            DR_STR(g_ovlApplyEffectSourcePathLine737, "D:\\Dev\\Projects\\DarkReign\\Ovl.c"),
                            737);
                        CornerCode code = provisional_sub_3cbf0(curX, curY);
                        if (!code.bits.topLeft || !code.bits.topRight ||
                            !code.bits.bottomRight || !code.bits.bottomLeft) {
                            ((TileHeightBits *)&tile->words[6])->height = (unsigned short)maxHeight;
                        }
                    }
                }
            }
        }
    } else {
        g_errorFile = DR_STR(g_ovlApplyEffectSourcePathLine748, "D:\\Dev\\Projects\\DarkReign\\Ovl.c");
        g_errorLine = 748;
        Game_Error(4, DR_STR(g_ovlNoOverlayEffectsFormat, "No overlay effects entry for [%s]"), name);
    }

    Build_ClearTeamPlacementCache();
    return originalHeight;
}
