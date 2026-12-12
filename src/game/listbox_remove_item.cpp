// GOG 2.1.0.46 DKREIGN.EXE RVA [0x35950, 0x359c2) (114 B), Slist.c.
// Queue/existing binding: @ListBox_RemoveItem@8.
#include "genllist_types.h"

struct SlistItem {
    char *text;
    void *data;
    int itemId;
    int selected;
};

typedef void (__fastcall *SlistRemoveCallback)(char *, void *, int);

struct Slist {
    GenList *items;


    int left, top, right, bottom, flags, font, selectedFont;
    int columns, columnWidth, itemHeight, defaultColumnWidth;
    int selectedPos, scrollX, scrollY, bgColor, selectedBgColor;
    void *drawFn;
    SlistRemoveCallback removeFn;
    SlistItem *selectedItem;
};

extern "C" {
void __fastcall Game_FreeSlot(void *);
void __fastcall GLL_SetPosition(GenList *, int);
SlistItem *__fastcall provisional_sub_6a7a0(GenList *);
int __fastcall Slist_Scroll(Slist *, int, int);
}

// RVA 0x35950. Deliberately preserves both frees, including the unusual
// first call with the item pointer itself followed by the local slot address.
extern "C" void __fastcall ListBox_RemoveItem(Slist *list, int index)
{
    SlistItem *item;
    if (list->items->count > index) {
        GLL_SetPosition(list->items, index + 1);
        item = provisional_sub_6a7a0(list->items);
        if (list->removeFn)
            list->removeFn(item->text, item->data, item->itemId);
        Game_FreeSlot(item);
        Game_FreeSlot(&item);
        if (list->selectedPos - index == 1) {
            list->selectedPos = 0;
            list->selectedItem = 0;
        }
        Slist_Scroll(list, 0, 0);
    }
}
