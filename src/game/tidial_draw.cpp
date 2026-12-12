// Recovered from GOG 2.1.0.46 DKREIGN.EXE span 0x1acfe0..0x1ad14c (364 bytes).
// Provisional symbol: provisional_sub_1acfe0
// Semantic identity: TiDial::Draw(int) — IfTactics level/dial gauge control draw method
// (vtable entry at file offset 0x1b1e80; adjacent method at 0x1ad3d0 formats "Level=%d"
// from *(int *)(this + 0x108); class sits alphabetically between TiDesktop.cpp and TiEdit.cpp;
// exact original class name remains provisional).

extern "C" {
extern const void *pointDispatch[]; // RVA 0x1b26a8 (TiPoint vtable)
}

struct TiPoint {
    const void **vtable; // +0x00 (RVA 0x1b26a8)
    int x;               // +0x04
    int y;               // +0x08

    TiPoint() {
        vtable = pointDispatch;
    }

    void set(int px, int py) {
        x = px;
        y = py;
    }

    TiPoint(int px, int py) {
        vtable = pointDispatch;
        x = px;
        y = py;
    }
};

struct ProvisionalImage_1a6ff0 {
    unsigned char header[0x0c]; // +0x00..+0x0b
    int width;                  // +0x0c (image3 +0xe4)
    int height;                 // +0x10 (image3 +0xe8)
    unsigned char mid[0x0c];    // +0x14..+0x1f
    void *bitmap;               // +0x20
    unsigned int flags;         // +0x24 (bit 0x2 = ready/valid without bitmap)
    unsigned char tail[0x08];   // +0x28..+0x2f (total size 0x30)

    int hasImage() const {
        return bitmap != 0 || (flags & 2) != 0;
    }

    // Bound at RVA 0x1a6ff0 (?draw@ProvisionalImage_1a6ff0@@QAEXHH@Z, __thiscall, ret 0x8)
    void draw(int drawX, int drawY);

    // Unbound callee at RVA 0x1a71c0 (__thiscall, ret 0xc)
    void drawSubRect(const TiPoint *destPos, const TiPoint *srcSize, const TiPoint *srcOffset);
};

struct TiNode {
    void *vtable;       // +0x00
    void *next;         // +0x04
    void *children;     // +0x08
    unsigned int node0c;// +0x0c
};

class TiControl : public TiNode, public TiPoint {
public:


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_28_0[4];
#endif
    int width;                      // +0x1c
    int height;                     // +0x20
    unsigned int controlFlags;      // +0x24 (bit 0x1000 = active/enabled, bit 0x400 = highlighted)
    unsigned char controlRest[0x20];// +0x28..+0x47

    // Unbound base callee at RVA 0x19ffb0 (__thiscall, ret 0x4)
    void Draw(int drawArg);
};

class TiDial : public TiControl {
public:
    ProvisionalImage_1a6ff0 inactiveImage;  // +0x48..+0x77
    ProvisionalImage_1a6ff0 highlightImage; // +0x78..+0xa7
    ProvisionalImage_1a6ff0 activeImage;    // +0xa8..+0xd7
    ProvisionalImage_1a6ff0 fillImage;      // +0xd8..+0x107
    int *levelPtr;                          // +0x108
    int field10c;                           // +0x10c
    int baseLevel;                          // +0x110
    int field114;                           // +0x114
    int field118;                           // +0x118
    int fillOriginX;                        // +0x11c
    int fillOriginY;                        // +0x120
    int field124;                           // +0x124
    int stepX;                              // +0x128
    int stepY;                              // +0x12c

    void Draw(int drawArg);
};

void TiDial::Draw(int drawArg) {
    if (inactiveImage.hasImage() &&
        highlightImage.hasImage() &&
        activeImage.hasImage() &&
        width != 0 &&
        height != 0) {
        if ((controlFlags & 0x1000) != 0) {
            TiPoint destPos;
            const TiPoint *basePos = static_cast<const TiPoint *>(this);
            int level = *levelPtr;
            destPos.set(
                level * stepX + basePos->x + fillOriginX,
                level * stepY + basePos->y + fillOriginY);
            activeImage.draw(x, y);
            if (fillImage.hasImage()) {
                TiPoint srcSize(fillImage.width, fillImage.height);
                int delta = *levelPtr - baseLevel;
                TiPoint srcOffset(delta * stepX, delta * stepY);
                fillImage.drawSubRect(&destPos, &srcSize, &srcOffset);
            }
        } else if ((controlFlags & 0x400) != 0) {
            highlightImage.draw(x, y);
        } else {
            inactiveImage.draw(x, y);
        }
    }
    TiControl::Draw(drawArg);
}
