// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x812f0, 0x8131c) (44 bytes).
// Queue symbol: @Save_RegisterValidGoalsCllHeader@4.
// Registers pointers in a VALIDGOALSCLLHEADER (tag 0x78): head (+0x04),
// tail (+0x0c), and current (+0x10), all VALIDGOALSCLLNODE (0x77).

struct ValidGoalsCllHeader {
    int count;          // +0x00
    void *head;         // +0x04: VALIDGOALSCLLNODE (0x77)
    int reserved08;     // +0x08
    void *tail;         // +0x0c: VALIDGOALSCLLNODE (0x77)
    void *current;      // +0x10: VALIDGOALSCLLNODE (0x77)
};

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterValidGoalsCllHeader(ValidGoalsCllHeader *header)
{
    Save_RegisterPointer(&header->head, header->head, 0x77);
    Save_RegisterPointer(&header->tail, header->tail, 0x77);
    Save_RegisterPointer(&header->current, header->current, 0x77);
}
