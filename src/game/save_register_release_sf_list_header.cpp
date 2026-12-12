// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x81940, 0x81968) (40 bytes).
// Original source unit clue: Save.c / Saveget.c region; save-type table entry 0x69 (RELEASESFGLLHEADER,
// size 0x14) tail-calls this routine from RVA 0x8d477 (also called directly from RVA 0x8570d)
// to register the three GenListNode* header pointers with save tag 0x6a (RELEASESFGLLNODE).
// Queue / legacy binding provenance: @provisional_81940@4.

#include "genllist_types.h"

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterReleaseSfListHeader(GenList *list) {
    Save_RegisterPointer(&list->head, list->head, 0x6a);
    Save_RegisterPointer(&list->curr, list->curr, 0x6a);
    Save_RegisterPointer(&list->tail, list->tail, 0x6a);
}
