// GOG 2.1.0.46 DKREIGN.EXE RVA [0x35810, 0x35883) (115 B), Slist.c.
// Queue/existing binding: @ListBox_SetSelectedIndex@8.
#include "genllist_types.h"

struct ListBoxItem {
    int reserved00[3];
    int selected;
};

// Slist.c listbox view, distinct from the C++ UIListBox class.
struct ListBox {
    GenList *items;
    int reserved04[11];
    int selectedPosition; // +0x30, one based; zero means no selection
    int reserved34[6];
    ListBoxItem *selectedItem; // +0x4c
};

extern "C" {
void __fastcall provisional_sub_6ac30(GenList *list);
void __fastcall provisional_sub_6ae90(GenList *list);
ListBoxItem *__fastcall GLL_GetCurrentReference(GenList *list);

int __fastcall ListBox_SetSelectedIndex(ListBox *list, int index) {
    int found = 0;
    list->selectedPosition = 0;
    list->selectedItem = 0;
    provisional_sub_6ac30(list->items);
    while (!GLL_OffRight(list->items)) {
        ListBoxItem *item = GLL_GetCurrentReference(list->items);
        if (list->items->pos - index == 1) {
            list->selectedPosition = index + 1;
            list->selectedItem = item;
            item->selected = 1;
            found = 1;
        } else {
            item->selected = 0;
        }
        provisional_sub_6ae90(list->items);
    }
    return found;
}
}
