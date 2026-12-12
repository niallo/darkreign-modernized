#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE, decoded image c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// RVA [0x84c90, 0x84d60) (208 B); queue @f_84c90@0.
// Save tags 0x92/0x93/0x5a: list header, list node, 60-byte region payload.
#include "genllist_types.h"

extern "C" {
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
void __fastcall Save_RegisterBlock(int mode, void *data, int tag, unsigned size);
extern GenList *regions_330334;
}

extern "C" void __fastcall Regions_RegisterSaveState()
{
    Save_RegisterPointer(&regions_330334, regions_330334, 0x92);
    Save_RegisterBlock(1, &regions_330334, 1, 4);
    GenList *list = regions_330334;
    Save_RegisterPointer(&list->head, list->head, 0x93);
    Save_RegisterPointer(&list->curr, list->curr, 0x93);
    Save_RegisterPointer(&list->tail, list->tail, 0x93);
    Save_RegisterBlock(0, regions_330334, 0x92, 20);
    list = regions_330334;
    for (GenListNode *node = list->head; node; node = node->next) {
        Save_RegisterPointer(&node->next, node->next, 0x93);
        Save_RegisterPointer(&node->prev, node->prev, 0x93);
        Save_RegisterPointer(&node->data, (void *)(dr_iptr)node->data, 0x5a);
        Save_RegisterBlock(0, node, 0x93, 12);
        Save_RegisterBlock(0, (void *)(dr_iptr)node->data, 0x5a, 60);
    }
}
