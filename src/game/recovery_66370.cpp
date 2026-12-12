/*
 * Recovery unit for retail RVA 0x66370 (71 bytes, [0x66370, 0x663b7)).
 * Queue symbol: @SaveBlock_MeasureDepth@4
 */

struct SaveTreeNode {
    int pad00;
    int pad04;
    int pad08;
    int pad0c;

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[8];
#endif
    SaveTreeNode *left;
    SaveTreeNode *right;
};

extern "C" {
extern int g_saveTreeDepth;
extern int g_saveTreeMaxDepth;
extern SaveTreeNode *g_saveTreeNil;

void __fastcall SaveBlock_MeasureDepth(SaveTreeNode *node);
}

void __fastcall SaveBlock_MeasureDepth(SaveTreeNode *node) {
    g_saveTreeDepth++;
    if (g_saveTreeMaxDepth < g_saveTreeDepth) {
        g_saveTreeMaxDepth = g_saveTreeDepth;
    }
    if (node != 0 && g_saveTreeNil != node) {
        SaveBlock_MeasureDepth(node->left);
        SaveBlock_MeasureDepth(node->right);
    }
    g_saveTreeDepth--;
}
