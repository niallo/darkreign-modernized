// GOG 2.1.0.46 DKREIGN.EXE RVA [0x1b0030, 0x1b00a8) (120 B).
// Queue provisional_sub_1b0030; existing ?CloseWindow@TiWindow@@QAEXXZ.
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

struct TiWindow : UiTree {
    void CloseWindow();
};

void TiWindow::CloseWindow()
{
    while (root) {
        UiTreeNode *node = root;
        if (!node) {
            break;
        }
        int childrenRemoved = 1;
        while (node->firstChild) {
            if (!DeleteNode(node->firstChild)) {
                childrenRemoved = 0;
                break;
            }
        }
        if (childrenRemoved) {
            UiTreeNode **link = node->parent ? &node->parent->firstChild : &root;
            int found = 0;
            while (*link) {
                if (*link == node) {
                    *link = node->nextSibling;
                    found = 1;
                    break;
                }
                link = &(*link)->nextSibling;
            }
            if (found) {
                if (node) {
                    delete node;
                }
                --count;
            }
        }
    }
}
