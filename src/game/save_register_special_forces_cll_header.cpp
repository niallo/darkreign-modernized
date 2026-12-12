// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x81490, 0x814c5) (53 bytes).
// Existing binding: @Save_RegisterSpecialForcesCllHeader@4.
// Dispatched from Save_RegisterRecord (RVA 0x8d250) for type tag 0x82
// (SPECIAL_FORCESGROUPSCLLHEADER) and called directly at RVAs 0x8c497 and 0x8c785.
// Registers the three SPECIAL_FORCESGROUPSCLLNODE (tag 0x83) pointer slots at
// +0x04, +0x0c, and +0x10.

#include "linklist.h"

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250

extern "C" void __fastcall Save_RegisterSpecialForcesCllHeader(LinkList *header) {
    Save_RegisterPointer(&header->cachedCell, header->cachedCell, 0x83);
    Save_RegisterPointer(&header->head, header->head, 0x83);
    Save_RegisterPointer(&header->tail, header->tail, 0x83);
}
