// Independent reconstruction of GOG 2.1.0.46 DKREIGN.EXE [0x65b70, 0x65d2b)
// (443 bytes), Saveblk.c. Replaces provisional @provisional_visit_65b70@4.
//
// Inserts a SaveTreeNode into the save red-black tree keyed by id.number
// (bits 0..19 of offset +0x4). The inlined loop-body 4-node split reproduces
// the retail Saveblk.c behavior of comparing node->data pointers (+0x0)
// during in-loop rebalancing while the post-insert call to SaveBlock_SplitById
// (RVA 0x65ab0) rebalances by id.number.
// VC4.2 i386 bitfield layout and pointer ordering are required.

#include "save_tree_node.h"

extern "C" {

extern SaveTreeNode *g_saveTreeHead;
extern SaveTreeNode *g_saveTreeNil;
extern unsigned g_saveTreeCount;

void __fastcall SaveBlock_SplitById(
    SaveTreeNode *block,
    SaveTreeNode *gg,
    SaveTreeNode *g,
    SaveTreeNode *p,
    SaveTreeNode *x);

static inline SaveTreeNode *SaveBlock_RotateData(SaveTreeNode *block, SaveTreeNode *parent)
{
    SaveTreeNode *child, *grandchild;
    if (parent->data > block->data) child = parent->left;
    else child = parent->right;
    if (child->data > block->data) {
        grandchild = child->left;
        child->left = grandchild->right;
        grandchild->right = child;
    } else {
        grandchild = child->right;
        child->right = grandchild->left;
        grandchild->left = child;
    }
    if (parent->data > block->data) parent->left = grandchild;
    else parent->right = grandchild;
    return grandchild;
}

static inline SaveTreeNode *SaveBlock_SplitData(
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
        if ((p->data > block->data) != (g->data > block->data)) {
            SaveBlock_RotateData(block, g);
        }
        x = SaveBlock_RotateData(block, gg);
        x->color = 0;
    }
    g_saveTreeHead->right->color = 0;
    return x;
}

SaveTreeNode *__fastcall SaveBlock_IndexById(SaveTreeNode *block)
{
    SaveTreeNode *x, *p, *g, *gg;
    block->color = 0;
    p = g = x = g_saveTreeHead;
    do {
        gg = g;
        g = p;
        p = x;
        if (x->id.number > block->id.number) x = x->left;
        else x = x->right;
        if (x->left->color && x->right->color) {
            x = SaveBlock_SplitData(block, gg, g, p, x);
        }
    } while (g_saveTreeNil != x);
    block->right = g_saveTreeNil;
    block->left = g_saveTreeNil;
    if (p->id.number > block->id.number) p->left = block;
    else p->right = block;
    /* Retail keeps x == nil here; assigning x = block changes behavior. */
    SaveBlock_SplitById(block, gg, g, p, x);
    ++g_saveTreeCount;
    return block;
}

}
