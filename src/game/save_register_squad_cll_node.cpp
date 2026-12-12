// Clean-room recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// Target span: RVA [0x81380, 0x813a8) (40 bytes).
// Queue symbol: @Save_RegisterSquadCllNode@4.
// Callers: Save_RegisterSquadCllNodes (0x8be3d), Save_RegisterAi (0x8c877),
// Save_RegisterRecord (0x8d4f5, dispatch case 0x7b / SQUADCLLNODE), and
// adjacent AI save helpers (0x8beb4, 0x8bed6, 0x8c097, 0x8c0b9).
// Registers the three pointer slots of a 12-byte SQUADCLLNODE ListCell:
//   +0x00 data -> tag 0x29 (SQUAD)
//   +0x04 next -> tag 0x7b (SQUADCLLNODE)
//   +0x08 prev -> tag 0x7b (SQUADCLLNODE)

#include "linklist.h"

struct ListCell {
    void *data;
    ListCell *next;
    ListCell *prev;
};

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250

extern "C" void __fastcall Save_RegisterSquadCllNode(ListCell *node) {
    Save_RegisterPointer(&node->data, node->data, 0x29);
    Save_RegisterPointer(&node->next, node->next, 0x7b);
    Save_RegisterPointer(&node->prev, node->prev, 0x7b);
}
