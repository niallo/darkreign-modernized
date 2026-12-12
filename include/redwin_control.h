#ifndef DR_REDWIN_CONTROL_H
#define DR_REDWIN_CONTROL_H

#include "dr_types.h"
// LP64 unified RedWin control layout prefix (matches port/include_overrides/redwin.h):
//   outlineColor at +0x38, drawX..drawHeight at +0x68..+0x77, sizeof == 0x78.

struct RedwinControl {
#ifdef DR_PORT_LP64
    unsigned char unknownControlPrefix[0x38]; // +0x00 .. +0x37
    short outlineColor;                       // +0x38
    unsigned char unknownControlConfig[0x2e]; // +0x3a .. +0x67
#else
    unsigned char unknownControlPrefix[0x24];
    short outlineColor;                       // +0x24
    unsigned char unknownControlConfig[0x1a]; // +0x26 .. +0x3f
#endif
    int drawX;                                // +0x68 (LP64) / +0x40 (i386)
    int drawY;                                // +0x6c / +0x44
    int drawWidth;                            // +0x70 / +0x48
    int drawHeight;                           // +0x74 / +0x4c
};

DR_I386_SIZE_CHECK(DrRedwinControlPrefixSizeCheck, sizeof(RedwinControl) == 0x50);

typedef int (__fastcall *RedwinControlProc)(void *control,
                                            unsigned long message,
                                            unsigned long param1,
                                            unsigned long param2,
                                            unsigned long param3,
                                            unsigned long param4);

struct RedwinControlClass {
    RedwinControlClass *next;
    unsigned long tag;
    RedwinControlProc handler;
    unsigned int instanceSize;
};

DR_I386_SIZE_CHECK(DrRedwinControlClassSizeCheck, sizeof(RedwinControlClass) == 0x10);

#endif
