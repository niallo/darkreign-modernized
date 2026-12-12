// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a0d60, 0x1a0eca) (362 bytes).
// Provisional symbol: provisional_sub_1a0d60 (UiListBase vtable slot +0x3c at
// 0x1b31b4, 0x1b3414, 0x1b39bc, 0x1b3a3c).
// External data bindings:
//   - _menuBoundsTable (0x1b2780, addr32 at 0x1a0d78)
//   - _editMemberTable (0x1b26a8, addr32 at 0x1a0d9d, 0x1a0e28, 0x1a0e7c)

extern "C" {
extern const char rectMethods[];
extern const void *pointDispatch[];
}

struct UiBounds {
    const char *vtable;
    int x;
    int y;
    int width;
    int height;

    UiBounds(const UiBounds *other)
        : vtable(rectMethods),
          x(other->x),
          y(other->y),
          width(other->width),
          height(other->height) {}
};

struct UiPoint {
    const void **vtable;
    int x;
    int y;

    UiPoint() : vtable(pointDispatch) {}
    UiPoint(int px, int py) : vtable(pointDispatch), x(px), y(py) {}
};

struct UiListItem {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void draw(UiPoint *pos, UiBounds *clipBounds, int stateFlags) = 0; // +0x08

    UiListItem *next; // +0x04
};

struct UiWidgetHead {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void drawItem(void *surface, int itemIndex); // +0x3c
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void clearCellBackground(UiPoint *startPos, UiPoint *endPos); // +0x70

    int headReserved04;
    int headReserved08;
    int headReserved0c;
};

enum UiListFlag {
    UI_LIST_CLEAR_CELL = 0x0100
};

enum UiListItemState {
    UI_ITEM_HOVERED  = 0x01,
    UI_ITEM_SELECTED = 0x02
};

struct UiListBase : public UiWidgetHead, public UiBounds {
    int baseReserved24[9];        // +0x24..+0x47
    unsigned int listFlags;       // +0x48
    int baseReserved4c;           // +0x4c
    int selectedIndex;            // +0x50
    int hoverIndex;               // +0x54
    int columnCount;              // +0x58
    int baseReserved5c;           // +0x5c
    int scrollX;                  // +0x60
    int scrollY;                  // +0x64
    int baseReserved68[4];        // +0x68..+0x77
    int cellWidth;                // +0x78
    int cellHeight;               // +0x7c
    int baseReserved80[5];        // +0x80..+0x93
    UiListItem *itemListHead;     // +0x94
    int baseReserved98[2];        // +0x98..+0x9f
    UiListItem *emptyItem;        // +0xa0

    virtual void drawItem(void *surface, int itemIndex);
};

void UiListBase::drawItem(void *surface, int itemIndex) {
    UiBounds clipBounds(static_cast<const UiBounds *>(this));
    UiPoint itemPos;
    int itemX = (itemIndex % columnCount) * cellWidth - scrollX;
    int itemY = (itemIndex / columnCount) * cellHeight - scrollY;
    if (itemX < width && itemY < height) {
        itemPos.x = itemX;
        itemPos.y = itemY;

        int remaining = itemIndex;
        UiListItem *item = itemListHead;
        while (item && remaining) {
            item = item->next;
            remaining--;
        }

        int stateFlags = ((selectedIndex == itemIndex) ? UI_ITEM_SELECTED : 0)
                       + ((hoverIndex == itemIndex) ? UI_ITEM_HOVERED : 0);

        if (listFlags & UI_LIST_CLEAR_CELL) {
            UiPoint endPos(x + itemX + cellWidth, y + itemY + cellHeight);
            if (endPos.x > x + width) {
                endPos.x = x + width;
            }
            if (endPos.y > y + height) {
                endPos.y = y + height;
            }
            UiPoint startPos(itemX + x, itemY + y);
            clearCellBackground(&startPos, &endPos);
        }

        if (item) {
            item->draw(&itemPos, &clipBounds, stateFlags);
        } else if (emptyItem) {
            emptyItem->draw(&itemPos, &clipBounds, stateFlags);
        }
    }
}
