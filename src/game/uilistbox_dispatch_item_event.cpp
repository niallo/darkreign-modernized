// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1a13d0, 0x1a145b) (139 bytes)
// Bound symbol: ?DispatchItemEvent@UIListBox@@QAEXPAUUIListItem@@PAXH@Z
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Caller evidence:
// - 0x1a1460 (UIListBox::SelectHoveredItem) calls 0x1a13d0 at 0x1a1567 with
//   `this` in ECX, stack args (item, inputEvent, eventCode), callee cleanup
//   `ret 0xc`.

extern "C" {
extern const void *pointDispatch[];
}

struct UIBounds;

struct UIPoint {
    const void **vtable;
    int x;
    int y;

    UIPoint() : vtable(pointDispatch) {}
    void operator=(const UIPoint &other) {
        x = other.x;
        y = other.y;
    }
    void operator-=(const UIBounds &bounds);
};

struct UIBounds {
    const void *vtable;
    int x;
    int y;
    int width;
    int height;
};

inline void UIPoint::operator-=(const UIBounds &bounds) {
    x -= bounds.x;
    y -= bounds.y;
}

struct UIControlBase {
    virtual void VSlot00();
    int baseReserved04;
    int baseReserved08;
    int baseReserved0C;
};

struct UIListItem {
    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0C();
    virtual void VSlot10();
    virtual void OnItemEvent(UIPoint *localPos, int eventCode); // +0x14

    UIListItem *next;
};

class UIListBox : public UIControlBase, public UIBounds {
public:
    unsigned char pad24[0x2C];
    int selectedIndex;          // +0x50
    int hoverIndex;             // +0x54
    int columnCount;            // +0x58
    int reserved5C;             // +0x5C
    int scrollX;                // +0x60
    int scrollY;                // +0x64
    unsigned char pad68[0x10];
    int cellWidth;              // +0x78
    int cellHeight;             // +0x7C

    void DispatchItemEvent(UIListItem *item, void *inputEvent, int eventCode);
};

void UIListBox::DispatchItemEvent(UIListItem *item, void *inputEvent, int eventCode) {
    if (item == 0) {
        return;
    }

    UIPoint localPos;
    int cellX = (selectedIndex % columnCount) * cellWidth - scrollX;
    int cellY = (selectedIndex / columnCount) * cellHeight - scrollY;

    localPos = *(UIPoint *)inputEvent;
    UIBounds *bounds = this;
    localPos -= *bounds;
    localPos.x -= cellX;
    localPos.y -= cellY;

    item->OnItemEvent(&localPos, eventCode);
}
