// GOG 2.1.0.46 DKREIGN.EXE: RVA [0xb73e0, 0xb7405) (37 retail bytes).
// Trails panel "Move" button callback (IGI_TRMOVE, zone 0x3b).
// Original source spelling and global name for RVA 0x347294 remain provisional.
#include "igievnt_button_callbacks.h"

extern "C" {
// GOG 2.1.0.46 DKREIGN.EXE RVA 0x347294 (.data, legacy _igi_347294):
// 1-byte trail mode/create flag; cleared to 0 here before entering mode 6.
extern unsigned char g_igiTrailCreateFlag;
}

extern "C" void __fastcall IgiEvnt_OnTrailMoveButton(int event)
{
    if (IgiEvnt_HandleButtonEvent(0x3b, event, 3) == 1) {
        g_igiTrailCreateFlag = 0;
        IgiEvnt_SetMode(6);
    }
}
