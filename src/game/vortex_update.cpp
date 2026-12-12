// LP64 override for src/vortex_update.cpp (Vortex_Update, RVA 0x8cb70).
// Fixes g_msgTemporalInstability / g_msgSfxTempRift to void * (64-bit handles).

#include "genllist_types.h"

struct VortexOwnerType {
    unsigned char pad00[0x64];
    float warmupTicks;
};

struct VortexOwner {
    unsigned char pad00[0x04];
    VortexOwnerType *type;
};

struct Vortex {
    VortexOwner *owner;
    int posX;
    int posY;
    int life;
    float spinRate;
    float maxScale;
    int animState;
    float scale;
};

extern "C" {
extern void __fastcall provisional_sub_6ac30(GenList *gll);
extern void *__fastcall GLL_GetCurrentReference(GenList *gll);
extern int __fastcall provisional_sub_6a7a0(GenList *gll);
extern void __fastcall provisional_sub_6ae90(GenList *gll);
extern void __fastcall Game_FreeSlot(void *slot);
extern void __fastcall Effect_PlayAt(void *effectId, int tileX, int tileY);

extern GenList *g_vortexList;
extern void *g_msgTemporalInstability;
extern void *g_msgSfxTempRift;
extern void __fastcall Vortex_ApplyDamage(Vortex *vortex);

extern const float g_vortexMinScale;
extern const float g_vortexBaseDuration;
extern const float g_vortexActiveStartTick;
extern const float g_vortexGrowthRate;
extern const float g_vortexDecayRate;

void __fastcall Vortex_Update(void) {
    Vortex *vortex;

    provisional_sub_6ac30(g_vortexList);
    while (!GLL_OffRight(g_vortexList)) {
        vortex = (Vortex *)GLL_GetCurrentReference(g_vortexList);

        if ((float)vortex->life == vortex->owner->type->warmupTicks + g_vortexBaseDuration) {
            Effect_PlayAt(g_msgTemporalInstability, vortex->posX / 24, vortex->posY / 24);
        } else if (vortex->life == 380) {
            Effect_PlayAt(g_msgSfxTempRift, vortex->posX / 24, vortex->posY / 24);
        }

        if (vortex->life > 380) {
            vortex->scale = 0.1f;
        } else if (vortex->life > 200) {
            float ramp = (g_vortexActiveStartTick - (float)vortex->life) * g_vortexGrowthRate + g_vortexMinScale;
            vortex->scale = (ramp < vortex->maxScale) ? ramp : vortex->maxScale;
        } else if (vortex->life > 50) {
            vortex->scale = vortex->maxScale;
        } else if (vortex->life > 0) {
            vortex->scale = (float)vortex->life * g_vortexDecayRate * vortex->maxScale;
        }

        if (vortex->life < 380) {
            Vortex_ApplyDamage(vortex);
        }

        vortex->life--;
        if (vortex->life == 0) {
            provisional_sub_6a7a0(g_vortexList);
            Game_FreeSlot(&vortex);
        } else {
            provisional_sub_6ae90(g_vortexList);
        }
    }
}
}
