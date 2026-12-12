// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x819f0, 0x81a18) (40 bytes).
// Queue symbol: @provisional_819f0@4.
// Semantic name: Save_RegisterGiveBonusCreditsGllHeader (@Save_RegisterGiveBonusCreditsGllHeader@4).
// Registers pointers in a GIVEBONUSCREDITSGLLHEADER (tag 0x50): head (+0x00),
// tail (+0x04), and current (+0x08), all GIVEBONUSCREDITSGLLNODE (0x51).

struct GiveBonusCreditsGllHeader {
    void *head;      // +0x00: GIVEBONUSCREDITSGLLNODE (0x51)
    void *tail;      // +0x04: GIVEBONUSCREDITSGLLNODE (0x51)
    void *current;   // +0x08: GIVEBONUSCREDITSGLLNODE (0x51)
};

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterGiveBonusCreditsGllHeader(GiveBonusCreditsGllHeader *header)
{
    Save_RegisterPointer(&header->head, header->head, 0x51);
    Save_RegisterPointer(&header->tail, header->tail, 0x51);
    Save_RegisterPointer(&header->current, header->current, 0x51);
}
