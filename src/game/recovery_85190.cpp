/*
 * Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x85190, 0x8522e) (158 bytes).
 * Queue symbol provenance: provisional_sub_85190.
 * Save-system list registration for SETFLAGGLLHEADER (0x97, 0x14 B),
 * SETFLAGGLLNODE (0x98, 0x0c B), and SETFLAG (0x99, 0x08 B).
 */

struct SetFlagListNode {
    SetFlagListNode *next;
    SetFlagListNode *prev;
    void *data;
};

struct SetFlagListHeader {
    SetFlagListNode *head;
    SetFlagListNode *tail;
    SetFlagListNode *current;
};

extern "C" {
void __fastcall Save_RegisterPointer(void **slot, void *value, int tag);
void __fastcall Save_RegisterBlock(int flags, void *block, int tag, unsigned int size);
void __fastcall Save_RegisterSetFlagList(SetFlagListHeader *header);
}

void __fastcall Save_RegisterSetFlagList(SetFlagListHeader *header) {
    Save_RegisterPointer(reinterpret_cast<void **>(&header->head), header->head, 0x98);
    Save_RegisterPointer(reinterpret_cast<void **>(&header->tail), header->tail, 0x98);
    Save_RegisterPointer(reinterpret_cast<void **>(&header->current), header->current, 0x98);
    Save_RegisterBlock(0, header, 0x97, 0x14);

    for (SetFlagListNode *node = header->head; node != 0; node = node->next) {
        Save_RegisterPointer(reinterpret_cast<void **>(&node->next), node->next, 0x98);
        Save_RegisterPointer(reinterpret_cast<void **>(&node->prev), node->prev, 0x98);
        Save_RegisterPointer(&node->data, node->data, 0x99);
        Save_RegisterBlock(0, node, 0x98, 0x0c);
        Save_RegisterBlock(0, node->data, 0x99, 0x08);
    }
}
