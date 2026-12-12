#include "dr_types.h"
// Independently recovered from GOG 2.1.0.46 DKREIGN.EXE, RVA 0x85230..0x852dd (173 B).
// Queue symbol: @Save_RegisterHaveSpecialForcesList@4 (bound at RVA 0x85230 in config/bindings.json).
// Registers a HAVESFGLLHEADER list (tag 0x94, 20 B), its HAVESFGLLNODE nodes
// (tag 0x95, 12 B), and each HAVESF entry (tag 0x96, 76 B) including its
// UNITTYPE pointer at +0x44 (tag 0x24) for savegame serialization.
#include "genllist_types.h"
#include "save.h"

struct HaveSpecialForcesEntry {
    unsigned char headerData[0x44]; // +0x00: HAVESF payload before unitType pointer
    void *unitType;                 // +0x44: UNITTYPE* (save tag 0x24)
    int reserved48;                 // +0x48: trailing HAVESF field
};

extern "C" {
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250
}

extern "C" void __fastcall Save_RegisterHaveSpecialForcesList(GenList *list) {
    GenListNode *node;

    Save_RegisterPointer(&list->head, list->head, 0x95);
    Save_RegisterPointer(&list->curr, list->curr, 0x95);
    Save_RegisterPointer(&list->tail, list->tail, 0x95);
    Save_RegisterBlock(0, list, 0x94, sizeof(GenList));

    for (node = list->head; node; node = node->next) {
        HaveSpecialForcesEntry *entry;

        Save_RegisterPointer(&node->next, node->next, 0x95);
        Save_RegisterPointer(&node->prev, node->prev, 0x95);
        Save_RegisterPointer(&node->data, (void *)(dr_iptr)node->data, 0x96);
        Save_RegisterBlock(0, node, 0x95, sizeof(GenListNode));

        entry = (HaveSpecialForcesEntry *)(dr_iptr)node->data;
        Save_RegisterPointer(&entry->unitType, entry->unitType, 0x24);
        Save_RegisterBlock(0, entry, 0x96, sizeof(HaveSpecialForcesEntry));
    }
}
