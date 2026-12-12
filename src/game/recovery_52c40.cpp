/*
 * Recovery of 0x52c40 (39 B, [0x52c40, 0x52c67))
 * Legacy queue symbol: @provisional_sub_52c40@4
 */

struct WeaponSlotNode {
    unsigned char pad0[0x14];
    WeaponSlotNode *next;
};

struct WeaponSlotOwner {
    unsigned char pad0[0x44];
    WeaponSlotNode *head;
};

extern "C" {
    void __fastcall Game_FreeSlot(void *slotPtr);
}

extern "C" void __fastcall WeaponList_ClearSlots(WeaponSlotOwner *owner) {
    while (owner->head != 0) {
        WeaponSlotNode *next = owner->head->next;
        Game_FreeSlot(&owner->head);
        owner->head = next;
    }
    owner->head = 0;
}
