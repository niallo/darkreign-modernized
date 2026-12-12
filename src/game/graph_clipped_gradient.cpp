#include <stdlib.h>
#include "graph_draw.h"
namespace GraphGradientViews {
// This routine observes only the bitmap prefix at offsets 0 and 8. The clip
// uses the shared GraphClipRect. Keep the measured local bitmap prefix view:
// substituting full GraphBitmap changes four instruction-selection bytes under
// pinned vc42-squad. This view claims neither a new owner nor a full layout.
struct BitmapView { unsigned char *pixels; int unknown; int stride; };

extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
extern const char condition_dy[], path_dy[], condition_dx[], path_dx[];
void __cdecl Raster_CopyRemapped(unsigned char *, unsigned char *, int, int, int, int, const unsigned char *);
void __fastcall provisional_Graph_c_routine_at_0x9e540(BitmapView *bitmap, GraphClipRect *clip,
    int unused, int x, int y, int dx, int dy, const unsigned char *table)
{
    int count = dy;
    int bounds[2];
    int index;
    if (!count) Game_Assert(1234, path_dy, condition_dy);
    if (!dx) Game_Assert(1235, path_dx, condition_dx);
    int start = x;
    if (dx < 0) { bounds[1] = start; index = 0; bounds[0] = start + dx + 1; }
    else { bounds[0] = start; index = 1; bounds[1] = start + dx - 1; }
    float slope = -(float) dx / abs(count);
    float position = (float) bounds[index];
    int row = y;
    int step;
    if (count < 0) { count = -count; step = -1; } else step = 1;
    do {
        if (bounds[1] < bounds[0]) bounds[index] = bounds[1-index];
        unsigned char *dest = bitmap->pixels + bitmap->stride * row + bounds[0];
        if (row >= clip->y && row < clip->y + clip->height) {
            int left = bounds[0];
            int right = bounds[1];
            if (bounds[0] < clip->x) left = clip->x;
            if (bounds[1] >= clip->x + clip->width) right = clip->x + clip->width - 1;
            if (right >= left) Raster_CopyRemapped(dest, dest, 0, 0, right-left+1, 1, table);
        }
        position += slope;
        bounds[index] = (int) position;
        row += step;
    } while (--count > 0);
}
}

}
