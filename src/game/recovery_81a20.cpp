// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x81a20, 0x81a48) (40 bytes).
// Queue symbol: @provisional_81a20@4.
// Semantic name: Save_RegisterGiveBonusCreditsGllNode (@Save_RegisterGiveBonusCreditsGllNode@4).
// Registers pointers in a GIVEBONUSCREDITSGLLNODE (tag 0x51): next (+0x00, 0x51),
// prev (+0x04, 0x51), and data (+0x08, GIVEBONUSCREDITS, 0x52).

struct GiveBonusCreditsGllNode {
    GiveBonusCreditsGllNode *next;   // +0x00: GIVEBONUSCREDITSGLLNODE (0x51)
    GiveBonusCreditsGllNode *prev;   // +0x04: GIVEBONUSCREDITSGLLNODE (0x51)
    void *data;                      // +0x08: GIVEBONUSCREDITS (0x52)
};

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterGiveBonusCreditsGllNode(GiveBonusCreditsGllNode *node)
{
    Save_RegisterPointer(&node->next, node->next, 0x51);
    Save_RegisterPointer(&node->prev, node->prev, 0x51);
    Save_RegisterPointer(&node->data, node->data, 0x52);
}
