// Lane-local declarations agree with src/uilistbase_draw_item.cpp.
// Shared header promotion is outside this lane authority. Unknown fields retained.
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
    int itemReserved08[6];
    unsigned int itemFlags; // +0x20: bit 4 requests redraw
};

struct TiControl {
    void Draw(int flags);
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
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_8_0[4];
#endif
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

struct UiListBase : public TiControl, public UiBounds {
    unsigned int widgetFlags;
    int baseReserved28[8];        // +0x24..+0x47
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
    void Draw(int flags);
};
