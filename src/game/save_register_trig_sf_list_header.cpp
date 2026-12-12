// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x818e0, 0x81908) (40 bytes).
// Original source unit clue: Save.c / Saveget.c region; save-type table entry 0x4a (TRIGSFGLLHEADER,
// size 0x14) tail-calls this routine from RVA 0x8d3f2 (also called directly from RVA 0x856a6)
// to register the three GenListNode* header pointers with save tag 0x4b (TRIGSFGLLNODE).
// Queue / legacy binding provenance: @provisional_818e0@4.

#include "genllist_types.h"

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterTrigSfListHeader(GenList *list) {
    Save_RegisterPointer(&list->head, list->head, 0x4b);
    Save_RegisterPointer(&list->curr, list->curr, 0x4b);
    Save_RegisterPointer(&list->tail, list->tail, 0x4b);
}
