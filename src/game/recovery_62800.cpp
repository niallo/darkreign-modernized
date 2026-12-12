/*
 * Gamemsg_FreeMessageList
 * Retail RVA: 0x62800 (37 bytes), queue symbol: provisional_sub_62800
 * Frees a linked list of game message nodes linked via offset +0x10.
 */

struct GamemsgNode {
    unsigned char pad_00[0x10];
    GamemsgNode* next;
};

extern "C" {
void __fastcall Game_FreeSlot(void* slotPtr);
}

extern "C" void __fastcall Gamemsg_FreeMessageList(GamemsgNode* head)
{
    GamemsgNode* node = head;
    while (node != 0) {
        GamemsgNode* current = node;
        node = node->next;
        Game_FreeSlot(&current);
    }
}
