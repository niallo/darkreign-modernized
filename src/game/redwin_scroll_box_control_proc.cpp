#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x18a6a0, 0x18a8b7) (535 bytes).
// Queue symbol: @Redwin_ScrollBoxControlProc@24.
// Built-in RedWin scroll-box ('SBOX') control window procedure.
// Creates child 'SCRL' (scrollbar) and 'LIST' (list) controls on creation,
// draws via Redwin_DrawControl on paint, and forwards scrollbar/list messages
// before delegating to Redwin_DefaultControlProc.
#include "redwin_control.h"

struct RedwinControlNode {
    RedwinControl base;
    unsigned char unknownControlBody[0x14];   // +0x50 .. +0x63

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_100_0[4];
#endif
    RedwinControlProc handler;                // +0x90 (LP64) / +0x64 (i386)
};

DR_I386_SIZE_CHECK(DrRedwinControlNodeSizeCheck, sizeof(RedwinControlNode) == 0x68);

struct RedwinScrollBoxControl {
    RedwinControlNode node;                   // +0x00 .. +0x67
    RedwinControlNode *scrollControl;         // +0x68 ('SCRL' child)
    RedwinControlNode *listControl;           // +0x6c ('LIST' child)
};

DR_I386_SIZE_CHECK(DrRedwinScrollBoxControlSizeCheck, sizeof(RedwinScrollBoxControl) == 0x70);

extern "C" {
extern int g_redwinScrollWidth;               // RVA 0x20f084 (_g_redwinScrollWidth)

void * __fastcall RedWin_CreateControl(unsigned long classTag,
                                       void *parent,
                                       int style,
                                       int x,
                                       int y,
                                       int width,
                                       int height,
                                       unsigned long param1,
                                       unsigned long param2,
                                       unsigned long param3,
                                       unsigned long param4); // RVA 0x18ae70
void __fastcall Redwin_DrawControl(void *control);            // RVA 0x188e90
int __fastcall Redwin_DefaultControlProc(void *control,
                                         unsigned long message,
                                         unsigned long param1,
                                         unsigned long param2,
                                         unsigned long param3,
                                         unsigned long param4); // RVA 0x189030

static inline void Redwin_DispatchChildMessage(RedwinControlNode *child,
                                               unsigned long message,
                                               unsigned long param1,
                                               unsigned long param2,
                                               unsigned long param3,
                                               unsigned long param4) {
    if (child != 0 && child->handler != 0) {
        child->handler(child, message, param1, param2, param3, param4);
    }
}

int __fastcall Redwin_ScrollBoxControlProc(void *controlInstance,
                                           unsigned long message,
                                           unsigned long param1,
                                           unsigned long param2,
                                           unsigned long param3,
                                           unsigned long param4) {
    RedwinScrollBoxControl *control = (RedwinScrollBoxControl *)controlInstance;

    switch (message & 0xffff) {
    case 0x01:
        control->scrollControl = (RedwinControlNode *)RedWin_CreateControl(
            'SCRL',
            control,
            0,
            control->node.base.drawWidth - g_redwinScrollWidth,
            0,
            g_redwinScrollWidth,
            control->node.base.drawHeight,
            0,
            0,
            0,
            (int)param1 >= 8);
        control->listControl = (RedwinControlNode *)RedWin_CreateControl(
            'LIST',
            control,
            1,
            0,
            0,
            control->node.base.drawWidth - g_redwinScrollWidth,
            control->node.base.drawHeight,
            param1,
            (unsigned long)control->scrollControl,
            0,
            0);
        control->node.base.outlineColor = 0xf0;
        break;
    case 0x10:
        Redwin_DrawControl(control);
        break;
    case 0x29:
        Redwin_DispatchChildMessage(
            control->scrollControl, 0x29, param1, param2, param3, param4);
        break;
    case 0x50:
        Redwin_DispatchChildMessage(
            control->listControl, 0x50, param1, 0, 0, 0);
        break;
    case 0x60:
        Redwin_DispatchChildMessage(
            control->listControl, 0x60, param1, param2, param3, param4);
        break;
    case 0x61:
        Redwin_DispatchChildMessage(
            control->listControl, 0x61, param1, param2, param3, param4);
        break;
    case 0x63:
        Redwin_DispatchChildMessage(
            control->listControl, 0x63, param1, param2, param3, param4);
        break;
    }

    return Redwin_DefaultControlProc(
        control, message, param1, param2, param3, param4);
}
}
