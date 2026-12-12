/*
 * Blip_FreeCreateList
 * Retail RVA: 0x559e0 (50 bytes), queue symbol: provisional_sub_559e0
 * Frees all nodes in the blip creation linked list rooted at blipRecordCreateHead.
 */

struct BlipCreateNode {
    unsigned char pad_00[0x1c];
    BlipCreateNode* next;
};

extern "C" {
extern BlipCreateNode* blipRecordCreateHead;
void __fastcall Game_FreeSlot(void* slotPtr);
}

extern "C" void __fastcall Blip_FreeCreateList(void)
{
    BlipCreateNode* node = blipRecordCreateHead;
    blipRecordCreateHead = 0;

    while (node != 0) {
        BlipCreateNode* current = node;
        node = node->next;
        Game_FreeSlot(&current);
    }
}
