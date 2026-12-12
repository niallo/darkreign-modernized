// GOG 2.1.0.46 DKREIGN.EXE RVA [0x35700, 0x35744) (68 bytes).
// Retail source unit: D:\Dev\Projects\DarkReign\Slist.c.
// Existing binding: @ListBox_GetSelectedItem@16.
//
// Returns the 0-based index (selectedPos - 1) of the currently selected item
// in an Slist, or -1 if no item is selected. When an item is selected, copies
// its text, user data, and itemId into any non-null output pointers.

#include "genllist_types.h"

struct SlistItem {
    char *text;    // +0x00
    void *data;    // +0x04
    int itemId;    // +0x08
    int selected;  // +0x0c
    int width;     // +0x10
};

struct Slist {
    GenList *items;          // +0x00
    int left;                // +0x04
    int top;                 // +0x08
    int right;               // +0x0c
    int bottom;              // +0x10
    int flags;               // +0x14
    int font;                // +0x18
    int selectedFont;        // +0x1c
    int columns;             // +0x20
    int columnWidth;         // +0x24
    int itemHeight;          // +0x28
    int defaultColumnWidth;  // +0x2c
    int selectedPos;         // +0x30
    int scrollX;             // +0x34
    int scrollY;             // +0x38
    int bgColor;             // +0x3c
    int selectedBgColor;     // +0x40
    void *drawFn;            // +0x44
    void *deleteFn;          // +0x48
    SlistItem *selectedItem; // +0x4c
};

extern "C" int __fastcall ListBox_GetSelectedItem(
    Slist *list,
    char **outText,
    void **outData,
    int *outItemId)
{
    if (!list->selectedItem) {
        return -1;
    }

    if (outText) {
        *outText = list->selectedItem->text;
    }
    if (outData) {
        *outData = list->selectedItem->data;
    }
    if (outItemId) {
        *outItemId = list->selectedItem->itemId;
    }

    return list->selectedPos - 1;
}
