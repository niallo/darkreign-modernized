#include "dr_types.h"
// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x853e0, 0x85463) (131 bytes), queue symbol provisional_sub_853e0.
// Profile: vc42-squad.
// Registers a GIVESFGLLHEADER list (tag 0x4d, 20 B), its GIVESFGLLNODE entries
// (tag 0x4e, 12 B), and each 8-byte GIVESF entry (tag 0x4f).

#include "genllist_types.h"
#include "save.h"

struct GiveSpecialForcesEntry {
    unsigned char payload[0x08];    // +0x00..+0x07: 8-byte GIVESF record
};

extern "C" {
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250
}

extern "C" void __fastcall Save_RegisterGiveSpecialForcesList(GenList *list) {
    GenListNode *node;

    Save_RegisterPointer(&list->head, list->head, 0x4e);
    Save_RegisterPointer(&list->curr, list->curr, 0x4e);
    Save_RegisterPointer(&list->tail, list->tail, 0x4e);
    Save_RegisterBlock(0, list, 0x4d, sizeof(GenList));

    for (node = list->head; node; node = node->next) {
        Save_RegisterPointer(&node->next, node->next, 0x4e);
        Save_RegisterPointer(&node->prev, node->prev, 0x4e);
        Save_RegisterPointer(&node->data, (const void *)(dr_iptr)node->data, 0x4f);
        Save_RegisterBlock(0, node, 0x4e, sizeof(GenListNode));
        Save_RegisterBlock(0, (void *)(dr_iptr)node->data, 0x4f, sizeof(GiveSpecialForcesEntry));
    }
}
