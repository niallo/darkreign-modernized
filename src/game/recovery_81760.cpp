// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x81760, 0x81788) (40 bytes).
// Queue symbol: @provisional_81760@4.
// Semantic name: Save_RegisterRegionAdjustGllHeader (@Save_RegisterRegionAdjustGllHeader@4).
// Registers pointers in a REGIONADJUSTGLLHEADER (tag 0x47): head (+0x00),
// tail (+0x04), and current (+0x08), all REGIONADJUSTGLLNODE (0x48).

struct RegionAdjustGllHeader {
    void *head;      // +0x00: REGIONADJUSTGLLNODE (0x48)
    void *tail;      // +0x04: REGIONADJUSTGLLNODE (0x48)
    void *current;   // +0x08: REGIONADJUSTGLLNODE (0x48)
};

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterRegionAdjustGllHeader(RegionAdjustGllHeader *header)
{
    Save_RegisterPointer(&header->head, header->head, 0x48);
    Save_RegisterPointer(&header->tail, header->tail, 0x48);
    Save_RegisterPointer(&header->current, header->current, 0x48);
}
