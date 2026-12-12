// LP64 override for src/ovl_create_crater.cpp (Ovl_CreateCrater).
// Uses g_overlayCraterBySize (real crater table), canonical LP64 Overlay layout
// (+32B before typeIndex/tileX/tileY), and 64-bit Sprite* for Ovl_CreateAtPixels.
#include "overlay_type.h"
#include "game_error.h"
#include "retail_strings.h"

struct SortDisplayElement;
struct Sprite;

struct Overlay {
    unsigned partId;
    SortDisplayElement *display;
    SortDisplayElement *secondaryDisplay;
    unsigned animationState[16];
    unsigned char _dr_lp64_align_76_0[32];
    int typeIndex;
    int palette;
    int tileX;
    int tileY;
};

struct OverlayEffect {
    char *name;
    short width;
    short height;
    signed char *pairs;
};

extern "C" {
extern OverlayType *g_overlayCraterBySize[150];
extern OverlayType g_overlayTypes[];
extern const char g_ovlCraterSourcePath[];
extern const char g_ovlCraterMissingFormat[];
extern const char g_ovlCraterEffectsSourcePath[];
extern const char g_ovlCraterEffectsMissingFormat[];
unsigned __fastcall Part_AllocateId();
Overlay *__fastcall Ovl_CreateAtPixels(int typeIndex, unsigned id, int palette,
    unsigned level, Sprite *image, unsigned first, unsigned second,
    int pixelX, int pixelY);
OverlayEffect *__fastcall provisional_overlay_lookup_at_16510(const char *key);
int __fastcall Ovl_ApplyEffects(const char *key, int x, int y);
}

extern "C" int __fastcall Ovl_CreateCrater(int tileX, int tileY, int size) {
    if (size < 0 || size >= 150) return 0;
    OverlayType *type = g_overlayCraterBySize[size];
    if (!type) {
        g_errorFile = DR_STR(g_ovlCraterSourcePath, "D:\\Dev\\Projects\\DarkReign\\Ovl.c");
        g_errorLine = 1004;
        Game_Error(4, DR_STR(g_ovlCraterMissingFormat, "No crater defined for size [%d]"), size);
    }
    unsigned second = type->unknown168[1];
    unsigned first = type->unknown168[0];
    Sprite *image = reinterpret_cast<Sprite *>(type->unknown154[2]);
    unsigned level = type->unknown168[2];
    unsigned id = Part_AllocateId();
    Overlay *overlay = Ovl_CreateAtPixels(type->index, id, -1, level, image,
        first, second, tileX * 24, tileY * 24);
    OverlayEffect *effect = provisional_overlay_lookup_at_16510(
        reinterpret_cast<const char *>(&g_overlayTypes[overlay->typeIndex]));
    if (!effect) {
        g_errorFile = DR_STR(g_ovlCraterEffectsSourcePath, "D:\\Dev\\Projects\\DarkReign\\Ovl.c");
        g_errorLine = 1049;
        Game_Error(4, DR_STR(g_ovlCraterEffectsMissingFormat, "No effects for %s"),
            reinterpret_cast<const char *>(&g_overlayTypes[overlay->typeIndex]));
    }
    int x = overlay->tileX - (short)(effect->width / 2);
    int y = overlay->tileY - (short)(effect->height / 2);
    Ovl_ApplyEffects(reinterpret_cast<const char *>(type), x, y);
    return 1;
}
