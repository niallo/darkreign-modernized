// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA [0x1b0e00, 0x1b0e7d) (125 bytes).
// Queue symbol: provisional_sub_1b0e00
// UiTree::RemoveNode: notifies virtual slot +0x7c before removing a node,
// recursively deletes its children via UiTree::DeleteNode, unlinks the node
// from its parent or root list, deletes it, and decrements the tree node count.

struct UiTreeNode {
    virtual ~UiTreeNode();
    UiTreeNode *nextSibling;
    UiTreeNode *firstChild;
    UiTreeNode *parent;
};

struct UiTree {
    UiTreeNode *root;
    int count;

    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot0A();
    virtual void VSlot0B();
    virtual void VSlot0C();
    virtual void VSlot0D();
    virtual void VSlot0E();
    virtual void VSlot0F();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot1A();
    virtual void VSlot1B();
    virtual void VSlot1C();
    virtual void VSlot1D();
    virtual void VSlot1E();
    virtual void OnBeforeRemoveNode(UiTreeNode *node);

    int DeleteNode(UiTreeNode *node);
    void RemoveNode(UiTreeNode *node);
};

void UiTree::RemoveNode(UiTreeNode *node) {
    if (node == 0) {
        return;
    }

    OnBeforeRemoveNode(node);

    if (node == 0) {
        return;
    }

    while (node->firstChild != 0) {
        if (!DeleteNode(node->firstChild)) {
            return;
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
        return;
    }

    delete node;
    count--;
}
