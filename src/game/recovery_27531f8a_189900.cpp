// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x189900, 0x189dac) (1196 bytes).
// Queue symbol: @Redwin_ScrollControlProc@24
// Built-in RedWin scrollbar control ('SCRL', instanceSize 0x78) window procedure.
// Creates child up/down 'BTTN' controls and 'GRAB' thumb control on CREATE,
// handles auto-repeat scroll on UPDATE_STYLE (0x03), paints via Redwin_DrawControl,
// tracks arrow press state, converts 'GRAB' position notifications (0x44) into
// parent scroll notifications (0x50), updates range/pos on 0x45, and returns
// current scrollPos on 0x46.
#include "redwin.h"

namespace {

enum {
    REDWIN_MSG_PAINT           = 0x10,
    REDWIN_MSG_NOTIFY_CLICK    = 0x30,
    REDWIN_MSG_NOTIFY_PRESS    = 0x31,
    REDWIN_MSG_NOTIFY_GRAB_POS = 0x44,
    REDWIN_MSG_SET_SCROLL_INFO = 0x45,
    REDWIN_MSG_GET_SCROLL_POS  = 0x46,
    REDWIN_MSG_SCROLL_CHANGED  = 0x50
};

static __inline int Redwin_SendControlMessage(RedwinControlBase *target,
                                              unsigned long message,
                                              unsigned long param1,
                                              unsigned long param2,
                                              unsigned long param3,
                                              unsigned long param4)
{
    if (target != 0 && target->handler != 0) {
        return target->handler(target, message, param1, param2, param3, param4);
    }
    return -2;
}

} // namespace

extern "C" {

extern int g_redwinScrollWidth;       // RVA 0x20f084 (_g_redwinScrollWidth)
extern int g_redwinScrollStepHeight;  // RVA 0x20f088 (_g_redwinScrollStepHeight)
extern void *g_redwinScrollGraphic;   // RVA 0x20f08c (_g_redwinScrollGraphic)
extern void *g_redwinScrollBarGraphic;// RVA 0x20f090 (_g_redwinScrollBarGraphic)

void __fastcall Redwin_DrawControl(void *control); // RVA 0x188e90 (@Redwin_DrawControl@4)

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
                                      unsigned long param4); // RVA 0x18ae70 (@RedWin_CreateControl@44)

void *__fastcall Redwin_FindChunk(void *resource,
                                  unsigned long chunkTag); // RVA 0x18c360 (@Redwin_FindChunk@8)

