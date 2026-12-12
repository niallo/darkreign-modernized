#include "graph_draw.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_graphPctMinCondition[];
extern const char g_graphPctMinFile[];
extern const char g_graphPctMaxCondition[];
extern const char g_graphPctMaxFile[];
void __fastcall Graph_RemapBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, int width, int height, const unsigned char *remap);
void __fastcall provisional_Graph_c_routine_at_0x9e540(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, int dx, int dy, const unsigned char *table);

void __fastcall provisional_sub_9e6c0(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, int width, int height, int percentage,
    const unsigned char *remap)
{
    int halfW;
    int halfH;
    int remW;
    int remH;

    if (percentage < 0)
        Game_Assert(1335, g_graphPctMinFile, g_graphPctMinCondition);
    if (percentage > 100)
        Game_Assert(1336, g_graphPctMaxFile, g_graphPctMaxCondition);

    halfW = width / 2;
    halfH = height / 2;
    remW = width - halfW;
    remH = height - halfH;

    if (percentage == 0) {
        Graph_RemapBitmapRect(Graph_GetDrawBitmap(), clip, 0, x, y, width, height, remap);
    } else if (percentage <= 12) {
        int span;
        int rem;
        Graph_RemapBitmapRect(Graph_GetDrawBitmap(), clip, 0, x, y, halfW, height, remap);
        Graph_RemapBitmapRect(Graph_GetDrawBitmap(), clip, 0, x + halfW, y + halfH, remW, remH, remap);
        span = (percentage * remW + 6) / 12;
        rem = width - span - halfW;
        if (rem > 0)
            Graph_RemapBitmapRect(Graph_GetDrawBitmap(), clip, 0, x + width - rem, y, rem, halfH, remap);
        if (span > 0)
            provisional_Graph_c_routine_at_0x9e540(Graph_GetDrawBitmap(), clip, 0,
                x + halfW + span - 1, y + halfH, -span, -halfH, remap);
    } else if (percentage <= 24) {
        int span;
        Graph_RemapBitmapRect(Graph_GetDrawBitmap(), clip, 0, x, y, halfW, height, remap);
        Graph_RemapBitmapRect(Graph_GetDrawBitmap(), clip, 0, x + halfW, y + halfH, remW, remH, remap);
        span = ((percentage - 13) * halfH + 6) / 12;
        if (span < halfH)
            provisional_Graph_c_routine_at_0x9e540(Graph_GetDrawBitmap(), clip, 0,
                x + halfW + remW - 1, y + halfH, -remW, span - halfH, remap);
    } else if (percentage == 25) {
        Graph_RemapBitmapRect(Graph_GetDrawBitmap(), clip, 0, x, y, halfW, height, remap);
        Graph_RemapBitmapRect(Graph_GetDrawBitmap(), clip, 0, x + halfW, y + halfH, remW, remH, remap);
    } else if (percentage <= 37) {
        int span;
        int rem;
        Graph_RemapBitmapRect(Graph_GetDrawBitmap(), clip, 0, x, y, halfW, height, remap);
        span = ((percentage - 26) * remH + 6) / 12;
        rem = remH - span;
        if (rem > 0)
            Graph_RemapBitmapRect(Graph_GetDrawBitmap(), clip, 0, x + halfW, y + height - rem, remW, rem, remap);
        if (span > 0)
            provisional_Graph_c_routine_at_0x9e540(Graph_GetDrawBitmap(), clip, 0,
                x + halfW, y + halfH + span - 1, remW, -span, remap);
    } else if (percentage <= 49) {
        int span;
        Graph_RemapBitmapRect(Graph_GetDrawBitmap(), clip, 0, x, y, halfW, height, remap);
        span = ((50 - percentage) * remW + 6) / 12;
        if (span > 0)
            provisional_Graph_c_routine_at_0x9e540(Graph_GetDrawBitmap(), clip, 0,
                x + halfW, y + height - 1, span, -remH, remap);
    } else if (percentage == 50) {
        Graph_RemapBitmapRect(Graph_GetDrawBitmap(), clip, 0, x, y, halfW, height, remap);
    } else if (percentage <= 62) {
        int span;
        int rem;
        Graph_RemapBitmapRect(Graph_GetDrawBitmap(), clip, 0, x, y, halfW, halfH, remap);
        span = ((63 - percentage) * halfW + 6) / 12;
        if (span > 0)
            Graph_RemapBitmapRect(Graph_GetDrawBitmap(), clip, 0, x, y + halfH, span, remH, remap);
        rem = halfW - span;
        if (rem > 0)
            provisional_Graph_c_routine_at_0x9e540(Graph_GetDrawBitmap(), clip, 0,
                x + span, y + halfH, rem, remH, remap);
    } else if (percentage <= 74) {
        int span;
        Graph_RemapBitmapRect(Graph_GetDrawBitmap(), clip, 0, x, y, halfW, halfH, remap);
        span = ((75 - percentage) * remH + 6) / 12;
        if (span > 0)
            provisional_Graph_c_routine_at_0x9e540(Graph_GetDrawBitmap(), clip, 0,
                x, y + halfH, halfW, span, remap);
    } else if (percentage == 75) {
        Graph_RemapBitmapRect(Graph_GetDrawBitmap(), clip, 0, x, y, halfW, halfH, remap);
    } else if (percentage <= 87) {
        int span;
        int rem;
        span = ((percentage - 76) * halfH + 6) / 12;
        rem = remH - span;
        if (rem > 0)
            Graph_RemapBitmapRect(Graph_GetDrawBitmap(), clip, 0, x, y, halfW, rem, remap);
        if (span > 0)
            provisional_Graph_c_routine_at_0x9e540(Graph_GetDrawBitmap(), clip, 0,
                x + halfW - 1, y + halfH - span, -halfW, span, remap);
    } else if (percentage <= 99) {
        int span;
        span = ((100 - percentage) * halfW + 6) / 12;
        if (span > 0)
            provisional_Graph_c_routine_at_0x9e540(Graph_GetDrawBitmap(), clip, 0,
                x + halfW - 1, y, -span, halfH, remap);
    }
}
}
