#include "dr_types.h"
// Retail provenance: RVA 0x179bf0, size 91 B (queue symbol: provisional_sub_179bf0)

extern "C" void* __fastcall RedWin_CreateControl(
    int controlType,
    void* parent,
    int flags,
    int x,
    int y,
    int width,
    int height,
    dr_iptr param,
    dr_iptr styleA,
    dr_iptr styleB,
    dr_iptr styleC);

extern "C" void* __fastcall Shell_CreateAltTextButton(
    void* parent,
    int x,
    int y,
    int width,
    int height,
    dr_iptr buttonParam,
    dr_iptr textParam)
{
    void* button = RedWin_CreateControl(
        0x4254544e,
        parent,
        0,
        x,
        y,
        width,
        height,
        buttonParam,
        0,
        0,
        0);
    if (button != 0) {
        RedWin_CreateControl(
            0x54455854,
            button,
            0xa3,
            0,
            0,
            width,
            height,
            textParam,
            0xf,
            0x10,
            0x11);
    }
    return button;
}
