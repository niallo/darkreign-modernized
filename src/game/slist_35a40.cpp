// GOG 2.1.0.46 DKREIGN.EXE RVA [0x35a40, 0x35b2b) (235 bytes).
// Queue provenance: sub_35a40 (Slist/GLL list helper).
#include "slist.h"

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
