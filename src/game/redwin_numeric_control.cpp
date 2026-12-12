// LP64 override for src/redwin_numeric_control.cpp (Redwin_NumericControlProc, 'STAT', RVA 0x179850).
// Uses canonical LP64 RedwinControlBase from port/include_overrides/redwin.h:
//   fontIndex stored in header.outlineColor (+0x38, i386 +0x24)
//   outlineColor stored in header.highlightColor (+0x3c, i386 +0x28)
//   drawX..drawHeight at +0x68..+0x74 (i386 +0x40..+0x4c)
//   value at +0x98 (i386 +0x68, right after RedwinControlBase).

#include <stddef.h>
#include <stdio.h>
#include "redwin.h"
#include "redwin_control.h"
#include "retail_strings.h"

namespace {

enum {
    REDWIN_MSG_CREATE = 0x01,
    REDWIN_MSG_PAINT  = 0x10
};

struct RedwinNumericControl {
    RedwinControlBase base; // +0x00 .. +0x97 (LP64) / +0x00 .. +0x67 (i386)
    int value;              // +0x98 (LP64) / +0x68 (i386)
};

#ifdef DR_PORT_LP64
static_assert(offsetof(RedwinNumericControl, base.outlineColor) == 0x38, "STAT fontIndex LP64 offset");
static_assert(offsetof(RedwinNumericControl, base.highlightColor) == 0x3c, "STAT outlineColor LP64 offset");
static_assert(offsetof(RedwinNumericControl, base.drawX) == 0x68, "STAT drawX LP64 offset");
static_assert(offsetof(RedwinNumericControl, value) == 0x98, "STAT value LP64 offset");
#endif

} // namespace

extern "C" {
extern const char g_redwinNumericFormat[]; // RVA 0x20d494: "%d"
void __fastcall Redwin_MeasureText(int fontIndex, const char *text,
    int *outWidth, int *outHeight); // RVA 0x188b00
void __fastcall sub_188d10(int fontIndex, int x, int y,
    const char *text); // RVA 0x188d10
void __fastcall Redwin_DrawControlOutline(const RedwinControl *control,
    int color); // RVA 0x188e60

int __fastcall Redwin_NumericControlProc(void *controlInstance,
    unsigned long message, unsigned long param1, unsigned long param2,
    unsigned long param3, unsigned long param4)
{
    RedwinNumericControl *numeric = (RedwinNumericControl *)controlInstance;

    switch (message & 0xffffu) {
    case REDWIN_MSG_CREATE:
        numeric->base.outlineColor = (short)param2;
        numeric->value = (int)param1;
        if ((int)param3 == (int)param1) {
            numeric->base.highlightColor = (short)param4;
        } else {
            numeric->base.highlightColor = 0;
        }
        break;

    case REDWIN_MSG_PAINT: {
        char textBuffer[16];
        int textWidth;
        int textHeight;

        sprintf(textBuffer, DR_STR(g_redwinNumericFormat, "%d"), numeric->value);
        Redwin_MeasureText(numeric->base.outlineColor, textBuffer, &textWidth, &textHeight);
        textWidth = (numeric->base.drawWidth - textWidth) / 2;
        textHeight = (numeric->base.drawHeight - textHeight) / 2;
        sub_188d10(numeric->base.outlineColor,
            numeric->base.drawX + textWidth,
            numeric->base.drawY + textHeight,
            textBuffer);
        if (numeric->base.highlightColor != 0) {
            Redwin_DrawControlOutline((const RedwinControl *)numeric,
                numeric->base.highlightColor);
        }
        break;
    }
    }

    return Redwin_DefaultControlProc(controlInstance, message,
        param1, param2, param3, param4);
}
}
