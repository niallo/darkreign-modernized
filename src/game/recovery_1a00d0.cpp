// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x1a00d0, 0x1a0142) (114 bytes).
// Queue symbol: provisional_sub_1a00d0 -> semantic name: UiControl::FindControlAtPoint.
// Compiler profile: vc42-squad.
//
// Walks child controls starting at this->firstChild. For the first child whose
// bounding rect [x, x + width) x [y, y + height) contains (pt->x, pt->y) and
// whose flags have bit 0x4000 set, delegates recursively via vtable slot 14
// (+0x38) and returns that result. If no child matches, returns this.

struct UiInputPoint {
    int reserved0;
    int x;
    int y;
};

class UiControl {
public:
    UiControl *nextSibling;   // +0x04
    UiControl *firstChild;    // +0x08
    int reserved0C;           // +0x0c
    int reserved10;           // +0x10

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_20_0[8];
#endif
    int x;                    // +0x14
    int y;                    // +0x18
    int width;                // +0x1c
    int height;               // +0x20
    unsigned int flags;       // +0x24

    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual UiControl *FindControlAtPoint(UiInputPoint *pt); // +0x38 (slot 14)
};

UiControl *UiControl::FindControlAtPoint(UiInputPoint *pt) {
    UiControl *child = this->firstChild;
    int found = 0;

    while (child != 0 && !found) {
        if (pt->x >= child->x &&
            child->x + child->width > pt->x &&
            pt->y >= child->y &&
            child->y + child->height > pt->y &&
            (child->flags & 0x4000) != 0) {
            found = 1;
            child = child->FindControlAtPoint(pt);
        } else {
            child = child->nextSibling;
        }
    }

    if (found) {
        return child;
    }
    return this;
}
