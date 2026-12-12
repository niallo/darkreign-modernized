// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x16260, 0x16337) (215 bytes).
// Queue hint: @provisional_sub_16260@0 (legacy binding to rename -> @Effects_Shutdown@0).
// Semantic name: Effects_Shutdown (D:\Dev\Projects\DarkReign\Effects.c, paired with
// Effects_Init at 0x15ff0; called during shutdown at RVA 0xe679).
// Resets g_effectsCount, drains and destroys g_overlayEffectList (freeing each
// OverlayEffect's name, pairs buffer, and record), and drains and destroys
// g_buildEffectList (freeing each BuildEffect's bits buffer and record).

#include "genllist_types.h"
#include "region_effects.h"

struct OverlayEffect {
    char *name;
    short width;
    short height;
    unsigned char *pairs;
};

struct BuildEffect {
    unsigned char *bits;
    int firstX;
    int firstY;
    int minX;
    int minY;
    int maxX;
    int maxY;
    int width;
    int height;
};

extern "C" {
extern GenList *g_overlayEffectList;
extern GenList *g_buildEffectList;

void __fastcall provisional_sub_6ac30(GenList *gll);
void *__fastcall provisional_sub_6a7a0(GenList *gll);
void __fastcall GLL_Destroy(GenList *gll, void (__fastcall *destroy)(void *));
void __fastcall Game_FreeSlot(void *slot);

void __fastcall Effects_Shutdown()
{
    g_effectsCount = 0;

    if (g_overlayEffectList != 0) {
        provisional_sub_6ac30(g_overlayEffectList);
        while (!GLL_Empty(g_overlayEffectList)) {
            OverlayEffect *effect = (OverlayEffect *)provisional_sub_6a7a0(g_overlayEffectList);
            Game_FreeSlot(&effect->name);
            Game_FreeSlot(&effect->pairs);
            Game_FreeSlot(&effect);
        }
        GLL_Destroy(g_overlayEffectList, 0);
        g_overlayEffectList = 0;
    }

    if (g_buildEffectList != 0) {
        provisional_sub_6ac30(g_buildEffectList);
        while (!GLL_Empty(g_buildEffectList)) {
            BuildEffect *effect = (BuildEffect *)provisional_sub_6a7a0(g_buildEffectList);
            Game_FreeSlot(&effect->bits);
            Game_FreeSlot(&effect);
        }
        GLL_Destroy(g_buildEffectList, 0);
        g_buildEffectList = 0;
    }
}
}
