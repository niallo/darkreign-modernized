// Retail provenance: RVA 0x1a1e90, size 83 B (queue symbol: provisional_sub_1a1e90)

struct UiScrollPoint {
    int reserved;
    int x;
    int y;
};

class UiScrollList {
public:
    virtual void vslot_00();
    virtual void vslot_01();
    virtual void vslot_02();
    virtual void vslot_03();
    virtual void vslot_04();
    virtual void vslot_05();
    virtual void vslot_06();
    virtual void vslot_07();
    virtual void vslot_08();
    virtual void vslot_09();
    virtual void vslot_10();
    virtual void vslot_11();
    virtual void vslot_12();
    virtual void vslot_13();
    virtual void vslot_14();
    virtual void vslot_15();
    virtual void vslot_16();
    virtual void vslot_17();
    virtual void vslot_18();
    virtual void vslot_19();
    virtual void vslot_20();
    virtual void vslot_21();
    virtual void vslot_22();
    virtual void OnScrollChanged(); // vtable+0x5c

    char pad_04[0x1c];
    int viewportHeight; // +0x20
    unsigned int flags; // +0x24
    char pad_28[0x30];
    int columns;        // +0x58
    int pad_5c;
    int scrollX;        // +0x60
    int scrollY;        // +0x64
    char pad_68[0x14];
    int rowHeight;      // +0x7c
    char pad_80[0x1c];
    int itemCount;      // +0x9c

    void SetScrollPosition(const UiScrollPoint* pos);
};

void UiScrollList::SetScrollPosition(const UiScrollPoint* pos)
{
    scrollX = pos->x;
    int height = viewportHeight;
    int targetY = pos->y;
    int maxY = (itemCount / columns) * rowHeight - height;
    scrollY = targetY;
    if (maxY < targetY) {
        scrollY = maxY;
        if (maxY < 0) {
            scrollY = 0;
        }
        flags |= 0x200;
    }
    flags |= 0x200;
    OnScrollChanged();
}
