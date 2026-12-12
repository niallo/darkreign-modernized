// GOG 2.1.0.46 DKREIGN.EXE RVA [0x34cb0, 0x34cd6) (38 bytes).
// Queue provenance: sub_34cb0; retail binding @Slist_Destroy@4.
#include "genllist_types.h"

struct Slist {
    GenList *items; // +0x00
};

extern "C" {
void __fastcall Slist_Clear(Slist *list);                                      // RVA 0x34f60
void __fastcall GLL_Destroy(GenList *list, void (__fastcall *destroy)(void *)); // proposed semantic alias for RVA 0x6a2a0
void __fastcall Game_FreeSlot(void *slot);                                     // RVA 0x262e0
}

extern "C" void __fastcall Slist_Destroy(Slist *list) {
    Slist_Clear(list);
    GLL_Destroy(list->items, 0);
    Game_FreeSlot(&list);
}
