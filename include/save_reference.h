#pragma once
#include "save_block.h"
struct SaveId { unsigned number : 20; signed type : 8; unsigned marker : 4; };
union SaveReference { SaveId id; unsigned word; void *pointer; };
// Saveblk.c resolve uses the signed tag view of the retained handle word.
// Bitfield packing and raw-storage aliasing are pinned to VC4.2 i386.
inline SaveId &SaveBlock_Id(SaveBlock *block) {
    return *reinterpret_cast<SaveId *>(block->unknown04);
}
