// GOG 2.1.0.46 DKREIGN.EXE RVA [0x65680, 0x65780).
// Queue provenance: provisional_sub_65680. Semantic name inferred from
// Saveblk.c callers; original standalone name remains unknown.
// Requires pinned VC4.2 i386 bitfield layout and unsigned pointer ordering.
#include "save_tree_node.h"

extern "C" {
extern SaveTreeNode *g_saveTreeHead;

// Reload pointer keys after writes: tree nodes may alias.
static inline SaveTreeNode *SaveBlock_RotateData(SaveTreeNode *block,
                                               SaveTreeNode *parent)
{
    SaveTreeNode *child, *promoted;
    if (parent->data > block->data) child = parent->left;
    else child = parent->right;
    if (child->data > block->data) {
        promoted = child->left;
        child->left = promoted->right;
        promoted->right = child;
    } else {
        promoted = child->right;
        child->right = promoted->left;
        promoted->left = child;
    }
    if (parent->data > block->data) parent->left = promoted;
    else parent->right = promoted;
    return promoted;
}

void __fastcall SaveBlock_SplitByData(SaveTreeNode *block,
                                    SaveTreeNode *greatGrandparent,
                                    SaveTreeNode *grandparent,
                                    SaveTreeNode *parent,
                                    SaveTreeNode *node)
{
    node->color = 1;
    node->left->color = 0;
    node->right->color = 0;
    if (parent->color) {
        grandparent->color = 1;
        if ((parent->data > block->data) !=
            (grandparent->data > block->data)) {
            SaveBlock_RotateData(block, grandparent);
        }
        node = SaveBlock_RotateData(block, greatGrandparent);
        node->color = 0;
    }
    g_saveTreeHead->right->color = 0;
}
}
