/*
 * PriQueue_Destroy
 * Retail RVA: 0x5fb30 (29 bytes), queue symbol: provisional_sub_5fb30
 * Frees the internal buffer at offset +0x08 and then frees the priority queue struct itself.
 */

struct PriQueue {
    unsigned char pad_00[0x08];
    void* entries;
};

extern "C" {
void __fastcall Game_FreeSlot(void* slotPtr);
}

extern "C" void __fastcall PriQueue_Destroy(PriQueue* queue)
{
    PriQueue* localQueue = queue;
    Game_FreeSlot(&queue->entries);
    Game_FreeSlot(&localQueue);
}
