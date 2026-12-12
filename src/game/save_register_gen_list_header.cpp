// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x817d0, 0x81801) (49 bytes).
// Original source unit clue: Save.c / Saveget.c region; dispatch table entry 151 (0x97, SETFLAGGLLHEADER)
// tail-calls this routine at RVA 0x8d5a4 to register the three GenListNode* fields with tag 0x98.
// Queue / legacy binding provenance: @provisional_817d0@4.

#include "genllist_types.h"

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterGenListHeader(GenList *list) {
    Save_RegisterPointer(&list->head, list->head, 0x98);
    Save_RegisterPointer(&list->curr, list->curr, 0x98);
    Save_RegisterPointer(&list->tail, list->tail, 0x98);
}
