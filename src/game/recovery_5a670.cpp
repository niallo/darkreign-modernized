// Retail RVA 0x5a670 (49 B), provisional symbol @provisional_sub_5a670@4.
// Releases a single-byte text font slot if the subsystem is active and the slot is populated.

struct FontSlotEntry {
    void *handle;
    unsigned char data[0x31c];
};

extern "C" {

extern int g_singleByteText;
extern FontSlotEntry g_fontSlots[21];

void __fastcall Game_FreeSlot(FontSlotEntry *slot);

void __fastcall Font_ReleaseSingleByteSlot(int slotIndex)
{
    if (g_singleByteText && slotIndex >= 0 && slotIndex <= 20) {
        FontSlotEntry *slot = &g_fontSlots[slotIndex];
        if (slot->handle != 0) {
            Game_FreeSlot(slot);
        }
    }
}

}
