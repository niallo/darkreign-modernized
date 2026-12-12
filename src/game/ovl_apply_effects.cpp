// Independent reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0x76690..0x768e2 (594 bytes).
// Provisional queue symbol: provisional_sub_76690 (Ovl.c routine at 0x76690).
// Semantic name: Ovl_ApplyEffects (@Ovl_ApplyEffects@12).
// Original function name and complete MapElement/OverlayEffect field names remain provisional.

#include "game_error.h"
#include "map_element.h"
#include "retail_strings.h"

struct OverlayEffect {
    char *name;
    short width;
    short height;
    signed char *pairs;
};

union MapTileFlags {
    unsigned short value;
    struct {
        unsigned short level : 5;
        unsigned short effect : 5;
        unsigned short height : 5;
        unsigned short unused : 1;
    } bits;
};

union CornerCode {
    unsigned value;
    struct {
        unsigned topLeft : 4;
        unsigned topRight : 4;
        unsigned bottomRight : 4;
        unsigned bottomLeft : 4;
        unsigned mode : 2;
        unsigned first : 3;
        unsigned second : 3;
    } bits;
};

extern "C" {
extern unsigned char g_suppressDisplayState;
extern const char retail_source_path_001e8480[];
extern const char retail_source_path_001e84a0[];
extern const char retail_source_path_001e84c0[];
extern const char retail_source_path_001e84e0[];
extern const char g_ovlMissingEffectsFormat[];

int __fastcall Map_IsInteriorTile(int x, int y);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
OverlayEffect *__fastcall provisional_overlay_lookup_at_16510(const char *name);
void __fastcall Map_SetTileEffect(int x, int y, int effect);
CornerCode __fastcall provisional_sub_3cbf0(int x, int y);
void __fastcall Build_ClearTeamPlacementCache();
}

static inline MapTileFlags &tileFlags(MapElement *tile) {
    return reinterpret_cast<MapTileFlags &>(tile->words[6]);
}

extern "C" int __fastcall Ovl_ApplyEffects(const char *name, int baseX, int baseY) {
    int maxAppliedLevel = -1;
    int resultLevel;
    int row, col;

    if (Map_IsInteriorTile(baseX, baseY)) {
        MapElement *originTile = Line_MapElementAt(
            baseX, baseY, DR_STR(retail_source_path_001e8480, "D:\\Dev\\Projects\\DarkReign\\Ovl.c"), 765);
        resultLevel = tileFlags(originTile).bits.level;
    } else {
        resultLevel = 0;
    }

    OverlayEffect *effect = provisional_overlay_lookup_at_16510(name);
    if (effect) {
        signed char *cursor = effect->pairs;
        for (row = 0; row < effect->height; ++row) {
            int tileY = baseY + row;
            for (col = 0; col < effect->width; ++col) {
                int tileX = baseX + col;
                if (Map_IsInteriorTile(tileX, tileY)) {
                    MapElement *tile = Line_MapElementAt(
                        tileX, tileY,
                        DR_STR(retail_source_path_001e84a0, "D:\\Dev\\Projects\\DarkReign\\Ovl.c"), 776);
                    int effectType = *cursor++;
                    signed char levelDelta = *cursor++;
                    if (levelDelta != 0) {
                        resultLevel = tileFlags(tile).bits.level;
                    }
                    int newLevel = tileFlags(tile).bits.level + levelDelta;
                    if (newLevel <= 0) {
                        newLevel = 0;
                    }
                    if (newLevel >= 16) {
                        newLevel = 16;
                    }
                    if (!g_suppressDisplayState) {
                        tileFlags(tile).bits.level = newLevel;
                    }
                    if (effectType != 31 && tileFlags(tile).bits.effect == 31) {
                        Map_SetTileEffect(tileX, tileY, effectType);
                        if (newLevel >= maxAppliedLevel) {
                            maxAppliedLevel = newLevel;
                        }
                    }
                }
            }
        }

        if (maxAppliedLevel != -1 && !g_suppressDisplayState) {
            for (row = 0; row < effect->height; ++row) {
                int tileY = baseY + row;
                for (col = 0; col < effect->width; ++col) {
                    int tileX = baseX + col;
                    if (Map_IsInteriorTile(tileX, tileY)) {
                        MapElement *tile = Line_MapElementAt(
                            tileX, tileY,
                            DR_STR(retail_source_path_001e84c0, "D:\\Dev\\Projects\\DarkReign\\Ovl.c"), 804);
                        CornerCode corners = provisional_sub_3cbf0(tileX, tileY);
                        if (!corners.bits.topLeft || !corners.bits.topRight ||
                            !corners.bits.bottomRight || !corners.bits.bottomLeft) {
                            tileFlags(tile).bits.level = maxAppliedLevel;
                        }
                    }
                }
            }
        }
    } else {
        g_errorFile = DR_STR(retail_source_path_001e84e0, "D:\\Dev\\Projects\\DarkReign\\Ovl.c");
        g_errorLine = 816;
        Game_Error(4, DR_STR(g_ovlMissingEffectsFormat, "No overlay effects entry for [%s]"), name);
    }

    Build_ClearTeamPlacementCache();
    return resultLevel;
}
