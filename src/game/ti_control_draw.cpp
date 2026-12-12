// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA [0x19ffb0, 0x19ffde), size 46 bytes.
// Queue / binding symbol: ?Draw@TiControl@@QAEXH@Z.
// If the control's visibility/active flag (bit 0x2000 at +0x24) is set, iterates
// its child linked list (head at +0x08, next pointer at +0x04) and invokes each
// child's virtual Draw method (vtable slot 8, offset +0x20) with `flags`.

struct TiControl {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void drawSelf(int flags); // +0x20

    TiControl *nextSibling;  // +0x04
    TiControl *firstChild;   // +0x08
    int reserved0c[6];       // +0x0c..+0x23


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_36_0[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_36_1[4];
#endif
    unsigned int flags;      // +0x24

    void Draw(int drawFlags);
};

void TiControl::Draw(int drawFlags) {
    if (flags & 0x2000) {
        for (TiControl *child = firstChild; child != 0; child = child->nextSibling) {
            child->drawSelf(drawFlags);
        }
    }
}
