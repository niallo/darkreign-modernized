// RVA 0x1ac8a0, size 0x96 (150 bytes; padded to 0x1ac940).
// Provenance: queue symbol provisional_sub_1ac8a0.
// Semantic identity: UiTree scalar deleting destructor (??_GUiTree@@UAEPAXI@Z).
// Sets vtable to g_tiWindowBaseVtable (0x1b3850), clears all root nodes via
// inlined DeleteNode (calling UiTree::DeleteNode at 0x1ac740 for children),
// optionally frees this via operator delete (0xdcce0) when (flags & 1) != 0,
// and returns this.

extern "C" {
extern void *g_tiWindowBaseVtable;
}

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
    void *ScalarDeletingDestructor(unsigned int flags);
};

void *UiTree::ScalarDeletingDestructor(unsigned int flags) {
    vtable = &g_tiWindowBaseVtable;

    while (root != 0) {
        UiTreeNode *node = root;
        if (node == 0) {
            break;
        }

        int ok = 1;
        while (node->firstChild != 0) {
            if (!DeleteNode(node->firstChild)) {
                ok = 0;
                break;
            }
        }
        if (!ok) {
            continue;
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

        if (found) {
            delete node;
            count--;
        }
    }

    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
