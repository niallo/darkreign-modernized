// GOG 2.1.0.46 DKREIGN.EXE RVA [0x1af720,0x1af872).
// Prior discovery name: provisional_sub_1af720. Original class name unknown.
// Evidence-local layout declarations: no shared UI layout header exists yet.
// These declarations must be reconciled with the UI owners before adoption.
extern "C" const void *pointDispatch[]; // TiPoint table, RVA 0x1b26a8

struct UiPoint {
    const void **vtable;
    int x, y;
    UiPoint(int px, int py) : vtable(pointDispatch), x(px), y(py) {}
};

struct UiBounds {
    const void **vtable;
    int x, y, width, height;
};

struct UiImage {
    unsigned char unreviewedHeader[0x20];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_32_0[8];
#endif
    void *bitmap;
    unsigned flags;

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_40_1[4];
#endif
    unsigned char unreviewedTail[8];
    void Draw(int x, int y); // RVA 0x1a6ff0, canonical legacy draw binding
};

struct UiListItem {
    virtual void ReservedSlotZero() = 0;
    virtual void ReservedSlotOne() = 0;
    virtual void Draw(UiPoint *position, UiBounds *bounds, int state) = 0;
    unsigned char unreviewedItemFields[0x18];
    int height; // +0x1c, semantic inferred from vertical centering
};

extern "C" void __fastcall Ui_DrawButtonFace(
    int left, int top, int right, int bottom, int selected, int highlighted);
// RVA 0x1a8af0; ECX/EDX + four stack arguments, RET 16.
extern "C" void __fastcall Ui_DrawBeveledRect(
    int left, int top, int right, int bottom, int style, int fill);
// RVA 0x1a89a0; ECX/EDX + four stack arguments, RET 16.

class UiSelectionList {
public:
    void *vtable;
    unsigned char unreviewedBaseFields[0x20];
    unsigned controlFlags;                  // +0x24
    unsigned char unreviewedListFields[0x7c];// +0x28..+0xa3
    UiImage normalImage;                    // +0xa4
    UiImage highlightedImage;               // +0xd4
    UiImage selectedImage;                  // +0x104
    UiImage selectedHighlightedImage;       // +0x134
    unsigned selectionFlags;                // +0x164, bit 0 selects/open
    UiBounds faceBounds;                    // +0x168
    UiBounds listBounds;                    // +0x17c
    UiListItem *selectedItem;               // +0x190

    void Draw(int unusedArgument);
    void DrawItems(int drawArgument);        // RVA 0x1a0f70, __thiscall RET 4
};

void UiSelectionList::Draw(int /*unusedArgument*/) {
    if (!(controlFlags & 0x2000) || !(controlFlags & 0x200))
        return;

    int selected = selectionFlags & 1;
    unsigned highlighted = controlFlags & 0x400;
    UiImage *image;
    if (!selected)
        image = highlighted ? &highlightedImage : &normalImage;
    else
        image = highlighted ? &selectedHighlightedImage : &selectedImage;

    if (!image->bitmap && !(image->flags & 2)) {
        Ui_DrawButtonFace(faceBounds.x, faceBounds.y,
            faceBounds.x + faceBounds.width, faceBounds.y + faceBounds.height,
            selected, highlighted != 0);
    } else {
        image->Draw(faceBounds.x, faceBounds.y);
    }

    if (selectedItem) {
        // VC4.2 signed division by two rounds toward zero, including negatives.
        int centeredY = faceBounds.height / 2 - selectedItem->height / 2;
        UiPoint position(0, centeredY);
        int state = ((selectionFlags & 1) * 2) | ((controlFlags & 0x400) >> 10) | 4;
        selectedItem->Draw(&position, &faceBounds, state);
    }

    // Reload after external drawing; callees may change the control state/bounds.
    if (selectionFlags & 1) {
        Ui_DrawBeveledRect(listBounds.x - 2, listBounds.y - 2,
            listBounds.x + listBounds.width + 2,
            listBounds.y + listBounds.height + 2, 2, 1);
        DrawItems(0);
    }
}
