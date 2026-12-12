// GOG 2.1.0.46 decoded DKREIGN.EXE RVA 0x7ca30, 592 retail bytes.
// Provisional source types from the existing owners. Pinned VC4.2 profile;
// signed arithmetic intentionally follows its emitted 32-bit wrapping behavior.
#include "sortdisp.h"
extern "C" int __fastcall Sprite_GetFrameOffsets(Sprite *, int, int, int, int *, int *);
// Independent recovery from the decoded GOG body; owner neighbours retained above.
#include "graph_draw.h"
struct SpriteFrameOffsets {
    unsigned char x, y, value;
};

struct SpriteSectionInfo {
    int field00, field04, field08;
    int variants;
};

struct SpriteFrameEntry {
    int dataOffset;
    int firstOffsets;
};

struct Sprite {
    char filename[0x105];
    int format;
    int referenceCount;
    int frameCount, rotationCount;
    int frameWidth, frameHeight;
    int entryCount;
    int sectionCount;
    int *frameIndex;
    SpriteSectionInfo *sections;
    int *sectionIndex;
    SpriteFrameEntry *entries;
    unsigned char *frameData;
    SpriteFrameOffsets *offsets;
    Sprite *next, *previous;
    unsigned allocatedBytes;
    unsigned field14c;
};


extern "C" {
extern GraphClipRect *g_graphWorldClip;
extern GraphDirtyGrid *g_graphActiveDirtyGrid;
extern int g_mapViewY, g_mapViewTileX, g_mapViewTileY;
extern int g_mapViewRemainderX, g_mapViewRemainderY;
extern unsigned char g_paletteRemaps[];
int __fastcall Sprite_GetMaxHeight();
int __fastcall Sprite_GetFormat(const Sprite *sprite);
unsigned char *__fastcall Sprite_GetFrameData(Sprite *sprite, int frame, int rotation);
void __fastcall Graph_DrawPackedSprite(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, const unsigned char *data, int width, int height,
    const unsigned char *remap, int format, int state);
}

extern "C" void __fastcall SortDisplay_DrawLayer(SortDisplayElement ***layer) {
    GraphBitmap *bitmap = Graph_GetDrawBitmap();
    int clipX = g_graphWorldClip->x;
    int clipY = g_graphWorldClip->y;
    int clipRight = clipX + g_graphWorldClip->width;
    int clipBottom = clipY + g_graphWorldClip->height;
    int viewBottom = g_mapViewY + g_graphWorldClip->height;
    unsigned first = (g_mapViewY - Sprite_GetMaxHeight()) / 64 < 0 ? 0 :
        (g_mapViewY - Sprite_GetMaxHeight()) / 64;
    unsigned last = (viewBottom + Sprite_GetMaxHeight()) / 64 > 187 ? 187 :
        (viewBottom + Sprite_GetMaxHeight()) / 64;
    if (last < first)
        return;
    unsigned row = first;
    unsigned remaining = last - first + 1;
    do {
        SortDisplayElement *element = (*layer)[row];
        while (element) {
            SortDisplayElement *next = element->next;
            if (element->sprite && !element->drawPrevious) {
                while (element) {
                    if (element->field0Bit24) {
                        Sprite *sprite = element->sprite;
                        int x = element->field08;
                        int y = element->y;
                        int frame = element->frame;
                        int direction = element->direction;
                        int offsetX, offsetY;
                        Sprite_GetFrameOffsets(sprite, 0, frame, direction, &offsetX, &offsetY);
                        x = x - (g_mapViewTileX * 24 + offsetX + g_mapViewRemainderX);
                        y = y - (g_mapViewTileY * 24 + offsetY + g_mapViewRemainderY) + 32;
                        if (x < clipRight && y < clipBottom) {
                            int width = sprite->frameWidth;
                            int height = sprite->frameHeight;
                            if (x + width >= clipX && y + height >= clipY)
                                Graph_DrawPackedSprite(bitmap, g_graphWorldClip, g_graphActiveDirtyGrid,
                                    x, y, Sprite_GetFrameData(sprite, frame, direction), width, height,
                                    g_paletteRemaps + element->palette * 256, Sprite_GetFormat(sprite), element->state);
                        }
                    }
                    element = element->drawNext;
                }
            }
            element = next;
        }
        ++row;
    } while (--remaining);
}
