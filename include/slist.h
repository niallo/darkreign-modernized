#pragma once

// Canonical shared Slist / ListBox layout and prototypes recovered from
// GOG 2.1.0.46 DKREIGN.EXE (D:\Dev\Projects\DarkReign\Slist.c, RVAs 0x34c00..0x35b2b).
//
// Layout sizes verified against retail allocations:
//   - Slist:     0x50 (80) bytes (Game_Allocate(0x50) in ListBox_Create @ 0x34c00)
//   - SlistItem: 0x14 (20) bytes (Game_Allocate(0x14) in Slist_AddItem @ 0x34d30)

#include "genllist_types.h"
#include "graph_draw.h"

struct SlistItem {
    char *text;    // +0x00: duplicated display string (Game_DuplicateString)
    void *data;    // +0x04: caller user-data pointer
    int itemId;    // +0x08: caller item identifier / sort key
    int selected;  // +0x0c: selection state (initialized to 0 in Slist_AddItem)
    int width;     // +0x10: rendered pixel width (Font_MeasureText max or caller width)
};

typedef void (__fastcall *SlistDrawCallback)(
    int index,
    int x,
    int y,
    char *text,
    void *data,
    int itemId,
    int selected,
    const GraphClipRect *clip);

typedef void (__fastcall *SlistDeleteCallback)(char *text, void *data, int itemId);

struct Slist {
    GenList *items;               // +0x00: underlying generic linked list of SlistItem*
    int left;                     // +0x04: bounding rect x0
    int top;                      // +0x08: bounding rect y0
    int right;                    // +0x0c: bounding rect x1
    int bottom;                   // +0x10: bounding rect y1
    int flags;                    // +0x14: style / behavior flags
    int font;                     // +0x18: normal item font index
    int selectedFont;             // +0x1c: selected item font index
    int columns;                  // +0x20: number of columns (initialized to 1)
    int columnWidth;              // +0x24: explicit column width (0 = use defaultColumnWidth)
    int itemHeight;               // +0x28: row height in pixels
    int defaultColumnWidth;       // +0x2c: auto-computed max item / column width
    int selectedPos;              // +0x30: 0-based selected item position
    int scrollX;                  // +0x34: horizontal scroll offset
    int scrollY;                  // +0x38: vertical scroll offset
    int bgColor;                  // +0x3c: normal background / palette remap index
    int selectedBgColor;          // +0x40: selected background / palette remap index
    SlistDrawCallback drawFn;     // +0x44: optional custom item draw callback
    SlistDeleteCallback deleteFn; // +0x48: optional item delete callback
    SlistItem *selectedItem;      // +0x4c: pointer to currently selected SlistItem (or NULL)
};

// Slist_AddItem (0x34d30..0x34f5c) insertion position modes (switch on pos in [-6..-1]):
enum SlistInsertMode {
    SLIST_INSERT_SORTED_BY_ID_AND_TEXT = -6, // case -6 (0x34e16): sort by itemId, then _stricmp(text)
    SLIST_INSERT_SORTED_BY_TEXT        = -5, // case -5 (0x34e70): sort by _stricmp(text)
    SLIST_INSERT_TAIL                  = -4, // case -4 (0x34ebd): append at tail
    SLIST_INSERT_HEAD                  = -3, // case -3 (0x34ed0): prepend at head
    SLIST_INSERT_BEFORE_SELECTED       = -2, // case -2 (0x34eef): insert before selectedPos
    SLIST_INSERT_AFTER_SELECTED        = -1  // case -1 (0x34f12): insert after selectedPos
};

extern "C" {
Slist *__fastcall ListBox_Create(int x0, int y0, int x1, int y1,
                                 int style, int itemHeight,
                                 void *drawCallback, void *cleanupCallback); // RVA 0x34c00
void __fastcall Slist_Destroy(Slist *list);                                  // RVA 0x34cb0
void __fastcall ListBox_SetColumns(Slist *list, int columns, int colWidth);  // RVA 0x34ce0
void __fastcall Slist_SetScrollStepsAndMargins(Slist *list, int font, int selectedFont,
                                               int bgColor, int selectedBgColor); // RVA 0x34d10
int __fastcall Slist_AddItem(Slist *list, int pos, const char *text,
                             void *data, int itemId, int width);             // RVA 0x34d30..0x34f5c
void __fastcall Slist_Clear(Slist *list);                                    // RVA 0x34f60
int __fastcall Slist_AddDirectoryEntries(Slist *list, const char *dir,
                                         int flags);                         // RVA 0x35190
void __fastcall ListBox_Draw(Slist *list);                                   // RVA 0x35300
int __fastcall Slist_Scroll(Slist *list, int dx, int dy);                    // RVA 0x35510
int __fastcall Slist_SelectAtPoint(Slist *list, int x, int y, int flags);    // RVA 0x355e0
char *__fastcall Slist_GetSelectedText(Slist *list);                         // RVA 0x356f0
int __fastcall ListBox_GetSelectedItem(Slist *list, char **textOut,
                                       void **dataOut, int *itemIdOut);      // RVA 0x35700
int __fastcall Slist_SetSelectedItem(Slist *list, const char *text,
                                     void *data, int itemId, int width);     // RVA 0x35750
void __fastcall Slist_GetBounds(Slist *list, int *left, int *top,
                                int *right, int *bottom);                    // RVA 0x358f0
void __fastcall Slist_GetScrollStepsAndMargins(Slist *list, int *font, int *selectedFont,
                                               int *bgColor, int *selectedBgColor); // RVA 0x35920
int __fastcall Slist_GetItemAtPoint(Slist *list, int x, int y, char **textOut,
                                    void **dataOut, int *itemIdOut);         // RVA 0x35a40
}
