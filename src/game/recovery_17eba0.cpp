// LP64 override for src/recovery_17eba0.cpp (RVA 0x17eba0, Shell_TransitionDialogProc).
// Matches unified RedwinControlBase modalResult offset (+0x88 on LP64) and 64-bit params.
#include "dr_types.h"

struct ShellTransitionWindow {
#ifdef DR_PORT_LP64
    char pad_00[0x88];
#else
    char pad_00[0x60];
#endif
    int nextState;
};

extern "C" {
    extern int g_shellTransitionTargetState; // RVA 0x310d54
    extern int g_shellTransitionCountdown;   // RVA 0x312b18

    int __fastcall Shell_BaseWindowProc(
        ShellTransitionWindow* window,
        unsigned long message,
        dr_iptr param1,
        dr_iptr param2,
        dr_iptr param3,
        dr_iptr param4);
}

extern "C" int __fastcall Shell_TransitionDialogProc(
    ShellTransitionWindow* window,
    unsigned long message,
    dr_iptr param1,
    dr_iptr param2,
    dr_iptr param3,
    dr_iptr param4)
{
    unsigned short msgId = (unsigned short)message;
    if (msgId == 1) {
        g_shellTransitionTargetState = (int)param3;
        g_shellTransitionCountdown = (int)param4;
        return 0;
    }
    if (msgId == 3) {
        if (g_shellTransitionCountdown-- < 0) {
            window->nextState = g_shellTransitionTargetState;
        }
    }
    return Shell_BaseWindowProc(window, message, param1, param2, param3, param4);
}
