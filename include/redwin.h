#ifndef DR_REDWIN_H
#define DR_REDWIN_H

#include <stdint.h>
#include "dr_types.h"
/* LP64 unified RedWin UI control layout override (matches port/include_overrides/redwin_control.h).
 * Canonical LP64 offsets:
 *   +0x00 nextSibling, +0x08 parent, +0x10 firstChild
 *   +0x18 classTag (u32), +0x1c reserved10 (u32), +0x20 style (i32), +0x24 reserved18 (u32)
 *   +0x28 userData (void*), +0x30 fontHandle (ulong)
 *   +0x38 outlineColor..altColor (6x i16), +0x44 pad (u32)
 *   +0x48 controlSlots[4] (4x ulong)
 *   +0x68 drawX..drawHeight (4x i32)
 *   +0x78 clipX..clipHeight (4x i32)
 *   +0x88 notifyCallback (void*), +0x90 handler (fn ptr)
 *   +0x98 end of RedwinControlBase (152 bytes, 8-byte aligned)
 */

typedef int (__fastcall *RedwinControlProc)(void *control,
                                            unsigned long message,
                                            unsigned long param1,
                                            unsigned long param2,
                                            unsigned long param3,
                                            unsigned long param4);

typedef struct RedwinControlBase {
    struct RedwinControlBase *nextSibling;    /* +0x00 */
    struct RedwinControlBase *parent;         /* +0x08 */
    struct RedwinControlBase *firstChild;     /* +0x10 */
#ifdef DR_PORT_LP64
    uint32_t classTag;                        /* +0x18 */
    uint32_t reserved10;                      /* +0x1c */
    int style;                                /* +0x20 */
    uint32_t reserved18;                      /* +0x24 */
#else
    unsigned long classTag;                   /* +0x0c */
    unsigned long reserved10;                 /* +0x10 */
    int style;                                /* +0x14 */
    unsigned long reserved18;                 /* +0x18 */
#endif
    void *userData;                           /* +0x28 */
    unsigned long fontHandle;                 /* +0x30 */
    short outlineColor;                       /* +0x38 */
    short fillColor;                          /* +0x3a */
    short highlightColor;                     /* +0x3c */
    short textColor;                          /* +0x3e */
    short shadowColor;                        /* +0x40 */
    short altColor;                           /* +0x42 */
    unsigned long controlSlots[4];            /* +0x48 .. +0x67 */
    int drawX;                                /* +0x68 */
    int drawY;                                /* +0x6c */
    int drawWidth;                            /* +0x70 */
    int drawHeight;                           /* +0x74 */
    int clipX;                                /* +0x78 */
    int clipY;                                /* +0x7c */
    int clipWidth;                            /* +0x80 */
    int clipHeight;                           /* +0x84 */
    void *notifyCallback;                     /* +0x88 */
    RedwinControlProc handler;                /* +0x90 */
} RedwinControlBase;

DR_I386_SIZE_CHECK(DrRedwinControlBaseSizeCheck, sizeof(RedwinControlBase) == 0x68);

typedef struct RedwinScrollControl {
    RedwinControlBase header;                 /* +0x00 .. +0x97 */
    int rangeMin;                             /* +0x98 */
    int rangeMax;                             /* +0x9c */
    int scrollPos;                            /* +0xa0 */
    RedwinControlBase *grabControl;           /* +0xa8 ('GRAB' child) */
} RedwinScrollControl;

DR_I386_SIZE_CHECK(DrRedwinScrollControlSizeCheck, sizeof(RedwinScrollControl) == 0x78);

enum RedwinMessageFlags {
    REDWIN_FLAG_PROPAGATE_SIBLINGS = 0x40000000UL,
    REDWIN_FLAG_PROPAGATE_CHILDREN = 0x80000000UL
};

enum RedwinCoreMessageId {
    REDWIN_CORE_MSG_CREATE        = 0x01,
    REDWIN_CORE_MSG_DESTROY       = 0x02,
    REDWIN_CORE_MSG_UPDATE_STYLE  = 0x03,
    REDWIN_CORE_MSG_SET_APPEAR    = 0x11,
    REDWIN_CORE_MSG_SET_CLIP_RECT = 0x12,
    REDWIN_CORE_MSG_MOUSE_UP      = 0x29,
    REDWIN_CORE_MSG_KEY_FORWARD   = 0x2c,
    REDWIN_CORE_MSG_SET_USER_DATA = 0x80
};

#ifdef __cplusplus
extern "C" {
#endif

int __fastcall Redwin_DefaultControlProc(void *control,
                                         unsigned long message,
                                         unsigned long param1,
                                         unsigned long param2,
                                         unsigned long param3,
                                         unsigned long param4);

int __fastcall Redwin_ScrollControlProc(void *control,
                                        unsigned long message,
                                        unsigned long param1,
                                        unsigned long param2,
                                        unsigned long param3,
                                        unsigned long param4);

/* RVA 0x179100 (@Redwin_NextWordToken@8): ECX=outWord, EDX=text */
const char *__fastcall Redwin_NextWordToken(char *outWord, const char *text);

/* RVA 0x179170 (@Shell_WrapBriefingLine@20) */
const char *__fastcall Shell_WrapBriefingLine(char *outLine,
                                              const char *text,
                                              int fontIndex,
                                              int maxWidth,
                                              int maxChars);

#ifdef __cplusplus
}
#endif

#endif
