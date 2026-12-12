#include "dr_types.h"
// Clean-room reconstruction for GOG 2.1.0.46 DKREIGN.EXE
// Decoded SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Target span: [0xc93d0, 0xc972e) (862 bytes)
// Queue provenance: @provisional_0c93d0@8
// Semantic symbol: Build_SetHealth (@Build_SetHealth@8)
// Source unit: Build.c (Game_Assert at lines 1146, 4299, and 4277)
//
// Updates a building's health, clamps it to [0, maxHealth], stops any active
// health explosion if health rose above the last trigger health, fires any
// health-threshold explosions crossed between the previous and new health
// percentages, updates the building's overlay damage/state settings (and
// animation when the primary overlay transitions to setting 2), and when
// health reaches <= 0 creates any configured crater, plays the positional
// destruction sound, unloads or destroys garrisoned units, cancels building
// orders, plays the local player's building-destroyed message, and destroys
// the building instance.

#include <stddef.h>

#include "building_full.h"
#include "explosion.h"
#include "retail_strings.h"
#include "sortdisp.h"
#include "unit.h"
#include "unitlist.h"
#include "unitlist_layout.h"

struct HealthExplosion {
    int threshold;
    unsigned flags;
    ExplosionType *effect;
    HealthExplosion *next;
};

struct Overlay {
    unsigned unknown00;
    SortDisplayElement *display;
};

struct SoundRequest {
    int opaqueRequestTag;
    int volume;
    int opaquePlaybackFlags;
    void *effect;
};

struct UnitListIterator {
    unsigned char raw[0x40];
};

