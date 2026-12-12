// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x83d50, 0x83d84) (52 bytes).
// Reconstructed save-game helper (@Save_RegisterPathNodeList@4).
// Walks a linked list of PathNode records via offset +0x00 (previous),
// registering both link pointers (+0x00 and +0x04) and each 0x28-byte
// PathNode block under save tag 0x2b.

#include "path.h"
#include "save.h"

extern "C" {
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250

void __fastcall Save_RegisterPathNodeList(PathNode *node) {
    while (node != 0) {
        Save_RegisterPointer(&node->previous, node->previous, 0x2b);
        Save_RegisterPointer(&node->next, node->next, 0x2b);
        Save_RegisterBlock(0, node, 0x2b, sizeof(PathNode));
        node = node->previous;
    }
}
}
