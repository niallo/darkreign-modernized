#pragma once
#include "save_reference.h"
// Typed view of the 0x1c-byte Saveblk tree nodes, identified by the initializer
// and resolver. The existing SaveBlock raw-storage view remains available to
// the save readers. Aliasing and bitfield layout are pinned to VC4.2 i386.
struct SaveTreeNode {
    void *data;
    SaveId id;
    unsigned size : 20;
    unsigned tag : 8;
    unsigned mode : 2;
    unsigned color : 2;
    SaveTreeNode *next;
    SaveTreeNode *left;
    SaveTreeNode *right;
    unsigned unknown18;
};
