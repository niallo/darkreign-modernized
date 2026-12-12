// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x81410, 0x81445) (53 bytes).
// Existing binding: @Save_RegisterAipCllHeader@4.
// Dispatched from Save_RegisterRecord (RVA 0x8d250) for type tag 0x80 (AIPCLLHEADER)
// and called directly at RVAs 0x8c32e and 0x8c62c.
// Registers the three AIPCLLNODE (tag 0x81) pointer slots at +0x04, +0x0c, and +0x10.

#include "linklist.h"

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250

extern "C" void __fastcall Save_RegisterAipCllHeader(LinkList *header) {
    Save_RegisterPointer(&header->cachedCell, header->cachedCell, 0x81);
    Save_RegisterPointer(&header->head, header->head, 0x81);
    Save_RegisterPointer(&header->tail, header->tail, 0x81);
}
