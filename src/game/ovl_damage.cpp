// GOG 2.1.0.46 DKREIGN.EXE RVA [0x76aa0, 0x76e47) (935 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Ovl.c.
// Queue provenance: @helper_76aa0@8 / @provisional_076aa0@8.
// Semantic name: Ovl_Damage (@Ovl_Damage@8).

#include "game_error.h"
#include "overlay.h"
#include "retail_strings.h"

struct ExplosionId;
struct ExplosionType;
struct Sprite;
struct UnitPart;

struct HealthExplosion {
    int threshold;
    HealthExplosion *next;
    ExplosionType *explosionType;
};

struct OverlayEffect {
    char *name;
    short width;
    short height;
    signed char *pairs;
};

extern "C" {
OverlayType *g_ovlCraterDefinitions[150] = {};     // RVA 0x32735c
extern const char g_ovlCraterSourcePath[];           // RVA 0x1e8588
extern const char g_ovlCraterMissingFormat[];        // RVA 0x1e85a8
extern const char g_ovlCraterEffectsSourcePath[];    // RVA 0x1e85c8
extern const char g_ovlCraterEffectsMissingFormat[]; // RVA 0x1e85e8
extern const char ovl_condition_71[];                // RVA 0x1e815c
extern const char ovl_file_71[];                     // RVA 0x1e8164
extern const char ovl_condition_72[];                // RVA 0x1e8184
extern const char ovl_file_72[];                     // RVA 0x1e8190

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Game_FreeSlot(void *slot);
unsigned __fastcall Part_AllocateId(void);
Overlay *__fastcall Ovl_CreateAtPixels(int typeIndex, unsigned id, int palette,
    unsigned level, unsigned image, unsigned first, unsigned second,
    int pixelX, int pixelY);
OverlayEffect *__fastcall provisional_overlay_lookup_at_16510(const char *key);
int __fastcall Ovl_ApplyEffects(const char *key, int x, int y);
void __fastcall Ovl_RemoveOverlayEffect(const char *key, int x, int y);
void __fastcall SortDisplay_RemoveAndFree(SortDisplayElement *element);
Sprite *__fastcall SortDisplay_GetSprite(SortDisplayElement *element);
void __fastcall SortDisplay_GetPosition(SortDisplayElement *element, int *x, int *y);
int __fastcall SortDisplay_GetFrame(SortDisplayElement *element);
int __fastcall ExplosionId_Validate(ExplosionId *ref);
void __fastcall Explosion_RequestStop(ExplosionId *ref);
int __fastcall Explosion_Create(ExplosionId *ref, ExplosionType *type,
    UnitPart *part, int palette, int frame, int dir, int x, int y, Sprite *sprite);
HealthExplosion *__fastcall HealthExplosions_FirstCrossed(
    int oldPct, int newPct, HealthExplosion *listHead);
HealthExplosion *__fastcall HealthExplosions_NextCrossed(
    int oldPct, int newPct, HealthExplosion *current);
}

static inline void Ovl_CreateCraterInline(int tileX, int tileY, int size) {
    if (size < 0 || size >= 150) {
        return;
    }
    OverlayType *type = g_ovlCraterDefinitions[size];
    if (!type) {
        g_errorFile = DR_STR(g_ovlCraterSourcePath, "D:\\Dev\\Projects\\DarkReign\\Ovl.c");
        g_errorLine = 1004;
        Game_Error(4, DR_STR(g_ovlCraterMissingFormat, "No crater defined for size [%d]"), size);
    }
    unsigned second = type->unknown168[1];
    unsigned first = type->unknown168[0];
    unsigned image = type->unknown154[2];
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
}

static inline void Ovl_DeleteInline(Overlay *overlay) {
    if (!overlay) {
        DR_ASSERT_AT(71, ovl_file_71, ovl_condition_71, "overlay");
    }
    if (!statsEntryHead) {
        DR_ASSERT_AT(72, ovl_file_72, ovl_condition_72, "overlays");
    }
    Mapgrid_UnlinkOverlay(overlay);
    if (overlay->typeIndex >= 0) {
        --g_overlayTypes[overlay->typeIndex].liveCount;
    }
    SortDisplay_RemoveAndFree(overlay->display);
    if (overlay->secondaryDisplay) {
        SortDisplay_RemoveAndFree(overlay->secondaryDisplay);
    }
    if (overlay->next) {
        overlay->next->previous = overlay->previous;
    }
    if (overlay->previous) {
        overlay->previous->next = overlay->next;
    } else {
        statsEntryHead = statsEntryHead->next;
    }
    Game_FreeSlot(&overlay);
}

static inline void Ovl_RemoveInline(Overlay *overlay) {
    if (overlay->hiddenByFog) {
        overlay->markedForRemoval = 1;
        return;
    }
    Ovl_DeleteInline(overlay);
}

static inline int Ovl_HealthPercent(int hitPoints, int maxHitPoints) {
    if (!maxHitPoints) {
        return 0;
    }
    return (hitPoints * 100) / maxHitPoints;
}

extern "C" void __fastcall Ovl_Damage(Overlay *overlay, int damage) {
    if (overlay->typeIndex < 0) {
        return;
    }
    if (g_overlayTypes[overlay->typeIndex].unknown168[3] == 0) {
        return;
    }

    OverlayType *type = &g_overlayTypes[overlay->typeIndex];
    int maxHp = (int)type->unknown168[3];
    int oldPct = Ovl_HealthPercent((int)overlay->typeData, maxHp);
    overlay->typeData = (unsigned)((int)overlay->typeData - damage);
    int newPct = Ovl_HealthPercent((int)overlay->typeData, maxHp);

    HealthExplosion *he = HealthExplosions_FirstCrossed(oldPct, newPct, type->explosions);
    while (he) {
        SortDisplayElement *disp = overlay->display;
        if (ExplosionId_Validate(reinterpret_cast<ExplosionId *>(&overlay->runtimeStateA))) {
            Explosion_RequestStop(reinterpret_cast<ExplosionId *>(&overlay->runtimeStateA));
        }
        int x, y;
        SortDisplay_GetPosition(disp, &x, &y);
        int frame = SortDisplay_GetFrame(disp);
        Sprite *sprite = SortDisplay_GetSprite(disp);
        Explosion_Create(reinterpret_cast<ExplosionId *>(&overlay->runtimeStateA),
            he->explosionType, 0, 0, frame, 0, x, y, sprite);
        he = HealthExplosions_NextCrossed(oldPct, newPct, he);
    }

    if ((int)overlay->typeData > 0) {
        return;
    }

    OverlayType *deadType = &g_overlayTypes[overlay->typeIndex];
    unsigned craterBits = deadType->flags & 0x7f8;
    if (craterBits != 0) {
        int tileY = overlay->tileY;
        int tileX = overlay->tileX;
        Ovl_CreateCraterInline(tileX, tileY, (int)(craterBits >> 3));
    }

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
    Ovl_RemoveOverlayEffect(reinterpret_cast<const char *>(deadType), x, y);

    Ovl_RemoveInline(overlay);
}
