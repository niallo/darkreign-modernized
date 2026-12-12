/* LP64 override for src/redwin_create_control.c (RVA 0x18ae70).
 * Uses unified RedwinControlBase from port/include_overrides/redwin.h and scales
 * the allocated instance size for LP64 pointers/subclass fields.
 */
#include <string.h>
#include "redwin.h"

typedef struct RedwinControlClass {
    struct RedwinControlClass *next;
    unsigned long tag;
    RedwinControlProc handler;
    unsigned int instanceSize;
} RedwinControlClass;

void *__fastcall Game_Allocate(unsigned int size);
void __fastcall Game_FreeSlot(void *slot);
extern RedwinControlClass *g_redwinControlClasses;

static __inline int Redwin_SendControlMessage(RedwinControlBase *control,
                                              unsigned long message,
                                              unsigned long param1,
                                              unsigned long param2,
                                              unsigned long param3,
                                              unsigned long param4) {
    if (control != 0 && control->handler != 0) {
        return control->handler(control, message, param1, param2, param3, param4);
    }
    return -1;
}

void *__fastcall RedWin_CreateControl(unsigned long classTag,
                                      void *parentPtr,
                                      int style,
                                      int x,
                                      int y,
                                      int width,
                                      int height,
                                      unsigned long param1,
                                      unsigned long param2,
                                      unsigned long param3,
                                      unsigned long param4) {
    RedwinControlBase *parent = (RedwinControlBase *)parentPtr;
    RedwinControlClass *controlClass = g_redwinControlClasses;
    while (controlClass != 0) {
        if ((uint32_t)controlClass->tag == (uint32_t)classTag) {
            unsigned int extra = controlClass->instanceSize > 0x68u
                                     ? (controlClass->instanceSize - 0x68u)
                                     : 0u;
            unsigned int allocSize = (unsigned int)sizeof(RedwinControlBase) + extra * 2u + 128u;
            RedwinControlBase *control = (RedwinControlBase *)Game_Allocate(allocSize);
            if (control == 0) {
                return 0;
            }
            memset(control, 0, allocSize);

            if (parent != 0) {
                x += parent->drawX;
                y += parent->drawY;
            }

            control->parent = parent;
            control->nextSibling = 0;
            control->firstChild = 0;
            control->classTag = (uint32_t)classTag;
            control->style = style;
            control->drawX = x;
            control->drawY = y;
            control->drawWidth = width;
            control->drawHeight = height;
            control->clipX = 0;
            control->clipY = 0;
            control->clipWidth = width;
            control->clipHeight = height;
            control->userData = 0;
            control->fontHandle = 0;
            control->outlineColor = 240;
            control->highlightColor = 250;
            control->shadowColor = 208;
            control->notifyCallback = 0;
            control->handler = controlClass->handler;

            if (Redwin_SendControlMessage(control, 1, param1, param2, param3, param4) == 0) {
                if (parent != 0) {
                    control->nextSibling = parent->firstChild;
                    parent->firstChild = control;
                }
                return control;
            }

            Game_FreeSlot(&control);
            return 0;
        }
        controlClass = controlClass->next;
    }
    return 0;
}
