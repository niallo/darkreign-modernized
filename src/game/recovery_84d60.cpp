// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE
// Target: RVA 0x84d60 (125 bytes), queue symbol provisional_sub_84d60

struct EndConditionListNode {
    EndConditionListNode *next;
    EndConditionListNode *prev;
    void *data;
};

struct EndConditionList {
    EndConditionListNode *head;
    EndConditionListNode *tail;
    EndConditionListNode *current;
    int field0c;
    int field10;
};

extern "C" {
void __fastcall Save_RegisterPointer(void *slotAddr, void *targetPtr, int typeTag);
void __fastcall Save_RegisterBlock(int flags, void *blockPtr, int typeTag, int byteSize);
void __fastcall SaveGet_RegisterEndConditionNode(void *nodeData);
}

extern "C" void __fastcall SaveGet_RegisterEndConditionList(EndConditionList *list) {
    Save_RegisterPointer(&list->head, list->head, 0x66);
    Save_RegisterPointer(&list->tail, list->tail, 0x66);
    Save_RegisterPointer(&list->current, list->current, 0x66);
    Save_RegisterBlock(0, list, 0x65, 0x14);

    EndConditionListNode *node = list->head;
    while (node != 0) {
        Save_RegisterPointer(&node->next, node->next, 0x66);
        Save_RegisterPointer(&node->prev, node->prev, 0x66);
        Save_RegisterPointer(&node->data, node->data, 0x58);
        Save_RegisterBlock(0, node, 0x66, 0x0c);
        SaveGet_RegisterEndConditionNode(node->data);
        node = node->next;
    }
}
