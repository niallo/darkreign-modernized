// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x82b70, 0x82b98) (40 bytes).
// Queue symbol: @provisional_82b70@4.
// Semantic name: Save_RegisterApGllNode (@Save_RegisterApGllNode@4).
// Registers pointers in an APGLLNODE (tag 0x38): next (+0x00, 0x38),
// prev (+0x04, 0x38), and data (+0x08, BUILDID, 0x07).

struct ApGllNode {
    ApGllNode *next;   // +0x00: APGLLNODE (0x38)
    ApGllNode *prev;   // +0x04: APGLLNODE (0x38)
    void *data;        // +0x08: BUILDID (0x07)
};

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterApGllNode(ApGllNode *node)
{
    Save_RegisterPointer(&node->next, node->next, 0x38);
    Save_RegisterPointer(&node->prev, node->prev, 0x38);
    Save_RegisterPointer(&node->data, node->data, 0x07);
}
