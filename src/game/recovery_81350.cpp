// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x81350, 0x8137c) (44 bytes).
// Queue symbol: @Save_RegisterGoodMatchesCllHeader@4.
// Registers pointers in a GOODMATCHESCLLHEADER (tag 0x7a): head (+0x04),
// tail (+0x0c), and current (+0x10), all GOODMATCHESCLLNODE (0x79).

struct GoodMatchesCllHeader {
    int count;          // +0x00
    void *head;         // +0x04: GOODMATCHESCLLNODE (0x79)
    int reserved08;     // +0x08
    void *tail;         // +0x0c: GOODMATCHESCLLNODE (0x79)
    void *current;      // +0x10: GOODMATCHESCLLNODE (0x79)
};

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterGoodMatchesCllHeader(GoodMatchesCllHeader *header)
{
    Save_RegisterPointer(&header->head, header->head, 0x79);
    Save_RegisterPointer(&header->tail, header->tail, 0x79);
    Save_RegisterPointer(&header->current, header->current, 0x79);
}
