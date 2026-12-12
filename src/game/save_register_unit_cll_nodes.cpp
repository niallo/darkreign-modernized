// Independently recovered from GOG 2.1.0.46 DKREIGN.EXE, RVA 0x85a40..0x85a84 (68 B).
// Queue symbol: @Save_RegisterUnitCllNodes@4 (bound in config/bindings.json at RVA 0x85a40).
// Walks a doubly-linked ListCell chain of UNITCLLNODE records (save tag 0x6e, 12 B each),
// registering each node's unit pointer (tag 0x20), next/prev links (tag 0x6e), and node block.
#include "linklist.h"
#include "save.h"

struct ListCell {
    void *data;
    ListCell *next;
    ListCell *prev;
};

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterUnitCllNodes(ListCell *node) {
    while (node) {
        Save_RegisterPointer(&node->data, node->data, 0x20);
        Save_RegisterPointer(&node->next, node->next, 0x6e);
        Save_RegisterPointer(&node->prev, node->prev, 0x6e);
        Save_RegisterBlock(0, node, 0x6e, sizeof(ListCell));
        node = node->next;
    }
}
