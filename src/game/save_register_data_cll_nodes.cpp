// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x85a90, 0x85aca) (58 bytes).
// Queue symbol: @Save_RegisterDataCllNodes@4.
// Walks a doubly-linked DataCllNode list (save type tag 0x70, 12 bytes per node),
// registering each node's next/prev pointer slots via Save_RegisterPointer and
// the node block itself via Save_RegisterBlock.

#include "save.h"

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

struct DataCllNode {
    void *data;
    DataCllNode *next;
    DataCllNode *prev;
};

extern "C" void __fastcall Save_RegisterDataCllNodes(DataCllNode *node) {
    while (node != 0) {
        Save_RegisterPointer(&node->next, node->next, 0x70);
        Save_RegisterPointer(&node->prev, node->prev, 0x70);
        Save_RegisterBlock(0, node, 0x70, sizeof(DataCllNode));
        node = node->next;
    }
}
