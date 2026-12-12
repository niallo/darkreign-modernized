// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x81320, 0x8134b) (43 bytes).
// Queue symbol: @Save_RegisterGoodMatchesCllNode@4.
// Registers pointers in a GOODMATCHESCLLNODE (tag 0x79): data (squad_matching, 0x86),
// next (0x79), and prev (0x79).

struct GoodMatchesCllNode {
    void *data;                 // +0x00: squad_matching (0x86)
    GoodMatchesCllNode *next;   // +0x04: GOODMATCHESCLLNODE (0x79)
    GoodMatchesCllNode *prev;   // +0x08: GOODMATCHESCLLNODE (0x79)
};

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterGoodMatchesCllNode(GoodMatchesCllNode *node)
{
    Save_RegisterPointer(&node->data, node->data, 0x86);
    Save_RegisterPointer(&node->next, node->next, 0x79);
    Save_RegisterPointer(&node->prev, node->prev, 0x79);
}
