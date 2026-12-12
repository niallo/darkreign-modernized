#include "dr_types.h"
// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x81a80, 0x81aa8) (40 bytes).
// Original source unit clue: Save.c / Saveget.c region; save-type table entry 0x54 (GAMEMSG_DATAGLLNODE,
// size 0x0c) tail-calls this routine from RVA 0x8d423 (also called directly from RVA 0x85823)
// to register next/prev with save tag 0x54 (GAMEMSG_DATAGLLNODE) and data with tag 0x55 (GAMEMSG_DATA).
// Queue / legacy binding provenance: @provisional_81a80@4.

#include "genllist_types.h"

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterGameMsgDataListNode(GenListNode *node) {
    Save_RegisterPointer(&node->next, node->next, 0x54);
    Save_RegisterPointer(&node->prev, node->prev, 0x54);
    Save_RegisterPointer(&node->data, (const void *)(dr_iptr)node->data, 0x55);
}