int __fastcall Redwin_ScrollControlProc(void *controlInstance,
                                        unsigned long message,
                                        unsigned long param1,
                                        unsigned long param2,
                                        unsigned long param3,
                                        unsigned long param4)
{
    RedwinScrollControl *scroll = (RedwinScrollControl *)controlInstance;

    switch (message & 0xffffu) {
    case REDWIN_CORE_MSG_CREATE: {
        scroll->rangeMin = (int)param1;
        scroll->rangeMax = (int)param2;
        scroll->scrollPos = (int)param3;

        void *pixelChunk = Redwin_FindChunk(
            param4 == 0 ? g_redwinScrollGraphic : g_redwinScrollBarGraphic,
            0x5049584cUL);

        RedwinControlBase *upButton = (RedwinControlBase *)RedWin_CreateControl(
            0x4254544eUL, // 'BTTN'
            scroll,
            0,
            0,
            0,
            g_redwinScrollWidth,
            g_redwinScrollStepHeight,
            1,
            0,
            0,
            0);
        scroll->header.controlSlots[0] = (unsigned long)upButton;
        Redwin_SendControlMessage(
            upButton,
            REDWIN_CORE_MSG_SET_APPEAR,
            (unsigned long)pixelChunk,
            0,
            0,
            (unsigned long)(g_redwinScrollStepHeight << 16));

        RedwinControlBase *downButton = (RedwinControlBase *)RedWin_CreateControl(
            0x4254544eUL, // 'BTTN'
            scroll,
            0,
            0,
            scroll->header.drawHeight - g_redwinScrollStepHeight,
            g_redwinScrollWidth,
            g_redwinScrollStepHeight,
            2,
            0,
            0,
            0);
        scroll->header.controlSlots[2] = (unsigned long)downButton;
        Redwin_SendControlMessage(
            downButton,
            REDWIN_CORE_MSG_SET_APPEAR,
            (unsigned long)pixelChunk,
            (unsigned long)((g_redwinScrollStepHeight * 3) << 16),
            (unsigned long)((g_redwinScrollStepHeight * 3) << 16),
            (unsigned long)((g_redwinScrollStepHeight * 4) << 16));

        RedwinControlBase *grabControl = (RedwinControlBase *)RedWin_CreateControl(
            0x47524142UL, // 'GRAB'
            scroll,
            0,
            0,
            g_redwinScrollStepHeight,
            g_redwinScrollWidth,
            g_redwinScrollStepHeight,
            3,
            (unsigned long)g_redwinScrollWidth,
            (unsigned long)(scroll->header.drawHeight - g_redwinScrollStepHeight * 2),
            0);
        Redwin_SendControlMessage(
            grabControl,
            REDWIN_CORE_MSG_SET_APPEAR,
            (unsigned long)pixelChunk,
            (unsigned long)((g_redwinScrollStepHeight * 2) << 16),
            (unsigned long)((g_redwinScrollStepHeight * 2) << 16),
            (unsigned long)((g_redwinScrollStepHeight * 2) << 16));

        scroll->grabControl = grabControl;
        scroll->header.controlSlots[1] = 0;
        scroll->header.controlSlots[3] = 0;
        break;
    }

    case REDWIN_CORE_MSG_UPDATE_STYLE: {
        RedwinControlBase *upButton = (RedwinControlBase *)scroll->header.controlSlots[0];
        if ((int)param1 >= upButton->drawX &&
            (int)param2 >= upButton->drawY &&
            upButton->drawX + upButton->drawWidth > (int)param1 &&
            upButton->drawY + upButton->drawHeight > (int)param2 &&
            scroll->header.controlSlots[1] != 0) {
            Redwin_SendControlMessage(
                scroll->header.parent,
                REDWIN_MSG_SCROLL_CHANGED,
                (unsigned long)(scroll->scrollPos - 1),
                0,
                0,
                0);
            break;
        }
        RedwinControlBase *downButton = (RedwinControlBase *)scroll->header.controlSlots[2];
        if ((int)param1 >= downButton->drawX &&
            (int)param2 >= downButton->drawY &&
            downButton->drawX + downButton->drawWidth > (int)param1 &&
            downButton->drawY + downButton->drawHeight > (int)param2 &&
            scroll->header.controlSlots[3] != 0) {
            Redwin_SendControlMessage(
                scroll->header.parent,
                REDWIN_MSG_SCROLL_CHANGED,
                (unsigned long)(scroll->scrollPos + 1),
                0,
                0,
                0);
        }
        break;
    }

    case REDWIN_MSG_PAINT:
        Redwin_DrawControl(scroll);
        break;

    case REDWIN_CORE_MSG_MOUSE_UP:
        scroll->header.controlSlots[1] = 0;
        scroll->header.controlSlots[3] = 0;
        break;

    case REDWIN_CORE_MSG_KEY_FORWARD:
        Redwin_SendControlMessage(
            scroll->header.parent,
            REDWIN_CORE_MSG_KEY_FORWARD,
            param1,
            param2,
            param3,
            param4);
        break;

    case REDWIN_MSG_NOTIFY_CLICK:
        scroll->header.controlSlots[1] = 0;
        scroll->header.controlSlots[3] = 0;
        break;

    case REDWIN_MSG_NOTIFY_PRESS:
        if (param1 == 1) {
            scroll->header.controlSlots[1] = 1;
            scroll->header.controlSlots[3] = 0;
            Redwin_SendControlMessage(
                scroll->header.parent,
                REDWIN_MSG_SCROLL_CHANGED,
                (unsigned long)(scroll->scrollPos - 1),
                0,
                0,
                0);
        } else if (param1 == 2) {
            scroll->header.controlSlots[1] = 0;
            scroll->header.controlSlots[3] = 1;
            Redwin_SendControlMessage(
                scroll->header.parent,
                REDWIN_MSG_SCROLL_CHANGED,
                (unsigned long)(scroll->scrollPos + 1),
                0,
                0,
                0);
        } else if (param1 == 3) {
            Redwin_SendControlMessage(
                scroll->header.parent,
                REDWIN_MSG_SCROLL_CHANGED,
                (unsigned long)scroll->scrollPos,
                0,
                0,
                0);
        }
        break;

    case REDWIN_MSG_NOTIFY_GRAB_POS: {
        param3 = (unsigned long)(scroll->rangeMin - scroll->rangeMax);
        int roundingBias = ((int)param3 > 0) ? (((int)param2 / (int)param3) / 2) : 0;
        if ((int)param3 < 0) {
            param3 = 0;
        }
        param4 = (unsigned long)(((int)param1 + roundingBias) * (int)param3 / (int)param2);
        Redwin_SendControlMessage(
            scroll->header.parent,
            REDWIN_MSG_SCROLL_CHANGED,
            param4,
            0,
            0,
            0);
        break;
    }

    case REDWIN_MSG_SET_SCROLL_INFO:
        if ((int)param1 >= 0) {
            scroll->rangeMin = (int)param1;
        }
        if ((int)param2 >= 0) {
            scroll->rangeMax = (int)param2;
        }
        if ((int)param3 >= 0) {
            scroll->scrollPos = (int)param3;
        }
        Redwin_SendControlMessage(
            scroll->grabControl,
            REDWIN_MSG_SET_SCROLL_INFO,
            (unsigned long)scroll->rangeMin,
            (unsigned long)scroll->rangeMax,
            (unsigned long)scroll->scrollPos,
            0);
        break;

    case REDWIN_MSG_GET_SCROLL_POS:
        return scroll->scrollPos;
    }

    return Redwin_DefaultControlProc(scroll, message, param1, param2, param3, param4);
}

} // extern "C"
