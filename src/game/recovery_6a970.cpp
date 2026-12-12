/*
 * Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0x6a970 (38 bytes).
 * Queue symbol: provisional_sub_6a970.
 * Generic linked list helper: removes the current element and wraps to the
 * first element if the cursor position exceeds count or the list is empty.
 */

#include "genllist_types.h"

extern "C" void* __fastcall provisional_sub_6a7a0(GenList* list);
extern "C" void __fastcall provisional_sub_6ac30(GenList* list);

extern "C" void* __fastcall GLL_RemoveCurrentAndWrap(GenList* list) {
    void* removed = provisional_sub_6a7a0(list);
    if (list->pos > list->count || list->count == 0) {
        provisional_sub_6ac30(list);
    }
    return removed;
}
