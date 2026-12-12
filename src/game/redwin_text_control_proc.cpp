#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x189db0, 0x18a06c) (700 bytes).
// Queue symbol: @Redwin_TextControlProc@24
// Built-in RedWin text control window procedure.
#include "graph_blit.h"
#include "redwin_control.h"

namespace {

enum {
    REDWIN_MSG_CREATE   = 0x01,
    REDWIN_MSG_PAINT    = 0x10,
    REDWIN_MSG_SET_TEXT = 0x70,
    REDWIN_MSG_GET_TEXT = 0x71
};

enum {
    REDWIN_FLAG_HOVERED      = 0x00000004u,
    REDWIN_FLAG_PRESSED      = 0x00000008u,
    REDWIN_FLAG_ALIGN_RIGHT  = 0x00000010u,
    REDWIN_FLAG_ALIGN_CENTER = 0x00000020u,
    REDWIN_FLAG_ALIGN_BOTTOM = 0x00000040u,
    REDWIN_FLAG_ALIGN_MIDDLE = 0x00000080u,
    REDWIN_FLAG_ALIGN_MASK   = 0x000000f0u,
    REDWIN_FLAG_CLIP_PARENT  = 0x00000100u,
    REDWIN_FLAG_DISABLED     = 0x00000200u
};

struct RedwinFont {
    int loaded;
    unsigned char *pixels;
    unsigned short width;
    unsigned short height;
    unsigned short glyphWidths[256];
    unsigned short glyphOffsets[256];
};

DR_I386_SIZE_CHECK(RedwinFontSizeCheck, sizeof(RedwinFont) == 0x40c);

struct RedwinTextControl {
    RedwinTextControl *nextSibling;      // +0x00
    RedwinTextControl *parent;           // +0x08
    RedwinTextControl *firstChild;       // +0x10
#ifdef DR_PORT_LP64
    unsigned char unknownHeader[0x08];   // +0x18 .. +0x1f
    int flags;                           // +0x20
    unsigned char unknownStyle[0x14];    // +0x24 .. +0x37
    short normalFont;                    // +0x38
    short unknownPad26;                  // +0x3a
    short hoverFont;                     // +0x3c
    short unknownPad2a;                  // +0x3e
    short pressedFont;                   // +0x40
    unsigned char unknownConfig[0x26];   // +0x42 .. +0x67
    int drawX;                           // +0x68
    int drawY;                           // +0x6c
    int drawWidth;                       // +0x70
    int drawHeight;                      // +0x74
    unsigned char unknownMetrics[0x24];  // +0x78 .. +0x9b (handler at +0x90, +4 pad)
    char text[1];                        // +0x9c
#else
    unsigned char unknownHeader[0x08];   // +0x0c .. +0x13
    unsigned long flags;                 // +0x14
    unsigned char unknownStyle[0x0c];    // +0x18 .. +0x23
    short normalFont;                    // +0x24
    short unknownPad26;                  // +0x26
    short hoverFont;                     // +0x28
    short unknownPad2a;                  // +0x2a
    short pressedFont;                   // +0x2c
    unsigned char unknownConfig[0x12];   // +0x2e .. +0x3f
    int drawX;                           // +0x40
    int drawY;                           // +0x44
    int drawWidth;                       // +0x48
    int drawHeight;                      // +0x4c
    unsigned char unknownMetrics[0x1c];  // +0x50 .. +0x6b
    char text[1];                        // +0x6c
#endif
};

DR_I386_SIZE_CHECK(DrRedwinTextControlOffsetCheck, sizeof(RedwinTextControl) == 0x70);

} // namespace

