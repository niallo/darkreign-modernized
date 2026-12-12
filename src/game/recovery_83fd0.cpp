/*
 * Recovery unit for GOG 2.1.0.46 DKREIGN.EXE RVA 0x83fd0 (95 bytes).
 * Queue symbol: provisional_sub_83fd0
 * Semantic name: Save_RegisterLinkedList
 */

extern "C" {

void __fastcall Save_RegisterPointer(void *slot, void *target, int typeId);
void __fastcall Save_RegisterBlock(int flags, void *block, int typeId, int size);

struct SaveListNode {
    int payload[4];
    SaveListNode *next;
    SaveListNode *prev;
};

struct SaveLinkedList {
    SaveListNode *head;
    SaveListNode *tail;
};

void __fastcall Save_RegisterLinkedList(SaveLinkedList *list)
{
    SaveListNode *node;

    Save_RegisterPointer(&list->head, list->head, 0x26);
    Save_RegisterPointer(&list->tail, list->tail, 0x26);
    Save_RegisterBlock(0, list, 0x1f, 8);

    node = list->head;
    while (node != 0) {
        Save_RegisterPointer(&node->next, node->next, 0x26);
        Save_RegisterPointer(&node->prev, node->prev, 0x26);
        Save_RegisterBlock(0, node, 0x26, 0x18);
        node = node->next;
    }
}

}
