// LP64 override for src/recovery_188fc0.cpp (RVA 0x188fc0, Redwin_HitTestControl).
// Uses unified RedwinControlBase layout from port/include_overrides/redwin.h.
#include "redwin.h"

extern "C" {
RedwinControlBase* __fastcall Redwin_HitTestControl(RedwinControlBase* ctrl, int x, int y) {
    while (ctrl) {
        if (x >= ctrl->drawX &&
            y >= ctrl->drawY &&
            ctrl->drawX + ctrl->drawWidth > x &&
            ctrl->drawY + ctrl->drawHeight > y) {
            if (ctrl->firstChild) {
                RedwinControlBase* hit = Redwin_HitTestControl(ctrl->firstChild, x, y);
                if (hit) {
                    return hit;
                }
            }
            return (ctrl->style & 1) ? 0 : ctrl;
        }
        ctrl = ctrl->nextSibling;
    }
    return 0;
}
}
