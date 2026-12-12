// GOG 2.1.0.46 DKREIGN.EXE RVA [0x355e0, 0x356eb) (267 bytes).
// Queue provenance: sub_355e0; retail source unit: D:\Dev\Projects\DarkReign\Slist.c.
// Semantic symbol: Slist_SelectAtPoint (@Slist_SelectAtPoint@16).
//
// Selects (or toggles selection of) the Slist entry at screen coordinates (x, y).
// Returns the 0-based item index if within bounds, or -1 if out of bounds.

#include "genllist.h"

struct SlistEntry {
    char *text;       // +0x00
    void *userData;   // +0x04
    int extraData;    // +0x08
    int selected;     // +0x0c
};

struct Slist {
    GenList *items;            // +0x00
    int left;                  // +0x04
    int top;                   // +0x08
    int right;                 // +0x0c
    int bottom;                // +0x10
    unsigned int flags;        // +0x14 (bit 0: allow multiple selection)
    int fontHandle;            // +0x18
    int maxItemWidth;          // +0x1c
    int columnCount;           // +0x20
    int columnWidth;           // +0x24
    int rowHeight;             // +0x28
    int contentWidth;          // +0x2c
    int selectedPos;           // +0x30 (1-based position in items, or 0 if none)
    int scrollX;               // +0x34
    int scrollY;               // +0x38
    int reserved3c;            // +0x3c
    int reserved40;            // +0x40
    void *drawCallback;        // +0x44
    void *freeCallback;        // +0x48
    SlistEntry *selectedEntry; // +0x4c
};

extern "C" {
void *__fastcall GLL_GetCurrentReference(GenList *gll); // RVA 0x6ab30
void __fastcall provisional_sub_6ac30(GenList *gll);     // RVA 0x6ac30
void __fastcall provisional_sub_6ae90(GenList *gll);        // RVA 0x6ae90
}

extern "C" int __fastcall Slist_SelectAtPoint(Slist *list, int x, int y, int toggle) {
    int colWidth;
    if (list->columnCount > 1) {
        if (list->columnWidth != 0) {
            colWidth = list->columnWidth;
        } else {
            colWidth = list->contentWidth;
        }
    } else {
        colWidth = list->right - list->left + 1;
    }

    int row = (y + list->scrollY - list->top) / list->rowHeight;
    int col = (x + list->scrollX - list->left) / colWidth;
    int index = row * list->columnCount + col;

    if (index >= 0 && index < list->items->count) {
        GLL_SetPosition(list->items, index + 1);
        SlistEntry *entry = (SlistEntry *)GLL_GetCurrentReference(list->items);

        if ((list->flags & 1) == 0) {
            provisional_sub_6ac30(list->items);
            while (!GLL_OffRight(list->items)) {
                SlistEntry *other = (SlistEntry *)GLL_GetCurrentReference(list->items);
                if (other != entry) {
                    other->selected = 0;
                }
                provisional_sub_6ae90(list->items);
            }
        }

        if (toggle) {
            entry->selected = !entry->selected;
        } else {
            entry->selected = 1;
        }

        if (entry->selected) {
            list->selectedEntry = entry;
            list->selectedPos = index + 1;
        } else {
            list->selectedEntry = 0;
            list->selectedPos = 0;
        }
    } else {
        index = -1;
    }

    return index;
}
