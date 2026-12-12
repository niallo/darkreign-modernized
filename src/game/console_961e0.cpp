// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x961e0, 0x96290) (176 bytes).
// Queue symbol: @provisional_sub_961e0@0
// Semantic name: @Console_ScrollUp@0

#include "graph_blit.h"

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);
void __fastcall BackBuffer_Present();
void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, int width, int height, int color);
}

extern "C" void __fastcall Console_ScrollUp() {
    GraphBitmap *temp = static_cast<GraphBitmap *>(Game_Allocate(sizeof(GraphBitmap)));
    Graph_InitBitmap(temp, 400, 216, 0);
    if (temp) {
        Graph_BlitBitmap(temp, 0, 0, 0, 0, Graph_GetDrawBitmap(), 32, 108, 400, 204);
        Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, 32, 96, temp, 0, 0, 400, 204);
        Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, 32, 300, 400, 12, 0);
        BackBuffer_Present();
        Graph_FreeBitmap(temp);
        Game_FreeSlot(&temp);
    }
}
