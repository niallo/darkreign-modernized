#pragma once
#include "save_block.h"

// Saveblk.c sentinel initialization at RVA 0x653a0 identifies these views
// of SaveBlock's retained storage. The VC4.2 i386 profile packs this word
// as id[0:19], tag[20:27], flags[28:31]; other profiles need verification.
// These typed lvalues rely on VC4.2's aliasing of the retained raw storage;
// the emitted handle masks and link stores are checked against retail.
struct SaveBlockHandle {
    unsigned id : 20;
    unsigned tag : 8;
    unsigned flags : 4;
};

inline SaveBlockHandle &SaveBlock_Handle(SaveBlock *block) {
    return *reinterpret_cast<SaveBlockHandle *>(block->unknown04);
}
inline SaveBlock *&SaveBlock_Left(SaveBlock *block) {
    return reinterpret_cast<SaveBlock **>(block->unknown10)[0];
}
inline SaveBlock *&SaveBlock_Right(SaveBlock *block) {
    return reinterpret_cast<SaveBlock **>(block->unknown10)[1];
}
