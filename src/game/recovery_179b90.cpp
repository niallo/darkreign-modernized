#include "dr_types.h"
// Retail RVA: 0x179b90 (91 B), profile: vc42-squad
// Queue symbol: provisional_sub_179b90 -> @Shell_CreateTextButton@28

extern "C" {
void* __fastcall RedWin_CreateControl(unsigned int typeTag, void* parent, int flags,
                                      int x, int y, int width, int height,
                                      dr_iptr param7, dr_iptr param8, dr_iptr param9, dr_iptr param10);

void* __fastcall Shell_CreateTextButton(void* parent, int x, int y, int width, int height,
                                        dr_iptr controlId, dr_iptr textParam) {
    void* button = RedWin_CreateControl(0x4254544e, parent, 0, x, y, width, height,
                                        controlId, 0, 0, 0);
    if (button != 0) {
        RedWin_CreateControl(0x54455854, button, 0xa3, 0, 0, width, height,
                             textParam, 2, 3, 4);
    }
    return button;
}
}
