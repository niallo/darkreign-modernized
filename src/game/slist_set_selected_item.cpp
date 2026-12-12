// GOG 2.1.0.46 DKREIGN.EXE RVA [0x35750, 0x3580c) (188 bytes).
// Retail source unit: D:\Dev\Projects\DarkReign\Slist.c.
// Semantic symbol: Slist_SetSelectedItem (@Slist_SetSelectedItem@20).
//
// Updates the currently selected SlistItem's text, user data, itemId, and width.
// If no item is selected, returns 0. If a delete callback is registered and the
// user data pointer changes, invokes the delete callback on the previous item
// fields before replacing them. When no custom draw callback is registered,
// measures the new text with both normal and selected fonts and takes the
// maximum width; otherwise uses the caller-supplied width. Updates the list's
// defaultColumnWidth if the new item width exceeds it. Returns 1 on success.

#include "genllist_types.h"

#define SLIST_MAX(a, b) ((a) > (b) ? (a) : (b))

struct SlistItem {
    char *text;    // +0x00
    void *data;    // +0x04
    int itemId;    // +0x08
    int selected;  // +0x0c
    int width;     // +0x10
};

typedef void (__fastcall *SlistDeleteCallback)(char *text, void *data, int itemId);

struct Slist {
    GenList *items;               // +0x00
    int left;                     // +0x04
    int top;                      // +0x08
    int right;                    // +0x0c
    int bottom;                   // +0x10
    int flags;                    // +0x14
    int font;                     // +0x18
    int selectedFont;             // +0x1c
    int columns;                  // +0x20
    int columnWidth;              // +0x24
    int itemHeight;               // +0x28
    int defaultColumnWidth;       // +0x2c
    int selectedPos;              // +0x30
    int scrollX;                  // +0x34
    int scrollY;                  // +0x38
    int bgColor;                  // +0x3c
    int selectedBgColor;          // +0x40
    void *drawFn;                 // +0x44
    SlistDeleteCallback deleteFn; // +0x48
    SlistItem *selectedItem;      // +0x4c
};

extern "C" {
char *__fastcall Game_DuplicateString(const char *text);         // RVA 0x262a0
void __fastcall Game_FreeSlot(void *slot);                       // RVA 0x262e0
int __fastcall Font_MeasureText(const char *text, int fontIndex); // RVA 0x5a6b0
}

extern "C" int __fastcall Slist_SetSelectedItem(Slist *list,
                                                const char *text,
                                                void *data,
                                                int itemId,
                                                int width)
{
    int itemWidth;

    if (!list->selectedItem) {
        return 0;
    }

    if (list->deleteFn && data != list->selectedItem->data) {
        list->deleteFn(list->selectedItem->text,
                       list->selectedItem->data,
                       list->selectedItem->itemId);
    }

    if (list->selectedItem->text) {
        Game_FreeSlot(&list->selectedItem->text);
    }

    list->selectedItem->text = Game_DuplicateString(text);
    list->selectedItem->data = data;
    list->selectedItem->itemId = itemId;

    if (!list->drawFn) {
        itemWidth = SLIST_MAX(
            Font_MeasureText(list->selectedItem->text, list->font),
            Font_MeasureText(list->selectedItem->text, list->selectedFont));
    } else {
        itemWidth = width;
    }

    list->selectedItem->width = itemWidth;
    if (list->defaultColumnWidth < itemWidth) {
        list->defaultColumnWidth = itemWidth;
    }

    return 1;
}
