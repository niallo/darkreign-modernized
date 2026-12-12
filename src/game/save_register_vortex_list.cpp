// GOG 2.1.0.46 DKREIGN.EXE RVA [0x84bc0, 0x84c85) (197 bytes).
// Queue hint symbol: @f_84bc0@0 (provisional_sub_84bc0).
// Semantic name: Save_RegisterVortexList (@Save_RegisterVortexList@0).
// Called from Save_RegisterGlobalState (RVA 0x8e390, call site 0x8e853) to
// register the global temporal-rift vortex list (g_vortexList, RVA 0x318a50):
// the static pointer slot, the VORTEXGLLHEADER (tag 0x3b, 20 bytes), each
// VORTEXGLLNODE (tag 0x3c, 12 bytes), and each VORTEX record (tag 0x3d, 32
// bytes) along with its owner Projectile pointer (tag 0x1a).

#include "genllist_types.h"
#include "projectile.h"
#include "save.h"

struct Vortex {
    Projectile *owner;  // +0x00 (save tag 0x1a: PROJECTILE)
    int posX;           // +0x04
    int posY;           // +0x08
    int life;           // +0x0c
    float spinRate;     // +0x10
    float maxScale;     // +0x14
    int animState;      // +0x18
    float scale;        // +0x1c
};

extern "C" {
GenList *g_vortexList = {};
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
}

static inline void registerGenListPointers(GenList *list, int nodeTag) {
    Save_RegisterPointer(&list->head, list->head, nodeTag);
    Save_RegisterPointer(&list->curr, list->curr, nodeTag);
    Save_RegisterPointer(&list->tail, list->tail, nodeTag);
}

extern "C" void __fastcall Save_RegisterVortexList(void) {
    Save_RegisterPointer(&g_vortexList, g_vortexList, 0x3b);
    Save_RegisterBlock(1, &g_vortexList, 0x01, sizeof(g_vortexList));

    registerGenListPointers(g_vortexList, 0x3c);
    Save_RegisterBlock(0, g_vortexList, 0x3b, sizeof(GenList));

    for (GenListNode *node = g_vortexList->head; node != 0; node = node->next) {
        Save_RegisterPointer(&node->next, node->next, 0x3c);
        Save_RegisterPointer(&node->prev, node->prev, 0x3c);
        Save_RegisterPointer(&node->data, reinterpret_cast<void *>(node->data), 0x3d);
        Save_RegisterBlock(0, node, 0x3c, sizeof(GenListNode));

        Vortex *vortex = reinterpret_cast<Vortex *>(node->data);
        Save_RegisterPointer(&vortex->owner, vortex->owner, 0x1a);
        Save_RegisterBlock(0, vortex, 0x3d, sizeof(Vortex));
    }
}
