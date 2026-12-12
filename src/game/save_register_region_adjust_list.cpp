#include "dr_types.h"
// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x85100, 0x85190) (144 bytes), queue symbol provisional_sub_85100.
// Profile: vc42-squad.
// Registers a REGIONADJUSTGLLHEADER list (tag 0x47, 20 B), its
// REGIONADJUSTGLLNODE entries (tag 0x48, 12 B), and each REGIONADJUST entry
// (tag 0x49, 20 B) including its REGION pointer at +0x00 (tag 0x5a).

#include "genllist_types.h"
#include "save.h"

struct RegionAdjustEntry {
    void *region;                   // +0x00: REGION* (save tag 0x5a)
    unsigned char payload[0x10];    // +0x04..+0x13: remaining REGIONADJUST data
};

extern "C" {
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250
}

extern "C" void __fastcall Save_RegisterRegionAdjustList(GenList *list) {
    GenListNode *node;

    Save_RegisterPointer(&list->head, list->head, 0x48);
    Save_RegisterPointer(&list->curr, list->curr, 0x48);
    Save_RegisterPointer(&list->tail, list->tail, 0x48);
    Save_RegisterBlock(0, list, 0x47, sizeof(GenList));

    for (node = list->head; node; node = node->next) {
        RegionAdjustEntry *entry;

        Save_RegisterPointer(&node->next, node->next, 0x48);
        Save_RegisterPointer(&node->prev, node->prev, 0x48);
        Save_RegisterPointer(&node->data, (const void *)(dr_iptr)node->data, 0x49);
        Save_RegisterBlock(0, node, 0x48, sizeof(GenListNode));

        entry = (RegionAdjustEntry *)(dr_iptr)node->data;
        Save_RegisterPointer(&entry->region, entry->region, 0x5a);
        Save_RegisterBlock(0, entry, 0x49, sizeof(RegionAdjustEntry));
    }
}
