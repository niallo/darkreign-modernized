/* Retail routine at decoded GOG 2.1.0.46 DKREIGN.EXE RVA [0x189030, 0x189293)
 * (611-byte code body; [0x189030, 0x189333) = 771 bytes including 1-byte NOP pad
 * at +0x263, 32-byte switch jump table at 0x189294, and 127-byte switch index
 * table at 0x1892b4).
 *
 * Original C89 unit: D:\Dev\Projects\DarkReign\Shell\redwin.c
 * Canonical symbol: @Redwin_DefaultControlProc@24 (existing binding at 0x189030).
 *
 * Default RedWin UI control window procedure (__fastcall, 6 args, ret 0x10).
 * Propagates child/sibling broadcast flags before dispatching core control
 * messages (DESTROY, UPDATE_STYLE, SET_APPEAR, SET_CLIP_RECT, MOUSE_UP,
 * KEY_FORWARD, SET_USER_DATA).
 *
 * Compiled as C89 (.c) under vc42-squad because retail redwin.c falls off the
 * end of this int-returning function without an explicit return statement on
 * cases 0x03, 0x11, 0x12, 0x29, 0x2c, and 0x80 (leaving whatever value is in
 * EAX), matching retail behavior on those paths.
 */

#include "redwin.h"

void __fastcall Game_FreeSlot(void *slot); /* RVA 0x262e0 (@Game_FreeSlot@4) */

static __inline int Redwin_SendControlMessage(RedwinControlBase *target,
                                              unsigned long message,
                                              unsigned long param1,
                                              unsigned long param2,
                                              unsigned long param3,
                                              unsigned long param4) {
    if (target != 0 && target->handler != 0) {
        return target->handler(target, message, param1, param2, param3, param4);
    }
    return -1;
}

int __fastcall Redwin_DefaultControlProc(void *control,
                                         unsigned long message,
                                         unsigned long param1,
                                         unsigned long param2,
                                         unsigned long param3,
                                         unsigned long param4) {
    if ((message & REDWIN_FLAG_PROPAGATE_CHILDREN) != 0) {
        Redwin_SendControlMessage(((RedwinControlBase *)control)->firstChild,
                                  message | REDWIN_FLAG_PROPAGATE_SIBLINGS,
                                  param1,
                                  param2,
                                  param3,
                                  param4);
    }

    if ((message & REDWIN_FLAG_PROPAGATE_SIBLINGS) != 0) {
        Redwin_SendControlMessage(((RedwinControlBase *)control)->nextSibling,
                                  message,
                                  param1,
                                  param2,
                                  param3,
                                  param4);
    }

    switch (message & 0xffffUL) {
        case REDWIN_CORE_MSG_UPDATE_STYLE:
            if ((((RedwinControlBase *)control)->style & 2) != 0 &&
                ((RedwinControlBase *)control)->parent != 0) {
                ((RedwinControlBase *)control)->style &= ~0xc;
                ((RedwinControlBase *)control)->style |=
                    ((RedwinControlBase *)control)->parent->style & 0xc;
            }
            break;

        case REDWIN_CORE_MSG_SET_APPEAR:
            ((RedwinControlBase *)control)->fontHandle = param1;
            ((RedwinControlBase *)control)->outlineColor = (short)param2;
            ((RedwinControlBase *)control)->fillColor = (short)((int)param2 >> 16);
            ((RedwinControlBase *)control)->highlightColor = (short)param3;
            ((RedwinControlBase *)control)->textColor = (short)((int)param3 >> 16);
            ((RedwinControlBase *)control)->shadowColor = (short)param4;
            ((RedwinControlBase *)control)->altColor = (short)((int)param4 >> 16);
            break;

        case REDWIN_CORE_MSG_SET_CLIP_RECT:
            ((RedwinControlBase *)control)->clipX =
                (int)param1 - ((RedwinControlBase *)control)->drawX;
            ((RedwinControlBase *)control)->clipY =
                (int)param2 - ((RedwinControlBase *)control)->drawY;
            ((RedwinControlBase *)control)->clipWidth = (int)param3;
            ((RedwinControlBase *)control)->clipHeight = (int)param4;
            break;

        case REDWIN_CORE_MSG_MOUSE_UP: {
            RedwinControlBase *child = ((RedwinControlBase *)control)->firstChild;
            while (child != 0) {
                Redwin_SendControlMessage(child,
                                          REDWIN_CORE_MSG_MOUSE_UP,
                                          param1,
                                          param2,
                                          param3,
                                          param4);
                child = child->nextSibling;
            }
            break;
        }

        case REDWIN_CORE_MSG_KEY_FORWARD:
            Redwin_SendControlMessage(((RedwinControlBase *)control)->parent,
                                      REDWIN_CORE_MSG_KEY_FORWARD,
                                      param1,
                                      param2,
                                      param3,
                                      param4);
            break;

        case REDWIN_CORE_MSG_SET_USER_DATA:
            ((RedwinControlBase *)control)->userData = (void *)param1;
            break;

        case REDWIN_CORE_MSG_DESTROY:
            while (((RedwinControlBase *)control)->firstChild != 0) {
                Redwin_SendControlMessage(((RedwinControlBase *)control)->firstChild,
                                          message,
                                          param1,
                                          param2,
                                          param3,
                                          param4);
            }
            if (((RedwinControlBase *)control)->parent != 0) {
                RedwinControlBase *parent = ((RedwinControlBase *)control)->parent;
                RedwinControlBase *cursor = parent->firstChild;
                if (cursor == (RedwinControlBase *)control) {
                    parent->firstChild = ((RedwinControlBase *)control)->nextSibling;
                } else {
                    while (cursor->nextSibling != 0) {
                        if (cursor->nextSibling == (RedwinControlBase *)control) {
                            cursor->nextSibling =
                                ((RedwinControlBase *)control)->nextSibling;
                            break;
                        }
                        cursor = cursor->nextSibling;
                    }
                }
            }
            if (((RedwinControlBase *)control)->userData != 0) {
                Game_FreeSlot(&((RedwinControlBase *)control)->userData);
            }
            Game_FreeSlot(&control);
            return 0;

        default:
            return 0;
    }
}
