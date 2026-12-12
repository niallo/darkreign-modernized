/*
 * Recovery for GOG 2.1.0.46 DKREIGN.EXE RVA 0x64460 (41 bytes).
 * Queue symbol: provisional_sub_64460.
 * Frees a singly-linked list of nodes (next pointer at offset 0x20) via Game_FreeSlot.
 */

struct LinkedListNode {
    unsigned char pad[0x20];
    LinkedListNode* next; /* 0x20 */
};

extern "C" void __fastcall Game_FreeSlot(void** slot);

extern "C" void __fastcall LinkedList_FreeNodes(LinkedListNode* head) {
    LinkedListNode* current = head;
    while (current != 0) {
        LinkedListNode* next = current->next;
        Game_FreeSlot((void**)&current);
        current = next;
    }
}
