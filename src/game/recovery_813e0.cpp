// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x813e0, 0x8140e) (46 bytes).
// Queue symbol: @Save_RegisterAipCllNode@4.
// Registers pointers in an AIPCLLNODE (tag 0x81): data (AIP_struct, 0x56),
// next (0x81), and prev (0x81).

struct AipCllNode {
    void *data;         // +0x00: AIP_struct (0x56)
    AipCllNode *next;   // +0x04: AIPCLLNODE (0x81)
    AipCllNode *prev;   // +0x08: AIPCLLNODE (0x81)
};

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterAipCllNode(AipCllNode *node)
{
    Save_RegisterPointer(&node->data, node->data, 0x56);
    Save_RegisterPointer(&node->next, node->next, 0x81);
    Save_RegisterPointer(&node->prev, node->prev, 0x81);
}
