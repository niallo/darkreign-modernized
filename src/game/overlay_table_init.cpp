// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x15ff0, 0x160a4) (180 bytes).
// Queue hint: @provisional_sub_15ff0@0.
// Semantic name: Effects_Init (first function of D:\Dev\Projects\DarkReign\Effects.c,
// called once during startup from Tactics_InitCommonSystems at RVA 0xe50e).
// Initializes global effect counters/lists, the 18x8 effect pair table, and the
// 16x256 height-difference / speed path-cost lookup table.

#include "genllist_types.h"
#include "region_effects.h"

struct EffectEntry {
    short result;
    unsigned short output;
};

extern "C" {
extern GenList *g_overlayEffectList;
extern GenList *g_buildEffectList;
extern EffectEntry provisional_effect_pairs[18][8];
extern float pathCostByClass[16][256];

void __fastcall Effects_Init()
{
    int row;
    int col;
    int heightDiff;
    int speed;
    float heightScale;

    g_effectsCount = 0;
    g_overlayEffectList = 0;
    g_buildEffectList = 0;

    for (row = 0; row < 18; row++) {
        for (col = 0; col < 8; col++) {
            provisional_effect_pairs[row][col].result = -1;
            provisional_effect_pairs[row][col].output = 0;
        }
    }

    for (heightDiff = 0; heightDiff < 16; heightDiff++) {
        pathCostByClass[heightDiff][0] = 1000000000.0f;
        heightScale = 17.0f / (float)(17 - heightDiff);
        for (speed = 1; speed < 256; speed++) {
            pathCostByClass[heightDiff][speed] = (heightScale / ((float)speed * 0.01f)) * 64.0f;
        }
    }
}
}
