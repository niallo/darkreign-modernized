// Clean-room recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// Target span: RVA [0x81450, 0x81481) (49 bytes).
// Queue symbol: @Save_RegisterSpecialForcesCllNode@4.
// Callers: Save_RegisterRecord (0x8d52d, dispatch case 0x83 / SPECIALFORCESCLLNODE)
// and AI save-state registration helpers (0x8c4be, 0x8c7ac).
// Registers the three pointer slots of a 12-byte SPECIALFORCESCLLNODE ListCell:
//   +0x00 data -> tag 0x84 (SPECIALFORCES)
//   +0x04 next -> tag 0x83 (SPECIALFORCESCLLNODE)
//   +0x08 prev -> tag 0x83 (SPECIALFORCESCLLNODE)

struct ListCell {
    void *data;
    ListCell *next;
    ListCell *prev;
};

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250

extern "C" void __fastcall Save_RegisterSpecialForcesCllNode(ListCell *node) {
    Save_RegisterPointer(&node->data, node->data, 0x84);
    Save_RegisterPointer(&node->next, node->next, 0x83);
    Save_RegisterPointer(&node->prev, node->prev, 0x83);
}
