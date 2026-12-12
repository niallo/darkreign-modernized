// GOG 2.1.0.46 DKREIGN.EXE RVA [0x85ad0, 0x85b42) (114 bytes).
// Queue provenance: provisional_sub_85ad0.
// Semantic name: Save_RegisterDataCll (original name unknown).
#include "save.h"

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

struct DataCllNode {
    void *data;
    DataCllNode *next;
    DataCllNode *prev;
};

struct DataCll {
    int count;
    DataCllNode *current;
    int unknown08;
    DataCllNode *head;
    DataCllNode *tail;
};

extern "C" void __fastcall Save_RegisterDataCll(DataCll *list)
{
    Save_RegisterPointer(&list->current, list->current, 0x70);
    Save_RegisterPointer(&list->head, list->head, 0x70);
    Save_RegisterPointer(&list->tail, list->tail, 0x70);
    Save_RegisterBlock(0, list, 0x71, sizeof(DataCll));

    DataCllNode *node = list->head;
    while (node != 0) {
        Save_RegisterPointer(&node->next, node->next, 0x70);
        Save_RegisterPointer(&node->prev, node->prev, 0x70);
        Save_RegisterBlock(0, node, 0x70, sizeof(DataCllNode));
        node = node->next;
    }
}
