#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x189640, 0x189894) (596 bytes).
// Queue symbol: @Redwin_GrabControlProc@24
// Built-in RedWin grab/thumb control ('GRAB', instanceSize 0x84) window procedure.
#include "redwin_control.h"

namespace {

enum {
    REDWIN_MSG_CREATE          = 0x01,
    REDWIN_MSG_SET_STATE       = 0x03,
    REDWIN_MSG_PAINT           = 0x10,
    REDWIN_MSG_MOUSE_MOVE      = 0x20,
    REDWIN_MSG_LEFT_DOWN       = 0x28,
    REDWIN_MSG_LEFT_UP         = 0x29,
    REDWIN_MSG_NOTIFY_CLICK    = 0x30,
    REDWIN_MSG_NOTIFY_PRESS    = 0x31,
    REDWIN_MSG_NOTIFY_GRAB_POS = 0x44,
    REDWIN_MSG_SET_GRAB_POS    = 0x45
};

enum {
    REDWIN_FLAG_HOVERED = 0x00000004u,
    REDWIN_FLAG_PRESSED = 0x00000008u
};

struct RedwinGrabControl {
    RedwinGrabControl *nextSibling;      // +0x00
    RedwinGrabControl *parent;           // +0x08
    RedwinGrabControl *firstChild;       // +0x10
#ifdef DR_PORT_LP64
    unsigned char unknownHeader[0x08];   // +0x18 .. +0x1f
    int flags;                           // +0x20
    unsigned char unknownStyle[0x44];    // +0x24 .. +0x67
    int drawX;                           // +0x68
    int drawY;                           // +0x6c
    int drawWidth;                       // +0x70
    int drawHeight;                      // +0x74
    unsigned char unknownMetrics[0x18];  // +0x78 .. +0x8f
    RedwinControlProc handler;           // +0x90
    unsigned long commandId;             // +0x98
#else
    unsigned char unknownHeader[0x08];   // +0x0c .. +0x13
    unsigned long flags;                 // +0x14
    unsigned char unknownStyle[0x28];    // +0x18 .. +0x3f
    int drawX;                           // +0x40
    int drawY;                           // +0x44
    int drawWidth;                       // +0x48
    int drawHeight;                      // +0x4c
    unsigned char unknownMetrics[0x14];  // +0x50 .. +0x63
    RedwinControlProc handler;           // +0x64
    unsigned long commandId;             // +0x68
#endif
    int minX;                            // +0x6c
    int minY;                            // +0x70
    int maxX;                            // +0x74
    int maxY;                            // +0x78
    int dragOffsetX;                     // +0x7c
    int dragOffsetY;                     // +0x80
};

DR_I386_SIZE_CHECK(DrRedwinGrabControlSizeCheck, sizeof(RedwinGrabControl) == 0x84);

static __inline int Redwin_SendControlMessage(RedwinGrabControl *target,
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

int __fastcall Redwin_GrabControlProc(void *controlInstance,
    unsigned long message, unsigned long param1, unsigned long param2,
    unsigned long param3, unsigned long param4)
{
    RedwinGrabControl *grab = (RedwinGrabControl *)controlInstance;

    switch (message & 0xffffu) {
    case REDWIN_MSG_CREATE:
        grab->commandId = param1;
        grab->minX = grab->drawX;
        grab->minY = grab->drawY;
        grab->maxX = (int)param2 - grab->drawWidth + grab->drawX;
        grab->maxY = (int)param3 - grab->drawHeight + grab->drawY;
        break;

    case REDWIN_MSG_SET_STATE:
        if (param3 == 0 && (grab->flags & REDWIN_FLAG_PRESSED) != 0) {
            grab->flags &= ~REDWIN_FLAG_PRESSED;
            Redwin_SendControlMessage(grab->parent, REDWIN_MSG_NOTIFY_CLICK,
                grab->commandId, 0, 0, 0);
        }
        break;

    case REDWIN_MSG_PAINT:
        Redwin_DrawControl(grab);
        break;

    case REDWIN_MSG_MOUSE_MOVE:
        if ((int)param1 >= grab->drawX &&
            (int)param2 >= grab->drawY &&
            grab->drawX + grab->drawWidth > (int)param1 &&
            grab->drawY + grab->drawHeight > (int)param2) {
            grab->flags |= REDWIN_FLAG_HOVERED;
        } else {
            grab->flags &= ~REDWIN_FLAG_HOVERED;
        }
        if (param3 != 0 && (grab->flags & REDWIN_FLAG_PRESSED) != 0) {
            grab->drawX = (int)param1 + grab->dragOffsetX;
            grab->drawY = (int)param2 + grab->dragOffsetY;
            if (grab->drawX < grab->minX) {
                grab->drawX = grab->minX;
            }
            if (grab->drawY < grab->minY) {
                grab->drawY = grab->minY;
            }
            if (grab->drawX > grab->maxX) {
                grab->drawX = grab->maxX;
            }
            if (grab->drawY > grab->maxY) {
                grab->drawY = grab->maxY;
            }
            Redwin_SendControlMessage(grab->parent, REDWIN_MSG_NOTIFY_GRAB_POS,
                (unsigned long)(grab->drawY - grab->minY),
                (unsigned long)(grab->maxY - grab->minY), 0, 0);
        }
        break;

    case REDWIN_MSG_LEFT_DOWN:
        if ((grab->flags & REDWIN_FLAG_HOVERED) != 0) {
            grab->flags |= REDWIN_FLAG_PRESSED;
        }
        Redwin_SendControlMessage(grab->parent, REDWIN_MSG_NOTIFY_PRESS,
            grab->commandId, 0, 0, 0);
        grab->dragOffsetX = grab->drawX - (int)param1;
        grab->dragOffsetY = grab->drawY - (int)param2;
        break;

    case REDWIN_MSG_LEFT_UP:
        if ((grab->flags & REDWIN_FLAG_PRESSED) != 0) {
            grab->flags &= ~REDWIN_FLAG_PRESSED;
            Redwin_SendControlMessage(grab->parent, REDWIN_MSG_NOTIFY_CLICK,
                grab->commandId, 0, 0, 0);
        }
        break;

    case REDWIN_MSG_SET_GRAB_POS:
        if ((grab->flags & REDWIN_FLAG_PRESSED) == 0) {
            param1 = (unsigned long)((int)param1 - (int)param2);
            if ((int)param1 < 0) {
                param1 = 0;
            }
            grab->drawY = grab->minY + (param1 != 0
                ? ((grab->maxY - grab->minY) * (int)param3) / (int)param1
                : 0);
            return 0;
        }
        break;
    }

    return Redwin_DefaultControlProc(grab, message, param1, param2, param3, param4);
}
}
