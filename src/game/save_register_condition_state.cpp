#include "dr_types.h"
// Independently recovered from GOG 2.1.0.46 DKREIGN.EXE, RVA 0x85860..0x8594d (237 B).
// Queue symbol: provisional_sub_85860 (Retail routine at 0x85860).
// Registers the top-level end-condition state root pointer (tag 0x6d),
// its header block (tag 0x40, 20 B), optional name string (tag 0x00),
// condition-state list header (tag 0x41, 20 B), list nodes (tag 0x42, 12 B),
// and each CondState entry (tag 0x43) via Save_RegisterCondState (0x855a0).
#include "genllist_types.h"
#include "save.h"
#include <string.h>

struct CondState;

struct EndCondHeader {
    GenList *states;       // +0x00
    int reserved04;        // +0x04
    int reserved08;        // +0x08
    int reserved0c;        // +0x0c
    char *name;            // +0x10
};

extern "C" {
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250
void __fastcall Save_RegisterCondState(CondState *state);                     // RVA 0x855a0
}

extern "C" void __fastcall Save_RegisterConditionState(EndCondHeader **headerSlot) {
    EndCondHeader *header;
    GenList *list;
    GenListNode *node;

    Save_RegisterPointer(headerSlot, *headerSlot, 0x40);
    Save_RegisterBlock(1, headerSlot, 0x6d, sizeof(EndCondHeader *));

    header = *headerSlot;
    if (!header) {
        return;
    }

    Save_RegisterPointer(&header->states, header->states, 0x41);
    Save_RegisterPointer(&header->name, header->name, 0x01);
    Save_RegisterBlock(0, header, 0x40, sizeof(EndCondHeader));

    if (header->name) {
        Save_RegisterBlock(0, header->name, 0x00, strlen(header->name) + 1);
    }

    list = header->states;
    if (!list) {
        return;
    }

    Save_RegisterPointer(&list->head, list->head, 0x42);
    Save_RegisterPointer(&list->curr, list->curr, 0x42);
    Save_RegisterPointer(&list->tail, list->tail, 0x42);
    Save_RegisterBlock(0, list, 0x41, sizeof(GenList));

    for (node = list->head; node; node = node->next) {
        Save_RegisterPointer(&node->next, node->next, 0x42);
        Save_RegisterPointer(&node->prev, node->prev, 0x42);
        Save_RegisterPointer(&node->data, (void *)(dr_iptr)node->data, 0x43);
        Save_RegisterBlock(0, node, 0x42, sizeof(GenListNode));
        Save_RegisterCondState((CondState *)(dr_iptr)node->data);
    }
}
