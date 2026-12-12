// GOG 2.1.0.46 DKREIGN.EXE RVA [0x65630, 0x65679) (73 bytes).
// Queue provenance: provisional_sub_65630.
// Semantic name: RedBlackTree_Rotate (original symbol name unresolved).
// Performs a single left or right rotation on a child of parent selected by keyPtr.

struct RedBlackTreeNode {
    unsigned int key;           // +0x00
    unsigned int pad04[3];      // +0x04 .. +0x0f
    RedBlackTreeNode *left;     // +0x10
    RedBlackTreeNode *right;    // +0x14
};

extern "C" RedBlackTreeNode * __fastcall RedBlackTree_Rotate(
    const unsigned int *keyPtr,
    RedBlackTreeNode *parent)
{
    RedBlackTreeNode *child;
    RedBlackTreeNode *rotated;

    if (*keyPtr < parent->key) {
        child = parent->left;
    } else {
        child = parent->right;
    }

    if (*keyPtr < child->key) {
        rotated = child->left;
        child->left = rotated->right;
        rotated->right = child;
    } else {
        rotated = child->right;
        child->right = rotated->left;
        rotated->left = child;
    }

    if (*keyPtr < parent->key) {
        parent->left = rotated;
    } else {
        parent->right = rotated;
    }

    return rotated;
}
