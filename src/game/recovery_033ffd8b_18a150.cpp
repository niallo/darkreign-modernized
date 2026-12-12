#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x18a140, 0x18a58d) (1101 bytes).
// Note: Prompt span [0x18a150, 0x18a58d) begins 16 bytes after the true entry
// point at 0x18a140 (55 8b ec 81 ec 08 01 00 00 8b c2 25 ff ff 00 00), which is
// registered in Redwin_Initialize (0x18aa80) as the 'LIST' control handler
// @Redwin_ListControlProc@24 (instanceSize 0x84).
// Profile: vc42-squad

#include "redwin.h"
#include "retail_strings.h"

struct RedwinFont {
    int loaded;
    unsigned char *pixels;
    unsigned short width;
    unsigned short height;
    unsigned short glyphWidths[256];
    unsigned short glyphOffsets[256];
};

DR_I386_SIZE_CHECK(DrRedwinFontSizeCheck, sizeof(RedwinFont) == 0x40c);

struct RedwinListControl {
    RedwinControlBase header;          // +0x00 .. +0x67
    int itemCount;                     // +0x68
    int visibleCount;                  // +0x6c
    int scrollPos;                     // +0x70
    RedwinControlBase *scrollControl;  // +0x74
    int itemHeight;                    // +0x78
    int fontIndex;                     // +0x7c
    RedwinControlBase *selectedItem;   // +0x80
};

DR_I386_SIZE_CHECK(DrRedwinListControlSizeCheck, sizeof(RedwinListControl) == 0x84);

