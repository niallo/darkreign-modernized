// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x81990, 0x819b8) (40 bytes).
// Original source unit clue: Save.c / Saveget.c region; save-type table entry 0x4d (GIVESFGLLHEADER,
// size 0x14) tail-calls this routine from RVA 0x8d400 (also called directly from RVA 0x85759)
// to register the three GenListNode* header pointers with save tag 0x4e (GIVESFGLLNODE).
// Queue / legacy binding provenance: @provisional_81990@4.

#include "genllist_types.h"

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterGiveSfListHeader(GenList *list) {
    Save_RegisterPointer(&list->head, list->head, 0x4e);
    Save_RegisterPointer(&list->curr, list->curr, 0x4e);
    Save_RegisterPointer(&list->tail, list->tail, 0x4e);
}
