// Recovery of RVA 0x56380 (120 bytes) — Region_Remove (queue symbol: provisional_sub_56380)
// Removes a region entry from the global region linked list (regions_330334) and frees it.

#include "genllist_types.h"

extern "C" {
GenList *regions_330334 = {}; // RVA 0x330334 (_regions_330334)

void __fastcall provisional_sub_6ac30(GenList *list);        // RVA 0x6ac30 (GLL_First)
void *__fastcall GLL_GetCurrentReference(GenList *list);     // RVA 0x6ab30
void __fastcall provisional_sub_6ae90(GenList *list);        // RVA 0x6ae90 (GLL_Next)
void *__fastcall provisional_sub_6a7a0(GenList *list);       // RVA 0x6a7a0 (GLL_RemoveCurrent)
void __fastcall Game_FreeSlot(void **slot);                  // RVA 0x262e0

void __fastcall Region_Remove(void *region)
{
    provisional_sub_6ac30(regions_330334);
    while (!GLL_OffRight(regions_330334)) {
        if (GLL_GetCurrentReference(regions_330334) == region) {
            void *removed = provisional_sub_6a7a0(regions_330334);
            Game_FreeSlot(&removed);
            break;
        }
        provisional_sub_6ae90(regions_330334);
    }
}
}
