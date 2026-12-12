// GOG 2.1.0.46 DKREIGN.EXE [0x82ce0, 0x82cfb) (27 bytes).
// Legacy binding / queue symbol: @provisional_82ce0@4 (proposed rename:
// @Save_RegisterPathNode@4).
// Registers a PATHNODE (tag 0x2b) record's next (+0x00) and prev (+0x04)
// pointer slots via Save_RegisterPointer (RVA 0x8e250).

struct SavePathNodeRecord {
    SavePathNodeRecord *next; // +0x00
    SavePathNodeRecord *prev; // +0x04
};

extern "C" {
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250
}

extern "C" void __fastcall Save_RegisterPathNode(SavePathNodeRecord *node) {
    Save_RegisterPointer(&node->next, node->next, 0x2b);
    Save_RegisterPointer(&node->prev, node->prev, 0x2b);
}
