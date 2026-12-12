// GOG 2.1.0.46 DKREIGN.EXE RVA [0x35300, 0x3550d) (525 bytes).
// Queue symbol: @ListBox_Draw@4 (Slist drawing routine, adjacent to Slist_Scroll at 0x35510).
#include "genllist.h"
#include "graph_draw.h"

struct SlistItem {
    char *text;    // +0x00
    void *data;    // +0x04
    int itemId;    // +0x08
    int selected;  // +0x0c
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

struct Slist {
    GenList *items;            // +0x00
    int left;                  // +0x04
    int top;                   // +0x08
    int right;                 // +0x0c
    int bottom;                // +0x10
    int flags;                 // +0x14
    int font;                  // +0x18
    int selectedFont;          // +0x1c
    int columns;               // +0x20
    int columnWidth;           // +0x24
    int itemHeight;            // +0x28
    int defaultColumnWidth;    // +0x2c
    int selectedPos;           // +0x30
    int scrollX;               // +0x34
    int scrollY;               // +0x38
    int bgColor;               // +0x3c
    int selectedBgColor;       // +0x40
    SlistDrawCallback drawFn;  // +0x44
    void *userData;            // +0x48
    SlistItem *selectedItem;   // +0x4c
};

extern "C" {
extern unsigned char g_paletteRemaps[];                                                // SLIB_DAT RVA 0x36a000
int __fastcall Font_GetHeight(int fontIndex);                                          // RVA 0x5abf0
void __fastcall provisional_sub_5a900(int x, int y, const char *text, int maxWidth, int font,
                              const unsigned char *paletteRemap,
                              const GraphClipRect *clip, GraphBitmap *dest);           // RVA 0x5a900 (alias for @provisional_sub_5a900@32)
void *__fastcall GLL_GetCurrentReference(GenList *list);                               // RVA 0x6ab30
void __fastcall provisional_sub_6ae90(GenList *list);                                           // RVA 0x6ae90 (alias for @provisional_sub_6ae90@4)
void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip,
                                     GraphDirtyGrid *dirtyGrid, int x, int y,
                                     int width, int height, int color);                // RVA 0x9d010
}

extern "C" void __fastcall ListBox_Draw(Slist *list)
{
    GraphClipRect clip;
    int startY;
    int visibleRows;
    int fontHeight;
    int row;
    int col;
    int cellY;

    clip.x = list->left;
    clip.y = list->top;
    clip.width = list->right - list->left;
    clip.height = list->bottom - list->top;

    startY = list->top - (list->scrollY % list->itemHeight);
    visibleRows = (clip.height - 1) / list->itemHeight + 2;

    GLL_SetPosition(list->items, (list->scrollY / list->itemHeight) * list->columns + 1);
    fontHeight = Font_GetHeight(list->font);

    row = 0;
    col = 0;
    while (row < visibleRows) {
        int colX;
        int cellWidth;
        cellY = startY + list->itemHeight * row;
        if (list->columnWidth) {
            colX = col * list->columnWidth;
        } else {
            colX = list->defaultColumnWidth * col;
        }

        if (list->columns > 1) {
            cellWidth = list->columnWidth ? list->columnWidth : list->defaultColumnWidth;
        } else {
            cellWidth = list->columnWidth ? list->columnWidth : (list->right - list->left + 1);
        }

        if (!GLL_OffRight(list->items)) {
            SlistItem *item = (SlistItem *)GLL_GetCurrentReference(list->items);
            if (list->drawFn) {
                list->drawFn(
                    list->items->pos - 1,
                    list->left - list->scrollX + colX,
                    cellY,
                    item->text,
                    item->data,
                    item->itemId,
                    item->selected,
                    &clip);
            } else {
                Graph_FillBitmapRect(
                    Graph_GetDrawBitmap(),
                    &clip,
                    0,
                    list->left - list->scrollX + colX,
                    cellY,
                    cellWidth,
                    list->itemHeight,
                    item->selected ? list->selectedBgColor : list->bgColor);
                provisional_sub_5a900(
                    list->left - list->scrollX + colX,
                    list->itemHeight - fontHeight + cellY,
                    item->text,
                    0,
                    item->selected ? list->selectedFont : list->font,
                    g_paletteRemaps,
                    &clip,
                    0);
            }
            provisional_sub_6ae90(list->items);
        } else {
            if (list->drawFn) {
                list->drawFn(
                    list->items->pos - 1,
                    list->left - list->scrollX + colX,
                    cellY,
                    0,
                    0,
                    0,
                    0,
                    &clip);
            } else {
                Graph_FillBitmapRect(
                    Graph_GetDrawBitmap(),
                    &clip,
                    0,
                    list->left - list->scrollX + colX,
                    cellY,
                    cellWidth,
                    list->itemHeight,
                    list->bgColor);
            }
        }

        col++;
        if (col >= list->columns) {
            col = 0;
            row++;
        }
    }
}
