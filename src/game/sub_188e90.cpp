#include "dr_types.h"
// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA [0x188e90, 0x188f75) (229 bytes).
// Queue provenance: provisional_sub_188e90.
// Semantic name: Redwin_DrawControl (@Redwin_DrawControl@4).
// Draws a RedWin control either as a state-colored outline rectangle (when no
// graphic is attached and the control has no children) or by blitting the
// state-selected region from its attached graphic buffer.

#include "graph_blit.h"
#include "graph_draw.h"
#include "redwin_control.h"

namespace {

enum {
    REDWIN_FLAG_HOVERED = 0x00000004u,
    REDWIN_FLAG_PRESSED = 0x00000008u
};

struct RedwinGraphic {
    unsigned char header[0x0c];    // +0x00 .. +0x0b
    unsigned short width;          // +0x0c
    unsigned short height;         // +0x0e
    unsigned char pixels[1];       // +0x10
};

struct RedwinDrawControlLayout {
    RedwinDrawControlLayout *nextSibling;  // +0x00
    RedwinDrawControlLayout *parent;       // +0x08
    RedwinDrawControlLayout *firstChild;   // +0x10
#ifdef DR_PORT_LP64
    unsigned char unknownHeader[0x08];     // +0x18 .. +0x1f
    int flags;                             // +0x20
    unsigned char unknownState[0x0c];      // +0x24 .. +0x2f
    RedwinGraphic *graphic;                // +0x30
    short normalCoordX;                    // +0x38
    short normalCoordY;                    // +0x3a
    short hoverCoordX;                     // +0x3c
    short hoverCoordY;                     // +0x3e
    short pressedCoordX;                   // +0x40
    short pressedCoordY;                   // +0x42
    unsigned char unknownPadding[0x24];    // +0x44 .. +0x67
    int drawX;                             // +0x68
    int drawY;                             // +0x6c
    int drawWidth;                         // +0x70
    int drawHeight;                        // +0x74
    int blitOffsetX;                       // +0x78
    int blitOffsetY;                       // +0x7c
    int blitWidth;                         // +0x80
    int blitHeight;                        // +0x84
#else
    unsigned char unknownHeader[0x08];     // +0x0c .. +0x13
    unsigned long flags;                   // +0x14
    unsigned char unknownState[0x08];      // +0x18 .. +0x1f
    RedwinGraphic *graphic;                // +0x20
    short normalCoordX;                    // +0x24 (outline color when graphic == 0)
    short normalCoordY;                    // +0x26
    short hoverCoordX;                     // +0x28 (hover outline color when graphic == 0)
    short hoverCoordY;                     // +0x2a
    short pressedCoordX;                   // +0x2c (pressed outline color when graphic == 0)
    short pressedCoordY;                   // +0x2e
    unsigned char unknownPadding[0x10];    // +0x30 .. +0x3f
    int drawX;                             // +0x40
    int drawY;                             // +0x44
    int drawWidth;                         // +0x48
    int drawHeight;                        // +0x4c
    int blitOffsetX;                       // +0x50
    int blitOffsetY;                       // +0x54
    int blitWidth;                         // +0x58
    int blitHeight;                        // +0x5c
#endif
};

DR_I386_SIZE_CHECK(DrRedwinDrawControlLayoutSizeCheck, sizeof(RedwinDrawControlLayout) == 0x60);

} // namespace

extern "C" {

void __fastcall provisional_rectangle(GraphBitmap *dest, const GraphClipRect *clip,
    GraphDirtyGrid *dirtyGrid, int x, int y, int width, int height, int color);

void __fastcall Redwin_DrawControl(void *controlInstance) {
    RedwinDrawControlLayout *control = (RedwinDrawControlLayout *)controlInstance;
    RedwinGraphic *graphic = control->graphic;

    if (graphic == 0) {
        int color;
        if ((control->flags & REDWIN_FLAG_HOVERED) != 0) {
            if ((control->flags & REDWIN_FLAG_PRESSED) != 0) {
                color = control->pressedCoordX;
            } else {
                color = control->hoverCoordX;
            }
        } else {
            color = control->normalCoordX;
        }

        if (color >= 0 && control->firstChild == 0) {
            provisional_rectangle(Graph_GetDrawBitmap(), 0, 0,
                control->drawX, control->drawY, control->drawWidth, control->drawHeight,
                color);
        }
    } else {
        int srcX;
        int srcY;
        if ((control->flags & REDWIN_FLAG_HOVERED) != 0) {
            if ((control->flags & REDWIN_FLAG_PRESSED) != 0) {
                srcX = control->pressedCoordX;
                srcY = control->pressedCoordY;
            } else {
                // Retail loads pressedCoordX (+0x2c) for both pressed and hovered-only
                // blit paths, while selecting hoverCoordY (+0x2a) when not pressed.
                srcX = control->pressedCoordX;
                srcY = control->hoverCoordY;
            }
        } else {
            srcX = control->normalCoordX;
            srcY = control->normalCoordY;
        }

        if (srcX >= 0 && srcY >= 0) {
            int dstY = control->blitOffsetY + control->drawY;
            int dstX = control->blitOffsetX + control->drawX;
            GraphBitmap srcBitmap;
            srcBitmap.pixels = graphic->pixels;
            srcBitmap.width = graphic->width;
            srcBitmap.height = graphic->height;

            Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0,
                dstX, dstY,
                &srcBitmap, srcX, srcY, control->blitWidth, control->blitHeight);
        }
    }
}

} // extern "C"
