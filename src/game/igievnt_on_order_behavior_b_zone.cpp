// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xb7160, 0xb71f9), 153 retail bytes.
// Callback registered for zone 0x35 (order behavior B selector).
#include "igizone.h"
#include "igievnt_button_callbacks.h"

extern "C" void __fastcall IgiEvnt_OnOrderBehaviorBZone(int eventCode)
{
    switch (eventCode) {
    case 0:
        IgiZone_Invalidate(0x35);
        Igidisp_DrawZone(0x35);
        break;
    case 2:
        if (g_igiInputEventType == 0x200) {
            if (g_igiSelectedUnit) {
                int level = ((int)zones[0x35].lx - g_igiInputMouseX) / 30 + 2;
                if (g_igiSelectedUnit) {
                    if (level >= 2)
                        level = 2;
                    if (level <= 0)
                        level = 0;
                    provisional_Orders_c_routine_at_0xd33d0(g_viewTeam, &g_igiSelectedUnits, level);
                } else {
                    Gamemsg_Play(g_igiTrailErrorEffect);
                }
            } else {
                Gamemsg_Play(g_igiTrailErrorEffect);
            }
        }
        break;
    }
}
