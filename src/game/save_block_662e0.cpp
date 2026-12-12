// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0x662e0, 0x66369) (137 bytes).
// Recursive in-order traversal of Saveblk's red-black tree that assigns
// sequential 20-bit SaveId numbers, copies the 8-bit node tag into id.type,
// sets the 4-bit marker to 15, and tracks current/maximum traversal depth.
// Bitfield layout and raw-storage aliasing are pinned to VC4.2 i386.
#include "save_tree_node.h"

extern "C" {
extern SaveBlock *g_saveTreeNil;
extern int g_saveTreeDepth;
extern int g_saveTreeMaxDepth;
extern unsigned g_saveWord2356e0;
}

extern "C" void __fastcall SaveBlock_AssignNodeIds(SaveTreeNode *node) {
    ++g_saveTreeDepth;
    if (g_saveTreeDepth > g_saveTreeMaxDepth)
        g_saveTreeMaxDepth = g_saveTreeDepth;
    if (node != reinterpret_cast<SaveTreeNode *>(g_saveTreeNil)) {
        SaveBlock_AssignNodeIds(node->left);
        node->id.number = g_saveWord2356e0;
        ++g_saveWord2356e0;
        node->id.type = node->tag;
        node->id.marker = 15;
        SaveBlock_AssignNodeIds(node->right);
    }
    --g_saveTreeDepth;
}
