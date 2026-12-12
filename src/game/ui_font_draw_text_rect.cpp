// GOG 2.1.0.46 DKREIGN.EXE RVA [0x1a6790, 0x1a6804) (116 B).
// Queue/existing binding: ?DrawText@UiFont@@QAEXHHPBUUiRect@@PBD@Z.
#include "graph_draw.h"

struct UiRect {
    const void *dispatch;
    int x, y, width, height;
};

struct OptionalClip {
    GraphClipRect rect;
    unsigned valid : 1;
    OptionalClip(const UiRect *box) {
        if (box) {
            rect.x = box->x;
            rect.y = box->y;
            rect.width = box->width;
            rect.height = box->height;
            valid = 1;
        } else {
            valid = 0;
        }
    }
    operator const GraphClipRect *() const { return valid ? &rect : 0; }
};

struct UiFont {
    const unsigned char *remapBase;
    int remapOffset, fontIndex;
    void DrawText(int x, int y, const UiRect *clip, const char *text);
};

extern "C" void __fastcall provisional_sub_5a900(
    int x, int y, const unsigned char *text, int limit, int fontIndex,
    const unsigned char *remap, const GraphClipRect *clip, GraphBitmap *dest);

// Partial bitfield initialization follows the pinned VC4.2 retail helper;
// only the initialized low bit participates in conversion.
void UiFont::DrawText(int x, int y, const UiRect *clip, const char *text) {
    OptionalClip clipBox(clip);
    const GraphClipRect *clipRect = clipBox;
    GraphBitmap *dest = Graph_GetDrawBitmap();
    provisional_sub_5a900(
        x, y, (const unsigned char *)text, 0, fontIndex,
        remapBase + remapOffset, clipRect, dest);
}
