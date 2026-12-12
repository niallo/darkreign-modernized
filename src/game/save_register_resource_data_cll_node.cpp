// Clean-room recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// Target span: RVA [0x814d0, 0x81501) (49 bytes).
// Legacy queue/binding symbol: @provisional_814d0@4 -> @Save_RegisterResourceDataCllNode@4.
// Callers: Save_RegisterRecord (0x8d56c, dispatch case 0x8d / RESOURCE_DATACLLNODE)
// and resource save registration (0x4ffe6, immediately after Save_RegisterResourceDataCllHeader
// at 0x4ffc5 for tag 0x8c / RESOURCE_DATACLLHEADER).
// Registers the three pointer slots of a 12-byte RESOURCE_DATACLLNODE ListCell:
//   +0x00 data -> tag 0x8e (RESOURCE_DATA, 0x78 bytes)
//   +0x04 next -> tag 0x8d (RESOURCE_DATACLLNODE)
//   +0x08 prev -> tag 0x8d (RESOURCE_DATACLLNODE)

struct ListCell {
    void *data;
    ListCell *next;
    ListCell *prev;
};

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250

extern "C" void __fastcall Save_RegisterResourceDataCllNode(ListCell *node) {
    Save_RegisterPointer(&node->data, node->data, 0x8e);
    Save_RegisterPointer(&node->next, node->next, 0x8d);
    Save_RegisterPointer(&node->prev, node->prev, 0x8d);
}
