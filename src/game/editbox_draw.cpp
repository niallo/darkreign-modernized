#include "graph_draw.h"

// Retail RVA 0x712a0..0x71329 (137 bytes), decoded GOG 2.1.0.46 DKREIGN.EXE.
// Provisional symbol: sub_712a0.
// Resides at the end of the EditBox TU (0x70c20..0x71329), whose .data starts
// at 0x1e6c20 (cursor palette color 0x0f followed by EditDigit/EditSpace/...).
#include "editbox.h"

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
    provisional_sub_5a900(editBox->textX, editBox->y, editBox->buffer.text, 0,
        editBox->fontIndex, g_paletteRemaps, 0, 0);

    char *cursorPtr = editBox->buffer.text + editBox->buffer.cursorPos;
    char saved = *cursorPtr;
    *cursorPtr = '\0';
    int cursorX = editBox->textX + Font_MeasureText(editBox->buffer.text, editBox->fontIndex);
    *cursorPtr = saved;

    int drawX = cursorX - 1;
    int drawY = editBox->y;
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, g_graphActiveDirtyGrid,
        drawX, drawY, drawX, drawY + Font_GetHeight(editBox->fontIndex) - 2,
        g_editBoxCursorColor);
}
