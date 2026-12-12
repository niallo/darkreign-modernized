// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x81510, 0x81545) (53 bytes).
// Former queue symbol: @provisional_81510@4.
// Dispatched from Save_RegisterRecord (RVA 0x8d250) for type tag 0x8c
// (RESOURCE_DATACLLHEADER) and called directly at RVA 0x4ffc5.
// Registers the three RESOURCE_DATACLLNODE (tag 0x8d) pointer slots at
// +0x04, +0x0c, and +0x10 of a ResourceDataCllHeader record.

struct ResourceDataCllNode;

struct ResourceDataCllHeader {
    int count;
    ResourceDataCllNode *head;
    int flags;
    ResourceDataCllNode *tail;
    ResourceDataCllNode *current;
};

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterResourceDataCllHeader(ResourceDataCllHeader *header) {
    Save_RegisterPointer(&header->head, header->head, 0x8d);
    Save_RegisterPointer(&header->tail, header->tail, 0x8d);
    Save_RegisterPointer(&header->current, header->current, 0x8d);
}
