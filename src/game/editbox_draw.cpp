#include "graph_draw.h"

// Retail RVA 0x712a0..0x71329 (137 bytes), decoded GOG 2.1.0.46 DKREIGN.EXE.
// Provisional symbol: sub_712a0.
// Resides at the end of the EditBox TU (0x70c20..0x71329), whose .data starts
// at 0x1e6c20 (cursor palette color 0x0f followed by EditDigit/EditSpace/...).
struct EditBox {
    int left;               // +0x00
    int y;                  // +0x04
    int width;              // +0x08
    int textX;              // +0x0c
    unsigned char align;    // +0x10 (1=left, 2=right, 4=center)
    unsigned char pad11[11];// +0x11..0x1b
    char *text;             // +0x1c
    unsigned short flags;   // +0x20
    unsigned short pad22;   // +0x22
    int maxLen;             // +0x24
    int cursorPos;          // +0x28
    int maxChars;           // +0x2c
    int length;             // +0x30
    int fontIndex;          // +0x34
};

extern "C" {
extern unsigned char g_paletteRemaps[];          // SLIB_DAT 0x36a000
extern unsigned char g_editBoxCursorColor;       // .data 0x1e6c20 (initial value 0x0f)
extern GraphDirtyGrid *g_graphActiveDirtyGrid;   // .data 0x1f4428

void __fastcall provisional_sub_5a900(int x, int y, const char *text, int limit,
    int fontIndex, const unsigned char *remap, const GraphClipRect *clip,
    GraphBitmap *dest);                          // 0x5a900 (@Font_DrawText@32)
int __fastcall Font_MeasureText(const char *text, int fontIndex); // 0x5a6b0 (@Font_MeasureText@8)
int __fastcall Font_GetHeight(int fontIndex);    // 0x5abf0 (@Font_GetHeight@4)
void __fastcall Graph_DrawLine(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *dirtyGrid, int x1, int y1, int x2, int y2,
    int color);                                  // 0x9d750 (@Graph_DrawLine@32)
}

extern "C" void __fastcall EditBox_Draw(EditBox *editBox) {
    provisional_sub_5a900(editBox->textX, editBox->y, editBox->text, 0,
        editBox->fontIndex, g_paletteRemaps, 0, 0);

    char *cursorPtr = editBox->text + editBox->cursorPos;
    char saved = *cursorPtr;
    *cursorPtr = '\0';
    int cursorX = editBox->textX + Font_MeasureText(editBox->text, editBox->fontIndex);
    *cursorPtr = saved;

    int drawX = cursorX - 1;
    int drawY = editBox->y;
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, g_graphActiveDirtyGrid,
        drawX, drawY, drawX, drawY + Font_GetHeight(editBox->fontIndex) - 2,
        g_editBoxCursorColor);
}
