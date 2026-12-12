#include "dr_types.h"
#include "region_effects.h"

extern "C" {
extern int g_effectsCount;
EffectRecord g_effects[16] = {};
}

#include "game_error.h"
#include "game_report.h"
#include "genllist_types.h"
#include <string.h>

struct OverlayEffect {
    char *name;
    short width, height;
    unsigned char *pairs;
};

extern "C" {
GenList *g_overlayEffectList;
GenList *__fastcall GLL_Create();
void __fastcall provisional_sub_6ac30(GenList *);
OverlayEffect *__fastcall GLL_GetCurrentReference(GenList *);
void __fastcall provisional_sub_6ae90(GenList *);
void __fastcall provisional_sub_6ad60(GenList *);
int __fastcall GLL_Insert(GenList *, dr_iptr);
void *__fastcall Game_Allocate(unsigned);
void __fastcall Game_FreeSlot(void *);
char *__fastcall Game_DuplicateString(const char *);

extern const char retail_source_path_001c9124[] = "D:\\Dev\\Projects\\DarkReign\\Effects.c";
extern const char retail_source_path_001c9168[] = "D:\\Dev\\Projects\\DarkReign\\Effects.c";
extern const char overlayRedefined[] = "Redefining overlay effect [%s]";
extern const char overlayAllocation[] = "ovleffect";
}

static inline OverlayEffect *createEffect(const char *name, int width, int height, unsigned char *pairs)
{
    OverlayEffect *effect = static_cast<OverlayEffect *>(Game_Allocate(sizeof(OverlayEffect)));
    if (!effect) {
        g_errorFile = retail_source_path_001c9168;
        g_errorLine = 275;
        Game_Error(3, overlayAllocation);
    }
    effect->name = Game_DuplicateString(name);
    effect->width = width;
    effect->height = height;
    effect->pairs = pairs;
    provisional_sub_6ad60(g_overlayEffectList);
    GLL_Insert(g_overlayEffectList, reinterpret_cast<dr_iptr>(effect));
    return effect;
}

extern "C" OverlayEffect *__fastcall provisional_sub_163b0(const char *name, int width,
                                                            int height, unsigned char *pairs)
{
    OverlayEffect *effect;
    int found = 0;
    if (!g_overlayEffectList) {
        g_overlayEffectList = GLL_Create();
    } else {
        provisional_sub_6ac30(g_overlayEffectList);
        while (!(g_overlayEffectList->pos > g_overlayEffectList->count || !g_overlayEffectList->count)) {
            effect = GLL_GetCurrentReference(g_overlayEffectList);
            if (!_stricmp(effect->name, name)) {
                found = 1;
                break;
            }
            provisional_sub_6ae90(g_overlayEffectList);
        }
    }
    if (found) {
        g_reportFile = retail_source_path_001c9124;
        g_reportLine = 262;
        Game_Report(4, overlayRedefined, name);
        Game_FreeSlot(&effect->pairs);
        effect->width = width;
        effect->height = height;
        effect->pairs = pairs;
    } else {
        effect = createEffect(name, width, height, pairs);
    }
    return effect;
}

// GOG 2.1.0.46 decoded RVA 0x16510. Original name unknown.
// Callers pass a name in ECX and use EAX as a record pointer (or null).
extern "C" OverlayEffect *__fastcall provisional_overlay_lookup_at_16510(const char *name)
{
    OverlayEffect *effect;
    if (!g_overlayEffectList)
        return 0;
    provisional_sub_6ac30(g_overlayEffectList);
    while (!GLL_OffRight(g_overlayEffectList)) {
        effect = GLL_GetCurrentReference(g_overlayEffectList);
        if (!_stricmp(effect->name, name))
            return effect;
        provisional_sub_6ae90(g_overlayEffectList);
    }
    return 0;
}
