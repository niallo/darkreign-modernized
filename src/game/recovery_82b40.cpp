// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x82b40, 0x82b68) (40 bytes).
// Queue symbol: @provisional_82b40@4.
// Semantic name: Save_RegisterApGllHeader (@Save_RegisterApGllHeader@4).
// Registers pointers in an APGLLHEADER (tag 0x37): head (+0x00),
// tail (+0x04), and current (+0x08), all APGLLNODE (0x38).

struct ApGllHeader {
    void *head;      // +0x00: APGLLNODE (0x38)
    void *tail;      // +0x04: APGLLNODE (0x38)
    void *current;   // +0x08: APGLLNODE (0x38)
};

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterApGllHeader(ApGllHeader *header)
{
    Save_RegisterPointer(&header->head, header->head, 0x38);
    Save_RegisterPointer(&header->tail, header->tail, 0x38);
    Save_RegisterPointer(&header->current, header->current, 0x38);
}
