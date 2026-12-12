// LP64 override for src/listbox_set_columns.cpp (ListBox_SetColumns).
// Uses void *items at +0x00 to match Slist in listbox_draw.cpp on LP64.

struct ListBox {
    void *items;        // +0x00 (8 bytes on LP64)
    int left;           // +0x08
    int top;            // +0x0c
    int right;          // +0x10
    int unknown14[4];   // +0x14..+0x23 (bottom, flags, font, selectedFont)
    int columns;        // +0x24 (i386 +0x20)
    int columnWidth;    // +0x28 (i386 +0x24)
    int itemHeight;     // +0x2c (i386 +0x28)
    int defaultColumnWidth; // +0x30 (i386 +0x2c)
};

extern "C" void __fastcall ListBox_SetColumns(ListBox *list, int columnWidth, int minColumns) {
    list->columns = columnWidth;
    list->columnWidth = minColumns;
    int columns = (list->right - list->left + 1) / columnWidth;
    if (columns <= minColumns) {
        columns = minColumns;
    }
    list->defaultColumnWidth = columns;
}
