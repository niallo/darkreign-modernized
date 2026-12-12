// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x189380, 0x189403).
// Built-in RedWin rectangle control window procedure.
#include "graph_draw.h"
#include "redwin_control.h"

extern "C" {
void __fastcall provisional_rectangle(GraphBitmap *, const GraphClipRect *,
    GraphDirtyGrid *, int x, int y, int width, int height, int color);
void __fastcall Graph_FillBitmapRect(GraphBitmap *, const GraphClipRect *,
    GraphDirtyGrid *, int x, int y, int width, int height, int color);
int __fastcall Redwin_DefaultControlProc(void *, unsigned long message,
    unsigned long param1, unsigned long param2,
    unsigned long param3, unsigned long param4);

int __fastcall Redwin_RectControlProc(void *controlInstance,
    unsigned long message, unsigned long param1, unsigned long param2,
    unsigned long param3, unsigned long param4)
{
    RedwinControl *control = (RedwinControl *)controlInstance;
    if ((message & 0xffff) == 0x10) {
        provisional_rectangle(Graph_GetDrawBitmap(), 0, 0,
            control->drawX, control->drawY, control->drawWidth,
            control->drawHeight, control->outlineColor);
        Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0,
            control->drawX + 1, control->drawY + 1,
            control->drawWidth - 2, control->drawHeight - 2, 4);
    }
    return Redwin_DefaultControlProc(controlInstance, message,
        param1, param2, param3, param4);
}
}
