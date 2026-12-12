#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xbdc50, 0xbdd21) (209 bytes).
// Queue symbol: @IgiEvnt_InitEditBox@56.
// Igievnt.c edit-box zone initialization helper.
// Original function spelling and unclassified EditBox fields remain provisional.
#include <stddef.h>
#include <string.h>

struct IgiEditBoxZoneData {
    unsigned short textX;        // +0x24 (0x343dd0)
    unsigned short textY;        // +0x26 (0x343dd2)
    unsigned short textWidth;    // +0x28 (0x343dd4)
    unsigned char editActive;    // +0x2a (0x343dd6)
    unsigned char pad2b;         // +0x2b
    unsigned char editBox[56];   // +0x2c..0x63 (EditBox state, 56 bytes)
    char *text;                  // +0x64 (0x343e10)
    int maxLen;                  // +0x68 (0x343e14)
    unsigned short flags;        // +0x6c (0x343e18)
    unsigned short pad6e;        // +0x6e
    int fontIndex;               // +0x70 (0x343e1c)
};

// Scope-local view of the 116-byte zone record at RVA 0x343dac (_zones).
struct IgiEditZoneRecord {
    int id;                      // +0x00
    int state;                   // +0x04
    int type;                    // +0x08
    unsigned short left;         // +0x0c
    unsigned short top;          // +0x0e
    unsigned short right;        // +0x10
    unsigned short bottom;       // +0x12
    unsigned short value;        // +0x14
    unsigned char dirty;         // +0x16
    unsigned char visible;       // +0x17
    unsigned long argument;      // +0x18
    IgiEditZoneRecord *nextActive;     // +0x1c
    IgiEditZoneRecord *previousActive; // +0x20
    IgiEditBoxZoneData edit;     // +0x24..0x73
};

DR_I386_SIZE_CHECK(ZoneStrideCheck, sizeof(IgiEditZoneRecord) == 116);
DR_I386_SIZE_CHECK(ZoneTextXCheck, offsetof(IgiEditZoneRecord, edit.textX) == 0x24);
DR_I386_SIZE_CHECK(ZoneTextYCheck, offsetof(IgiEditZoneRecord, edit.textY) == 0x26);
DR_I386_SIZE_CHECK(ZoneTextWidthCheck, offsetof(IgiEditZoneRecord, edit.textWidth) == 0x28);
DR_I386_SIZE_CHECK(ZoneEditActiveCheck, offsetof(IgiEditZoneRecord, edit.editActive) == 0x2a);
DR_I386_SIZE_CHECK(ZoneTextCheck, offsetof(IgiEditZoneRecord, edit.text) == 0x64);
DR_I386_SIZE_CHECK(ZoneMaxLenCheck, offsetof(IgiEditZoneRecord, edit.maxLen) == 0x68);
DR_I386_SIZE_CHECK(ZoneFlagsCheck, offsetof(IgiEditZoneRecord, edit.flags) == 0x6c);
DR_I386_SIZE_CHECK(ZoneFontIndexCheck, offsetof(IgiEditZoneRecord, edit.fontIndex) == 0x70);

extern "C" {
extern IgiEditZoneRecord zones[98]; // .data RVA 0x343dac (_zones)

void __fastcall IgiZone_Init(int zoneId, int type, unsigned short left, unsigned short top,
                             unsigned short right, unsigned short bottom,
                             unsigned short value, void *callback); // RVA 0x66610 (@IgiZone_Init@32)
}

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
                 value, callback);
    strcpy(textBuf, initialText);
    zones[zoneId].edit.textX = (unsigned short)(x + marginX);
    zones[zoneId].edit.textY = (unsigned short)(y + marginY);
    zones[zoneId].edit.textWidth = (unsigned short)(width - marginX * 2);
    zones[zoneId].edit.text = textBuf;
    zones[zoneId].edit.editActive = 0;
    zones[zoneId].edit.maxLen = maxLen;
    zones[zoneId].edit.flags = flags;
    zones[zoneId].edit.fontIndex = fontIndex;
}