extern "C" {

// Retail .data assert strings in Build.c (lines 1146, 4299, 4277).
extern const char g_buildSetHealthAssertCond[];     // RVA 0x1fade4: "b"
extern const char g_buildSetHealthAssertFile[];     // RVA 0x1fade8: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildUnloadAllAssertCond[];     // RVA 0x1fb560: "bhold"
extern const char g_buildUnloadAllAssertFile[];     // RVA 0x1fb568: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildDestroyAllAssertCond[];    // RVA 0x1fb534: "bhold"
extern const char g_buildDestroyAllAssertFile[];    // RVA 0x1fb53c: "D:\\Dev\\Projects\\DarkReign\\Build.c"

// Retail .data globals.
extern unsigned char g_buildingStateCanInteract[20][14]; // RVA 0x317940 (row 4 at 0x317978)
extern void *g_msgBuildDestroyed;                        // RVA 0x3182fc ("MSG_BUILDDESTROYED")
extern int g_viewTeam;                                   // RVA 0x34d664
extern int g_healthLevelLow;                             // RVA 0x34f298
extern int g_healthLevelMedium;                          // RVA 0x34f29c

void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall ExplosionId_Validate(ExplosionId *ref);
void __fastcall Explosion_RequestStop(ExplosionId *ref);
int __fastcall Explosion_Create(
    ExplosionId *ref,
    ExplosionType *type,
    void *part,
    int palette,
    int frame,
    int direction,
    int x,
    int y,
    Sprite *sprite);
HealthExplosion *__fastcall HealthExplosions_FirstCrossed(
    int previous,
    int current,
    HealthExplosion *head);
HealthExplosion *__fastcall HealthExplosions_NextCrossed(
    int previous,
    int current,
    HealthExplosion *node);
void __fastcall SortDisplay_GetPosition(SortDisplayElement *element, int *x, int *y);
int __fastcall SortDisplay_GetFrame(SortDisplayElement *element);
int __fastcall SortDisplay_GetDirection(SortDisplayElement *element);
Sprite *__fastcall SortDisplay_GetSprite(SortDisplayElement *element);
void __fastcall Ovl_SetSetting(Overlay *overlay, int setting);
int __fastcall provisional_Ovl_c_routine_at_0x75580(Overlay *overlay);
int __fastcall Build_UpdateAnimation(Building *b, int animType, int mode);
int __fastcall Ovl_CreateCrater(int tileX, int tileY, int size);
int __fastcall IgiEvent_PlayPositionalSound(
    SoundRequest *request,
    int tileX,
    int tileY,
    int owner);
void __fastcall provisional_sub_6b7d0(UnitListIterator *iter, const UnitList *list);
SquadMember *__fastcall provisional_Iterate_06b7e0(UnitListIterator *iter);
int __fastcall Build_UnloadGarrisonUnit(Building *b, int unitId);
void __fastcall Unit_Destroy(SquadMember *u);
void __fastcall Build_CancelBuildingOrders(Building *b);
void __fastcall Effect_PlayAt(void *effect, int tileX, int tileY);
void __fastcall Build_RemoveInstance(Building *b, int notify);

void __fastcall Build_SetHealth(Building *b, int health)
{
    int maxHealth = b->type->maxHealth;
    int oldPercent = !maxHealth ? 0 : (b->health * 100) / maxHealth;

    if (!reinterpret_cast<unsigned long>(b)) {
        DR_ASSERT_FILE_AT(
            1146,
            g_buildSetHealthAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Build.c",
            g_buildSetHealthAssertCond,
            "b");
    }

    if (health > b->type->maxHealth) {
        health = b->type->maxHealth;
    }
    if (health < 0) {
        health = 0;
    }
    b->health = health;
    b->healthDirty = -1;

    int newPercent = !maxHealth ? 0 : (health * 100) / maxHealth;

    if (b->healthExplosionTriggerHealth < health) {
        if (ExplosionId_Validate(&b->healthExplosionId)) {
            Explosion_RequestStop(&b->healthExplosionId);
        }
    }

    HealthExplosion *he = HealthExplosions_FirstCrossed(
        oldPercent,
        newPercent,
        reinterpret_cast<HealthExplosion *>(b->type->healthExplosions));
    while (he) {
        int posX;
        int posY;
        SortDisplayElement *display = b->secondaryOverlay->display;
        SortDisplay_GetPosition(display, &posX, &posY);
        int frame = SortDisplay_GetFrame(display);
        int direction = SortDisplay_GetDirection(display);
        Sprite *sprite = SortDisplay_GetSprite(display);
        int team = b->team;

        if (ExplosionId_Validate(&b->healthExplosionId)) {
            Explosion_RequestStop(&b->healthExplosionId);
        }
        Explosion_Create(
            &b->healthExplosionId,
            he->effect,
            0,
            team,
            frame,
            direction,
            posX,
            posY,
            sprite);
        b->healthExplosionTriggerHealth = b->health;
        he = HealthExplosions_NextCrossed(oldPercent, newPercent, he);
    }

    int curHealth = b->health;
    int typeMaxHealth = b->type->maxHealth;
    int healthTier;
    if (typeMaxHealth <= 0 || (g_healthLevelMedium * typeMaxHealth) / 100 < curHealth) {
        healthTier = 0;
    } else if ((g_healthLevelLow * typeMaxHealth) / 100 >= curHealth) {
        healthTier = 2;
    } else {
        healthTier = 1;
    }

    int state = b->state;
    int setting;
    if (state == 2 || state == 12) {
        setting = 0;
    } else if (state == 7 || state == 13) {
        setting = 3;
    } else if (healthTier == 2) {
        setting = 2;
    } else {
        setting = (state != 3) ? 1 : 0;
    }

    Ovl_SetSetting(b->primaryOverlay, setting);
    Ovl_SetSetting(b->secondaryOverlay, setting);
    if (b->extraOverlay) {
        Ovl_SetSetting(b->extraOverlay, setting);
    }

    if (provisional_Ovl_c_routine_at_0x75580(b->primaryOverlay) == 2) {
        Build_UpdateAnimation(b, 2, 1);
    }

    if (b->health <= 0) {
        unsigned int craterSize = (b->type->flags >> 15) & 0xffu;
        if (craterSize) {
            Ovl_CreateCrater(
                b->tileX + b->type->width / 2,
                b->tileY + b->type->height / 2,
                static_cast<int>(craterSize));
        }

        IgiEvent_PlayPositionalSound(
            reinterpret_cast<SoundRequest *>(b->type->deathSfx),
            b->tileX + b->type->width / 2,
            b->tileY + b->type->height / 2,
            -1);

        if (!reinterpret_cast<unsigned long>(b)) {
            DR_ASSERT_FILE_AT(
                4299,
                g_buildUnloadAllAssertFile,
                "D:\\Dev\\Projects\\DarkReign\\Build.c",
                g_buildUnloadAllAssertCond,
                "bhold");
        }
        if (g_buildingStateCanInteract[4][b->state]) {
            UnitListIterator iter;
            provisional_sub_6b7d0(&iter, &b->unitList);
            SquadMember *u;
            while ((u = provisional_Iterate_06b7e0(&iter)) != 0) {
                Build_UnloadGarrisonUnit(b, u->id);
            }
        }

        if (UnitList_GetCount(&b->unitList)) {
            if (!reinterpret_cast<unsigned long>(b)) {
                DR_ASSERT_FILE_AT(
                    4277,
                    g_buildDestroyAllAssertFile,
                    "D:\\Dev\\Projects\\DarkReign\\Build.c",
                    g_buildDestroyAllAssertCond,
                    "bhold");
            }
            UnitListIterator iter;
            provisional_sub_6b7d0(&iter, &b->unitList);
            SquadMember *u;
            while ((u = provisional_Iterate_06b7e0(&iter)) != 0) {
                Unit_Destroy(u);
            }
        }

        Build_CancelBuildingOrders(b);
        if (b->team == g_viewTeam) {
            Effect_PlayAt(g_msgBuildDestroyed, b->tileX, b->tileY);
        }
        Build_RemoveInstance(b, 1);
    }
}

}  // extern "C"