extern "C" {
extern int g_singleByteText;                    // RVA 0x32bfe0 (_g_singleByteText)
extern RedwinFont g_redwinFonts[];              // RVA 0x362810 (_g_redwinFonts)
extern const char g_redwinListHeightSample[];   // RVA 0x20f114 ("X")

int __fastcall Font_MeasureText(const unsigned char *text, int fontIndex); // RVA 0x5a6b0 (@Font_MeasureText@8)
int __fastcall Font_GetHeight(int fontIndex);                              // RVA 0x5abf0 (@Font_GetHeight@4)
void *__fastcall RedWin_CreateControl(unsigned long classTag,
                                      void *parent,
                                      int style,
                                      int x,
                                      int y,
                                      int width,
                                      int height,
                                      unsigned long param1,
                                      unsigned long param2,
                                      unsigned long param3,
                                      unsigned long param4);               // RVA 0x18ae70 (@RedWin_CreateControl@44)

static inline int Redwin_DispatchMessage(RedwinControlBase *control,
                                         unsigned long message,
                                         unsigned long param1,
                                         unsigned long param2,
                                         unsigned long param3,
                                         unsigned long param4) {
    if (control == 0 || control->handler == 0) {
        return -2;
    }
    return control->handler(control, message, param1, param2, param3, param4);
}

static inline void Redwin_MeasureTextInline(int fontIndex,
                                            const unsigned char *text,
                                            int *outWidth,
                                            int *outHeight) {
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

static inline int Redwin_CompareStringsInline(const char *lhs, const char *rhs) {
    if (lhs == 0 || rhs == 0) {
        return 0;
    }

    for (;;) {
        if (*lhs == '\0') {
            return (*rhs != '\0') ? 1 : 0;
        }
        if (*rhs == '\0') {
            return -1;
        }
        int diff = (unsigned char)*rhs++ - (unsigned char)*lhs++;
        if (diff != 0) {
            return diff;
        }
    }
}

static inline int Redwin_ContainsPointInline(RedwinControlBase *control, int x, int y) {
    if (x >= control->drawX && y >= control->drawY &&
        control->drawX + control->drawWidth > x &&
        control->drawY + control->drawHeight > y) {
        return 1;
    }
    return 0;
}

static inline void Redwin_LayoutListItems(RedwinListControl *control) {
    int y = control->header.drawY +
            (control->itemCount - control->scrollPos - 1) * control->itemHeight;
    for (RedwinControlBase *child = control->header.firstChild;
         child != 0;
         child = child->nextSibling) {
        child->drawY = y;
        y -= control->itemHeight;
    }
}

int __fastcall Redwin_ListControlProc(void *controlInstance,
                                      unsigned long message,
                                      unsigned long param1,
                                      unsigned long param2,
                                      unsigned long param3,
                                      unsigned long param4) {
    RedwinListControl *control = (RedwinListControl *)controlInstance;

    switch (message & 0xffff) {
    case 0x01: {
        int itemHeight;
        control->fontIndex = (int)param1;
        Redwin_MeasureTextInline(
            control->fontIndex,
            (const unsigned char *)DR_STR(g_redwinListHeightSample, "X"),
            0,
            &itemHeight);
        control->itemHeight = itemHeight;
        control->itemCount = 0;
        control->scrollPos = 0;
        control->selectedItem = 0;
        control->visibleCount = control->header.drawHeight / itemHeight;
        control->scrollControl = (RedwinControlBase *)param2;
        break;
    }
    case 0x2c:
        Redwin_DispatchMessage(
            control->header.parent, 0x2c, param1, param2, param3, param4);
        break;
    case 0x50: {
        control->scrollPos = (int)param1;
        int maxScroll = control->itemCount - control->visibleCount;
        if (maxScroll < 0) {
            maxScroll = 0;
        }
        if (control->scrollPos > maxScroll) {
            control->scrollPos = maxScroll;
        }
        if (control->scrollPos < 0) {
            control->scrollPos = 0;
        }
        Redwin_DispatchMessage(
            control->scrollControl,
            0x45,
            (unsigned long)control->itemCount,
            (unsigned long)control->visibleCount,
            (unsigned long)control->scrollPos,
            0);
        Redwin_LayoutListItems(control);
        break;
    }
    case 0x51:
        return control->scrollPos;
    case 0x60:
        control->itemCount++;
        RedWin_CreateControl(
            'TEXT',
            control,
            0x101,
            2,
            0,
            control->header.drawWidth - 2,
            control->itemHeight,
            param1,
            (unsigned long)control->fontIndex,
            (unsigned long)control->fontIndex,
            (unsigned long)control->fontIndex);
        Redwin_DispatchMessage(
            control->scrollControl,
            0x45,
            (unsigned long)control->itemCount,
            (unsigned long)control->visibleCount,
            (unsigned long)control->scrollPos,
            0);
        Redwin_LayoutListItems(control);
        break;
    case 0x61:
        while (control->header.firstChild != 0) {
            Redwin_DispatchMessage(control->header.firstChild, 0x02, 0, 0, 0, 0);
        }
        control->itemCount = 0;
        control->scrollPos = 0;
        Redwin_DispatchMessage(
            control->scrollControl,
            0x45,
            (unsigned long)control->itemCount,
            (unsigned long)control->visibleCount,
            (unsigned long)control->scrollPos,
            0);
        break;
    case 0x63: {
        control->itemCount++;
        RedwinControlBase *newItem = (RedwinControlBase *)RedWin_CreateControl(
            'TEXT',
            control,
            0x101,
            2,
            0,
            control->header.drawWidth - 2,
            control->itemHeight,
            param1,
            (unsigned long)control->fontIndex,
            (unsigned long)control->fontIndex,
            (unsigned long)control->fontIndex);
        Redwin_DispatchMessage(
            control->scrollControl,
            0x45,
            (unsigned long)control->itemCount,
            (unsigned long)control->visibleCount,
            (unsigned long)control->scrollPos,
            0);
        if (control->itemCount == 1) {
            break;
        }
        RedwinControlBase *insertAfter = control->header.firstChild;
        while (insertAfter->nextSibling != 0) {
            char itemText[256];
            Redwin_DispatchMessage(
                insertAfter->nextSibling, 0x71, (unsigned long)itemText, 0, 0, 0);
            if (Redwin_CompareStringsInline((const char *)param1, itemText) <= 0) {
                break;
            }
            insertAfter = insertAfter->nextSibling;
        }
        if (newItem != insertAfter) {
            control->header.firstChild = control->header.firstChild->nextSibling;
            newItem->nextSibling = insertAfter->nextSibling;
            insertAfter->nextSibling = newItem;
        }
        Redwin_LayoutListItems(control);
        break;
    }
    case 0x68: {
        RedwinControlBase *child = control->header.firstChild;
        while (child != 0) {
            if (Redwin_ContainsPointInline(child, (int)param1, (int)param2)) {
                break;
            }
            child = child->nextSibling;
        }
        if (child != 0) {
            control->selectedItem = child;
        }
        for (child = control->header.firstChild; child != 0; child = child->nextSibling) {
            child->style &= ~0x0c;
        }
        if (control->selectedItem != 0) {
            control->selectedItem->style &= ~0x04;
            control->selectedItem->style |= 0x08;
            Redwin_DispatchMessage(
                control->header.parent,
                0x6b,
                (unsigned long)control->selectedItem,
                0,
                0,
                0);
        }
        break;
    }
    }

    return Redwin_DefaultControlProc(
        control, message, param1, param2, param3, param4);
}
}
