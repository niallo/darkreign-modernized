// Retail RVA: 0x1a00a0 (39 bytes, [0x1a00a0, 0x1a00c7))
// Provisional queue symbol: provisional_sub_1a00a0
// Semantic role: Recursively marks child UiControls and this control dirty (flag 0x200).

class UiControl {
public:
    void* vtable;
    UiControl* nextSibling;
    UiControl* firstChild;
    int reserved[6];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_36_0[8];
#endif
    unsigned int flags;

    void MarkDirtyRecursive(void);
};

void UiControl::MarkDirtyRecursive(void) {
    for (UiControl* child = this->firstChild; child != 0; child = child->nextSibling) {
        child->MarkDirtyRecursive();
    }
    this->flags |= 0x200;
}
