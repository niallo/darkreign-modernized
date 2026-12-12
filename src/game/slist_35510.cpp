// GOG 2.1.0.46 DKREIGN.EXE RVA [0x35510, 0x355d5) (197 bytes).
// Queue symbol: @Slist_Scroll@12
#include "genllist_types.h"

struct SlistItem {
    char *text;    // +0x00
    void *data;    // +0x04
    int itemId;    // +0x08
    int selected;  // +0x0c
};

struct Slist {
    GenList *items;          // +0x00
    int left;                // +0x04
    int top;                 // +0x08
    int right;               // +0x0c
    int bottom;              // +0x10
    int flags;               // +0x14
    int scrollStepX;         // +0x18 (provisional; unused here)
    int scrollStepY;         // +0x1c (provisional; unused here)
    int columns;             // +0x20
    int columnWidth;         // +0x24
    int itemHeight;          // +0x28
    int defaultColumnWidth;  // +0x2c
    int selectedPos;         // +0x30
    int scrollX;             // +0x34
    int scrollY;             // +0x38
    int marginX;             // +0x3c (provisional; unused here)
    int marginY;             // +0x40 (provisional; unused here)
    void *drawFn;            // +0x44
    void *userData;          // +0x48
    SlistItem *selectedItem; // +0x4c
};

extern "C" int __fastcall Slist_Scroll(Slist *list, int dx, int dy)
{
    int oldScrollX = list->scrollX;
    int oldScrollY = list->scrollY;
    int rows;
    int maxScrollY;
    int colWidth;
    int maxScrollX;

    rows = (list->items->count + list->columns - 1) / list->columns;
    maxScrollY = rows * list->itemHeight - (list->bottom - list->top + 1);
    if (maxScrollY < 0) {
        maxScrollY = 0;
    }

    list->scrollY += dy;
    if (list->scrollY < 0) {
        list->scrollY = 0;
    }
    if (list->scrollY > maxScrollY) {
        list->scrollY = maxScrollY;
    }

    if (list->columns > 1) {
        colWidth = list->columnWidth ? list->columnWidth : list->defaultColumnWidth;
    } else {
        colWidth = list->columnWidth ? list->columnWidth : (list->right - list->left + 1);
    }

    maxScrollX = colWidth * list->columns - (list->right - list->left + 1);
    if (maxScrollX < 0) {
        maxScrollX = 0;
    }

    list->scrollX += dx;
    if (list->scrollX < 0) {
        list->scrollX = 0;
    }
    if (list->scrollX > maxScrollX) {
        list->scrollX = maxScrollX;
    }

    if (list->scrollY != oldScrollY || list->scrollX != oldScrollX) {
        return 1;
    }
    return 0;
}
