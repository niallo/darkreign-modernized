#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xbdc50, 0xbdd21) (209 bytes).
// Queue symbol: @IgiEvnt_InitEditBox@56.
// Igievnt.c edit-box zone initialization helper.
// Original function spelling and unclassified EditBox fields remain provisional.
#include <stddef.h>
#include <string.h>

#include "igizone.h"

extern "C" void __fastcall IgiEvnt_InitEditBox(
    int zoneId,
    void *callback,
    unsigned short x,
    unsigned short y,
    unsigned short width,
    unsigned short height,
    unsigned short marginX,
    unsigned short marginY,
    char *textBuf,
    int maxLen,
    const char *initialText,
    unsigned short flags,
    int fontIndex,
    unsigned short value)
{
    IgiZone_Init(zoneId, 1, x, y,
                 (unsigned short)(x + width - 1),
                 (unsigned short)(y + height - 1),
                 value, reinterpret_cast<dr_uptr>(callback));
    strcpy(textBuf, initialText);
    zones[zoneId].chat.textX = (unsigned short)(x + marginX);
    zones[zoneId].chat.textY = (unsigned short)(y + marginY);
    zones[zoneId].chat.textWidth = (unsigned short)(width - marginX * 2);
    zones[zoneId].chat.text = textBuf;
    zones[zoneId].chat.editing = 0;
    zones[zoneId].chat.maxLen = maxLen;
    zones[zoneId].chat.flags = flags;
    zones[zoneId].chat.fontIndex = fontIndex;
}
