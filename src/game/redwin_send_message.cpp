// LP64 override for src/redwin_send_message.cpp (RVA 0x188f80).
// Matches unified RedwinControlBase layout (handler at +0x90).
#include "redwin.h"

extern "C" int __fastcall Redwin_SendMessage(
    RedwinControlBase *control,
    unsigned long message,
    unsigned long param1, unsigned long param2, unsigned long param3, unsigned long param4) {
    if (!control || !control->handler) {
        return -2;
    }
    return control->handler(control, message, param1, param2, param3, param4);
}
