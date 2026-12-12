#include "genllist_types.h"

// Reconstruction of retail routine at RVA 0x8cb10..0x8cb6b (91 bytes),
// sub_8cb10, belonging to D:\Dev\Projects\DarkReign\Vortex.c.
//
// Iterates g_vortexList and renders each active temporal-rift vortex via
// Vortex_DrawSingle (RVA 0x8cef0), passing the vortex and its spinRate.

struct Vortex {
    void *owner;        // +0x00
    int posX;           // +0x04: world pixel X
    int posY;           // +0x08: world pixel Y
    int life;           // +0x0c: remaining ticks
    float spinRate;     // +0x10: per-frame angular increment
    float maxScale;     // +0x14: peak vortex scale
    float angle;        // +0x18: current rotation angle (updated by Vortex_DrawSingle)
    float scale;        // +0x1c: current vortex scale
};

extern "C" {
// Bound callees (config/bindings.json):
extern void __fastcall provisional_sub_6ac30(GenList *gll);       // RVA 0x6ac30
extern void *__fastcall GLL_GetCurrentReference(GenList *gll);   // RVA 0x6ab30
extern void __fastcall provisional_sub_6ae90(GenList *gll);          // RVA 0x6ae90

// Bound retail data (config/bindings.json):
extern GenList *g_vortexList;                               // RVA 0x318a50 (.data)

// Unbound callee (proposed binding):
extern void __fastcall Vortex_DrawSingle(Vortex *vortex, float spinRate); // RVA 0x8cef0

void __fastcall Vortex_Draw(void)
{
    Vortex *vortex;

    provisional_sub_6ac30(g_vortexList);
    while (!GLL_OffRight(g_vortexList)) {
        vortex = (Vortex *)GLL_GetCurrentReference(g_vortexList);
        Vortex_DrawSingle(vortex, vortex->spinRate);
        provisional_sub_6ae90(g_vortexList);
    }
}
}
