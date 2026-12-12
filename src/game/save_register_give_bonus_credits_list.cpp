#include "dr_types.h"
// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x85470, 0x854f3) (131 bytes), queue symbol provisional_sub_85470.
// Profile: vc42-squad.
// Registers a GIVEBONUSCREDITSGLLHEADER list (tag 0x50, 20 B), its
// GIVEBONUSCREDITSGLLNODE entries (tag 0x51, 12 B), and each 8-byte
// GIVEBONUSCREDITS entry (tag 0x52).

#include "genllist_types.h"
#include "save.h"

struct GiveBonusCreditsEntry {
    unsigned char payload[0x08];    // +0x00..+0x07: 8-byte GIVEBONUSCREDITS record
};

extern "C" {
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250
}

extern "C" void __fastcall Save_RegisterGiveBonusCreditsList(GenList *list) {
    GenListNode *node;

    Save_RegisterPointer(&list->head, list->head, 0x51);
    Save_RegisterPointer(&list->curr, list->curr, 0x51);
    Save_RegisterPointer(&list->tail, list->tail, 0x51);
    Save_RegisterBlock(0, list, 0x50, sizeof(GenList));

    for (node = list->head; node; node = node->next) {
        Save_RegisterPointer(&node->next, node->next, 0x51);
        Save_RegisterPointer(&node->prev, node->prev, 0x51);
        Save_RegisterPointer(&node->data, (const void *)(dr_iptr)node->data, 0x52);
        Save_RegisterBlock(0, node, 0x51, sizeof(GenListNode));
        Save_RegisterBlock(0, (void *)(dr_iptr)node->data, 0x52, sizeof(GiveBonusCreditsEntry));
    }
}
