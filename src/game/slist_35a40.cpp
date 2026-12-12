// GOG 2.1.0.46 DKREIGN.EXE RVA [0x35a40, 0x35b2b) (235 bytes).
// Queue provenance: sub_35a40 (Slist/GLL list helper).
// Semantic name: Slist_GetItemAtPoint (original symbol name unresolved).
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

extern "C" {
void __fastcall GLL_SetPosition(GenList *list, int position); // RVA 0x6b110
void *__fastcall GLL_GetCurrentReference(GenList *list);           // RVA 0x6ab30
void __fastcall provisional_sub_6ac30(GenList *list);               // RVA 0x6ac30
void __fastcall provisional_sub_6ae90(GenList *list);                  // RVA 0x6ae90
}

extern "C" int __fastcall Slist_GetItemAtPoint(
    Slist *list,
    int x,
    int y,
    char **outText,
    void **outData,
    int *outItemId)
{
    int colWidth;
    int row;
    int col;
    int index;
    SlistItem *item;
    SlistItem *curr;

    if (list->columns > 1) {
        colWidth = list->columnWidth;
        if (!colWidth) {
            colWidth = list->defaultColumnWidth;
        }
    } else {
        colWidth = list->right - list->left + 1;
    }

    row = (y + list->scrollY - list->top) / list->itemHeight;
    col = (x + list->scrollX - list->left) / colWidth;
    index = row * list->columns + col;

    if (index < list->items->count) {
        GLL_SetPosition(list->items, index + 1);
        item = (SlistItem *)GLL_GetCurrentReference(list->items);

        if (!(list->flags & 1)) {
            provisional_sub_6ac30(list->items);
            while (!GLL_OffRight(list->items)) {
                curr = (SlistItem *)GLL_GetCurrentReference(list->items);
                if (curr != item) {
                    curr->selected = 0;
                }
                provisional_sub_6ae90(list->items);
            }
        }

        if (outText) {
            *outText = item->text;
        }
        if (outData) {
            *outData = item->data;
        }
        if (outItemId) {
            *outItemId = item->itemId;
        }

        return index;
    }

    return -1;
}
