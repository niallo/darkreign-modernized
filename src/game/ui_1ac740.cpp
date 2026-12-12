// GOG 2.1.0.46 DKREIGN.EXE RVA 0x1ac740 (138 retail bytes), formerly provisional_sub_1ac740.
// Semantic identity derived from sibling UiTree::InsertChild (RVA 0xe6260, src/editor_tree_insert_child.cpp)
// and callers at 0x1ac6e3, 0x1ac8c7, 0x1b004e, 0x1b0e22 (UiTree destructors / clear routines).
// Recursively deletes a UiTreeNode's children, unlinks the node from its parent or root list,
// invokes its virtual deleting destructor, and decrements the tree node count.

struct UiTreeNode {
    virtual ~UiTreeNode();
    UiTreeNode *nextSibling;
    UiTreeNode *firstChild;
    UiTreeNode *parent;
};

struct UiTree {
    void *vtable;
    UiTreeNode *root;
    int count;

    int DeleteNode(UiTreeNode *node);
};

int UiTree::DeleteNode(UiTreeNode *node) {
    if (node == 0) {
        return 0;
    }

    while (node->firstChild != 0) {
        if (!DeleteNode(node->firstChild)) {
            return 0;
        }
    }

    UiTreeNode **link;
    if (node->parent == 0) {
        link = &root;
    } else {
        link = &node->parent->firstChild;
    }

    int found = 0;
    while (*link != 0) {
        if (*link == node) {
            *link = node->nextSibling;
            found = 1;
            break;
        }
        link = &(*link)->nextSibling;
    }

    if (!found) {
        return 0;
    }

    delete node;
    count--;
    return 1;
}
