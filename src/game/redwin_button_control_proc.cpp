#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x189410, 0x18963c) (556 bytes).
// Queue symbol: @Redwin_ButtonControlProc@24
// Built-in RedWin button control ('BTTN', instanceSize 0x6c) window procedure.
#include "redwin_control.h"

namespace {

enum {
    REDWIN_MSG_CREATE        = 0x01,
    REDWIN_MSG_SET_STATE     = 0x03,
    REDWIN_MSG_PAINT         = 0x10,
    REDWIN_MSG_MOUSE_MOVE    = 0x20,
    REDWIN_MSG_LEFT_DOWN     = 0x28,
    REDWIN_MSG_LEFT_UP       = 0x29,
    REDWIN_MSG_RIGHT_DOWN    = 0x2a,
    REDWIN_MSG_NOTIFY_CLICK  = 0x30,
    REDWIN_MSG_NOTIFY_PRESS  = 0x31,
    REDWIN_MSG_SET_COMMAND   = 0x32,
    REDWIN_MSG_CHILD_FORWARD = 0x70
};

enum {
    REDWIN_FLAG_HOVERED  = 0x00000004u,
    REDWIN_FLAG_PRESSED  = 0x00000008u,
    REDWIN_FLAG_MARKED   = 0x80000000u
};

struct RedwinButtonControl {
    RedwinButtonControl *nextSibling;          // +0x00
    RedwinButtonControl *parent;               // +0x08
    RedwinButtonControl *firstChild;           // +0x10
#ifdef DR_PORT_LP64
    unsigned char unknownHeader[0x08];         // +0x18 .. +0x1f
    int flags;                                 // +0x20
    unsigned char unknownStyle[0x44];          // +0x24 .. +0x67
    int drawX;                                 // +0x68
    int drawY;                                 // +0x6c
    int drawWidth;                             // +0x70
    int drawHeight;                            // +0x74
    unsigned char unknownMetrics[0x18];        // +0x78 .. +0x8f
    RedwinControlProc handler;                 // +0x90
    unsigned long commandId;                   // +0x98
#else
    unsigned char unknownHeader[0x08];         // +0x0c .. +0x13
    unsigned long flags;                       // +0x14
    unsigned char unknownStyle[0x28];          // +0x18 .. +0x3f
    int drawX;                                 // +0x40
    int drawY;                                 // +0x44
    int drawWidth;                             // +0x48
    int drawHeight;                            // +0x4c
    unsigned char unknownMetrics[0x14];        // +0x50 .. +0x63
    RedwinControlProc handler;                 // +0x64
    unsigned long commandId;                   // +0x68
#endif
};

DR_I386_SIZE_CHECK(DrRedwinButtonControlSizeCheck, sizeof(RedwinButtonControl) == 0x6c);

static __inline int Redwin_SendControlMessage(RedwinButtonControl *target,
    unsigned long message, unsigned long param1, unsigned long param2,
    unsigned long param3, unsigned long param4)
{
    if (target != 0 && target->handler != 0) {
        return target->handler(target, message, param1, param2, param3, param4);
    }
    return -2;
}

} // namespace

extern "C" {
void __fastcall Redwin_DrawControl(void *control);
int __fastcall Redwin_DefaultControlProc(void *control, unsigned long message,
    unsigned long param1, unsigned long param2,
    unsigned long param3, unsigned long param4);

int __fastcall Redwin_ButtonControlProc(void *controlInstance,
    unsigned long message, unsigned long param1, unsigned long param2,
    unsigned long param3, unsigned long param4)
{
    RedwinButtonControl *button = (RedwinButtonControl *)controlInstance;

    switch (message & 0xffffu) {
    case REDWIN_MSG_CREATE:
        button->commandId = param1;
        break;

    case REDWIN_MSG_SET_STATE:
        if (param3 == 0) {
            button->flags &= ~REDWIN_FLAG_PRESSED;
        }
        break;

    case REDWIN_MSG_PAINT:
        Redwin_DrawControl(button);
        break;

    case REDWIN_MSG_MOUSE_MOVE:
        if ((int)param1 >= button->drawX &&
            (int)param2 >= button->drawY &&
            button->drawX + button->drawWidth > (int)param1 &&
            button->drawY + button->drawHeight > (int)param2) {
            button->flags |= REDWIN_FLAG_HOVERED;
        } else {
            button->flags &= ~REDWIN_FLAG_HOVERED;
        }
        break;

    case REDWIN_MSG_LEFT_DOWN:
        if ((button->flags & REDWIN_FLAG_HOVERED) != 0) {
            button->flags |= REDWIN_FLAG_PRESSED;
        }
        Redwin_SendControlMessage(button->parent, REDWIN_MSG_NOTIFY_PRESS,
            button->commandId, 0, 0, 0);
        break;

    case REDWIN_MSG_LEFT_UP: {
        RedwinButtonControl *parent = button->parent;
        RedwinButtonControl *child;
        int stillAttached;

        if ((button->flags & REDWIN_FLAG_PRESSED) != 0 &&
            (button->flags & REDWIN_FLAG_HOVERED) != 0) {
            Redwin_SendControlMessage(parent, REDWIN_MSG_NOTIFY_CLICK,
                button->commandId, 0, 0, 0);
        }

        stillAttached = 0;
        for (child = parent->firstChild; child != 0 && !stillAttached;
             child = child->nextSibling) {
            if (child == button) {
                stillAttached = 1;
            }
        }
        if (!stillAttached) {
            return 1;
        }
        button->flags &= ~REDWIN_FLAG_PRESSED;
        break;
    }

    case REDWIN_MSG_RIGHT_DOWN:
        button->flags |= REDWIN_FLAG_MARKED;
        break;

    case REDWIN_MSG_SET_COMMAND:
        button->commandId = param1;
        break;

    case REDWIN_MSG_CHILD_FORWARD:
        if (button->firstChild != 0) {
            return Redwin_SendControlMessage(button->firstChild, message,
                param1, param2, param3, param4);
        }
        break;
    }

    return Redwin_DefaultControlProc(controlInstance, message,
        param1, param2, param3, param4);
}
}
