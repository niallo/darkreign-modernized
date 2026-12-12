// GOG 2.1.0.46 DKREIGN.EXE RVA [0x34f60, 0x34fe0) (128 bytes).
// Queue symbol: @Slist_Clear@4
#include "genllist_types.h"

struct SlistItem {
    char *text;    // +0x00
    void *data;    // +0x04
    int itemId;    // +0x08
    int selected;  // +0x0c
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
void __fastcall provisional_sub_6ac30(GenList *list);  // RVA 0x6ac30
void *__fastcall provisional_sub_6a7a0(GenList *list); // RVA 0x6a7a0
void __fastcall Game_FreeSlot(void *slot);       // RVA 0x262e0
}

extern "C" void __fastcall Slist_Clear(Slist *list)
{
    SlistItem *item;
    int colWidth;

    provisional_sub_6ac30(list->items);
    while (!GLL_Empty(list->items)) {
        item = (SlistItem *)provisional_sub_6a7a0(list->items);
        if (list->deleteFn) {
            list->deleteFn(item->text, item->data, item->itemId);
        }
        Game_FreeSlot(&item->text);
        Game_FreeSlot(&item);
    }

    list->selectedPos = 0;
    list->scrollY = 0;
    list->scrollX = 0;
    list->selectedItem = 0;

    colWidth = (list->right - list->left + 1) / list->columns;
    list->defaultColumnWidth = (colWidth > list->columnWidth) ? colWidth : list->columnWidth;
}
