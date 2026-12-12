// Retail RVA: 0x18410 (size 55 B)
// Queue symbol: provisional_sub_18410

struct SlotBuffer {
    void* primarySlot;
    int count;
    int capacity;
    void* secondarySlot;
};

extern "C" void __fastcall Game_FreeSlot(void** slotPtr);

extern "C" void __fastcall SlotBuffer_Release(SlotBuffer* buffer) {
    if (buffer->primarySlot != 0) {
        Game_FreeSlot(&buffer->primarySlot);
        buffer->primarySlot = 0;
    }
    if (buffer->secondarySlot != 0) {
        Game_FreeSlot(&buffer->secondarySlot);
        buffer->secondarySlot = 0;
    }
    buffer->count = 0;
    buffer->capacity = 0;
}
