// Independent reconstruction of GOG 2.1.0.46 DKREIGN.EXE [0x65ab0, 0x65b61)
// (177 bytes), Saveblk.c (@SaveBlock_SplitById@20).
//
// Splits a 4-node and rebalances the id-keyed save red-black tree by
// id.number (bits 0..19 of offset +0x4).
// VC4.2 i386 bitfield layout is required.

#include "save_tree_node.h"

extern "C" {

extern SaveTreeNode *g_saveTreeHead;

SaveTreeNode *__fastcall SaveBlock_RotateById(SaveTreeNode *block, SaveTreeNode *parent);

SaveTreeNode *__fastcall SaveBlock_SplitById(
    SaveTreeNode *block,
    SaveTreeNode *gg,
    SaveTreeNode *g,
    SaveTreeNode *p,
    SaveTreeNode *x)
{
    x->color = 1;
    x->left->color = 0;
    x->right->color = 0;
    if (p->color) {
        g->color = 1;
        if ((g->id.number > block->id.number) != (p->id.number > block->id.number)) {
            SaveBlock_RotateById(block, g);
        }
        x = SaveBlock_RotateById(block, gg);
        x->color = 0;
    }
    g_saveTreeHead->right->color = 0;
    return x;
}

}
