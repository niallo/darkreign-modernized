// GOG 2.1.0.46 DKREIGN.EXE RVA [0x1a0f70,0x1a11cd).
// Original provisional identity: provisional_sub_1a0f70.
// Semantic reconstruction; UiListBase spelling follows adjacent drawItem owner.
#include "ui_list_base.h"

// RVA 0x1a8ba0: ECX/EDX coordinates, four stack arguments, ret 16.
// Proposed identity only; parent binding review remains required.
extern "C" void __fastcall Ui_DrawLayeredFrame(int left, int top,
    int right, int bottom, int style, int filled);

void UiListBase::Draw(int flags) {
    UiPoint itemPos;
    UiBounds clipBounds(static_cast<const UiBounds *>(this));
    if (listFlags & 0x200)
        Ui_DrawLayeredFrame(x-6, y-6, x+width+6, y+height+6, 0, 1);

    int firstX = -(scrollX % cellWidth);
    int rowY = -(scrollY % cellHeight);
    int rowIndex = (scrollY / cellHeight) * columnCount + scrollX / cellWidth;
    UiListItem *item = itemListHead;
    int remaining = rowIndex;
    while (item && remaining) { item = item->next; --remaining; }
    itemPos.x = firstX;
    itemPos.y = rowY;
    while (rowY < height) {
        int column = 0;
        while (itemPos.x < width && column < columnCount) {
            int index = rowIndex + column;
            int state = (selectedIndex == index ? UI_ITEM_SELECTED : 0)
                      + (hoverIndex == index ? UI_ITEM_HOVERED : 0);
            if ((listFlags & UI_LIST_CLEAR_CELL) &&
                ((widgetFlags & 0x200) || (item && (item->itemFlags & 4)))) {
                UiPoint endPos(x + cellWidth + itemPos.x,
                               y + cellHeight + itemPos.y);
                if (endPos.x > x + width) endPos.x = x + width;
                if (endPos.y > y + height) endPos.y = y + height;
                UiPoint startPos(x + itemPos.x, y + itemPos.y);
                clearCellBackground(&startPos, &endPos);
            }
            if (item) {
                if ((item->itemFlags & 4) || (widgetFlags & 0x200)) {
                    item->draw(&itemPos, &clipBounds, state);
                    item->itemFlags &= ~4;
                }
            } else if (emptyItem && (widgetFlags & 0x200)) {
                emptyItem->draw(&itemPos, &clipBounds, state);
            }
            itemPos.x += cellWidth;
            item = item ? item->next : 0;
            ++column;
        }
        rowY += cellHeight;
        itemPos.x = firstX;
        itemPos.y = rowY;
        int consumedIndex = rowIndex + column;
        rowIndex += columnCount;
        if (consumedIndex != rowIndex) {
            item = itemListHead;
            remaining = rowIndex;
            while (item && remaining) { item = item->next; --remaining; }
        }
    }
    TiControl::Draw(flags);
    widgetFlags &= ~0x200;
}
