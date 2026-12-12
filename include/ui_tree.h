#ifndef DR_UI_TREE_H
#define DR_UI_TREE_H

// Shared UI tree view, GOG 2.1.0.46 DKREIGN.EXE.
// InsertChild (RVA 0xe6260), DeleteNode (0x1ac740) and TiWindow::CloseWindow
// (0x1b0030) independently use these links and the tree node count.
// TiWindowBase's destructor at 0x1ac6c0 uses the same offsets; this does not
// establish a C++ inheritance or original class-name identity for that owner.
struct UiTreeNode {
    virtual ~UiTreeNode();
    UiTreeNode *nextSibling; // +0x04
    UiTreeNode *firstChild;  // +0x08
    UiTreeNode *parent;      // +0x0c
};

struct UiTree {
    void *vtable;     // +0x00: explicit table pointer in the admitted view
    UiTreeNode *root; // +0x04
    int count;        // +0x08: incremented on insert, decremented on deletion

    void InsertChild(UiTreeNode *child, UiTreeNode *parent);
    int DeleteNode(UiTreeNode *node);
};

#endif // DR_UI_TREE_H
