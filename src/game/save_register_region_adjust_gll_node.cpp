#include "dr_types.h"
// Clean-room recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// Target span: RVA [0x81790, 0x817b8) (40 bytes).
// Queue / legacy symbol: @provisional_81790@4 (proposed semantic name: @Save_RegisterRegionAdjustGllNode@4).
// Callers: Save_RegisterCondState (0x855e5) and Save_RegisterRecord (0x8d3e4, dispatch case 0x48 / REGIONADJUSTGLLNODE).
// Registers the three pointer slots of a 12-byte REGIONADJUSTGLLNODE GenListNode:
//   +0x00 next -> tag 0x48 (REGIONADJUSTGLLNODE)
//   +0x04 prev -> tag 0x48 (REGIONADJUSTGLLNODE)
//   +0x08 data -> tag 0x49 (REGIONADJUST)

#include "genllist_types.h"

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250

extern "C" void __fastcall Save_RegisterRegionAdjustGllNode(GenListNode *node) {
    Save_RegisterPointer(&node->next, node->next, 0x48);
    Save_RegisterPointer(&node->prev, node->prev, 0x48);
    Save_RegisterPointer(&node->data, (const void *)(dr_iptr)node->data, 0x49);
}