extern "C" {
extern int g_singleByteText;        // RVA 0x32bfe0 (_g_singleByteText)
extern RedwinFont g_redwinFonts[];  // RVA 0x362810 (_g_redwinFonts)

int __fastcall Font_MeasureText(const unsigned char *text, int fontIndex); // RVA 0x5a6b0 (@Font_MeasureText@8)
int __fastcall Font_GetHeight(int fontIndex);                              // RVA 0x5abf0 (@Font_GetHeight@4)
void __fastcall provisional_rectangle(GraphBitmap *dest, const GraphClipRect *clip,
    int unusedFlag, int x, int y, int width, int height, int color);       // RVA 0x9d1d0 (@provisional_rectangle@32)
void __fastcall sub_188bb0(int fontIndex, int x, int y,
    const unsigned char *text, const GraphClipRect *clip);                 // RVA 0x188bb0 (@sub_188bb0@20)
void __fastcall sub_188d10(int fontIndex, int x, int y,
    const unsigned char *text);                                            // RVA 0x188d10 (@sub_188d10@16)
int __fastcall Redwin_DefaultControlProc(void *control, unsigned long message,
    unsigned long param1, unsigned long param2,
    unsigned long param3, unsigned long param4);                           // RVA 0x189030 (@Redwin_DefaultControlProc@24)

static __inline void Redwin_MeasureTextInline(int fontIndex, const unsigned char *text,
                                              int *outWidth, int *outHeight) {
    RedwinFont *slot = &g_redwinFonts[fontIndex];
    int height = 0;
    int width = 0;

    if (g_singleByteText) {
        if (text && slot->loaded) {
            height = slot->height;
            unsigned char code;
            while ((code = *text++) != 0) {
                width += slot->glyphWidths[code];
            }
        }
        if (outWidth) {
            *outWidth = width;
        }
        if (outHeight) {
            *outHeight = height;
        }
    } else {
        if (outHeight) {
            *outHeight = Font_GetHeight(fontIndex);
        }
        width = Font_MeasureText(text, fontIndex);
        if (outWidth) {
            *outWidth = width;
        }
    }
}

static __inline void Redwin_CopyString(char *dst, const char *src) {
    while ((*dst++ = *src++) != '\0') {
    }
}

int __fastcall Redwin_TextControlProc(void *controlInstance,
    unsigned long message, unsigned long param1, unsigned long param2,
    unsigned long param3, unsigned long param4)
{
    RedwinTextControl *control = (RedwinTextControl *)controlInstance;

    switch (message & 0xffffu) {
    case REDWIN_MSG_CREATE:
        if (param1 != 0) {
            Redwin_CopyString(control->text, (const char *)param1);
        } else {
            control->text[0] = '\0';
        }
        control->normalFont = (short)param2;
        control->hoverFont = (short)param3;
        control->pressedFont = (short)param4;
        break;

    case REDWIN_MSG_PAINT: {
        RedwinTextControl *parent = control->parent;
        if (parent != 0 && (control->flags & REDWIN_FLAG_CLIP_PARENT)) {
            if (parent->drawX + parent->drawWidth <= control->drawX ||
                parent->drawY + parent->drawHeight <= control->drawY ||
                control->drawX + control->drawWidth <= parent->drawX ||
                control->drawY + control->drawHeight <= parent->drawY) {
                break;
            }
        }

        int fontIndex;
        if (control->flags & REDWIN_FLAG_HOVERED) {
            if (control->flags & REDWIN_FLAG_PRESSED) {
                fontIndex = control->pressedFont;
            } else {
                fontIndex = control->hoverFont;
            }
        } else {
            fontIndex = control->normalFont;
        }
        if (control->flags & REDWIN_FLAG_DISABLED) {
            fontIndex = control->pressedFont;
        }

        int offsetX = 0;
        int offsetY = 0;
        if (control->flags & REDWIN_FLAG_ALIGN_MASK) {
            int textWidth;
            int textHeight;
            Redwin_MeasureTextInline(fontIndex, (const unsigned char *)control->text,
                                     &textWidth, &textHeight);

            if (control->flags & REDWIN_FLAG_ALIGN_CENTER) {
                offsetX = (control->drawWidth - textWidth) / 2;
            } else if (control->flags & REDWIN_FLAG_ALIGN_RIGHT) {
                offsetX = control->drawWidth - textWidth;
            } else {
                offsetX = 0;
            }

            if (control->flags & REDWIN_FLAG_ALIGN_MIDDLE) {
                offsetY = (control->drawHeight - textHeight) / 2;
            } else if (control->flags & REDWIN_FLAG_ALIGN_BOTTOM) {
                offsetY = control->drawHeight - textHeight;
            } else {
                offsetY = 0;
            }
        }

        if (control->parent != 0 && (control->flags & REDWIN_FLAG_CLIP_PARENT)) {
            GraphClipRect clip;
            clip.x = control->parent->drawX;
            clip.y = control->parent->drawY;
            clip.width = control->parent->drawWidth;
            clip.height = control->parent->drawHeight;

            if (control->flags & REDWIN_FLAG_PRESSED) {
                provisional_rectangle(Graph_GetDrawBitmap(), &clip, 0,
                    clip.x, control->drawY, clip.width, control->drawHeight, 0xaa);
            }
            sub_188bb0(fontIndex, control->drawX + offsetX, control->drawY + offsetY,
                       (const unsigned char *)control->text, &clip);
        } else {
            sub_188d10(fontIndex, control->drawX + offsetX, control->drawY + offsetY,
                       (const unsigned char *)control->text);
        }
        break;
    }

    case REDWIN_MSG_SET_TEXT:
        if (param1 != 0) {
            Redwin_CopyString(control->text, (const char *)param1);
        }
        if ((int)param2 >= 0) {
            control->normalFont = (short)param2;
        }
        if ((int)param3 >= 0) {
            control->hoverFont = (short)param3;
        }
        if ((int)param4 >= 0) {
            control->pressedFont = (short)param4;
        }
        break;

    case REDWIN_MSG_GET_TEXT:
        if (param1 != 0) {
            Redwin_CopyString((char *)param1, control->text);
        }
        break;
    }

    return Redwin_DefaultControlProc(control, message, param1, param2, param3, param4);
}
}
