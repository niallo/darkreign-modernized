// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x1a64e0, 0x1a655b) (123 B).
// Queue ?Draw@EditorButton@@QAEXPBUEditorPoint@@PBUEditorClipBox@@H@Z.
#include "graph_draw.h"

struct EditorPoint {
    const void *dispatch;
    int x, y;
};

struct EditorClipBox {
    const void *dispatch;
    int x, y, width, height;
};

struct UiPoint {
    const void *dispatch;
    int x, y;
};

struct UiRect {
    const void *dispatch;
    int x, y, width, height;
};

extern "C" const unsigned char pointDispatch[];

class UiBitmap {
public:
    const void *dispatch;
    int sourceX, sourceY, width, height;
    unsigned char metadata[12];
    GraphBitmap *bitmap;
    unsigned int flags;
    const unsigned char *remap;
    int remapOffset;
    void Draw(const UiPoint &point, const UiRect *clip);
};

class EditorButton {
public:
    unsigned char controlState[32];
    unsigned int flags;
    unsigned int reserved;
    UiBitmap normal, selected, disabled, disabledSelected;
    void Draw(const EditorPoint *point, const EditorClipBox *clip, int state);
};

void EditorButton::Draw(const EditorPoint *point, const EditorClipBox *clip, int state)
{
    UiPoint position;
    position.dispatch = pointDispatch;
    int x = point->x;
    int y = point->y;
    position.x = clip->x + x;
    position.y = clip->y + y;
    UiBitmap *image;
    if (!(flags & 1) && !(state & 2)) {
        image = (state & 1) ? &selected : &normal;
    } else {
        image = (state & 1) ? &disabledSelected : &disabled;
    }
    if (image->bitmap || (image->flags & 2)) {
        image->Draw(position, (const UiRect *)clip);
    }
}
