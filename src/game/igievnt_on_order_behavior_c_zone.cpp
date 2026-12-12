// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xb72a0, 0xb7336) (150 bytes).
// Callback registered for zone 0x37 (order behavior C selector) by IgiEvnt_InitOrderZones.
#include "igizone.h"
#include "igievnt_button_callbacks.h"

extern "C" void __fastcall IgiEvnt_OnOrderBehaviorCZone(int eventCode)
{
    switch (eventCode) {
    case 0:
        IgiZone_Invalidate(0x37);
        Igidisp_DrawZone(0x37);
        break;
    case 2:
        if (g_igiInputEventType == 0x200) {
            if (g_igiSelectedUnit) {
                int level = (g_igiInputMouseX - zones[0x37].lx) / 30;
                if (g_igiSelectedUnit) {
                    if (level >= 2)
                        level = 2;
                    if (level <= 0)
                        level = 0;
                    provisional_Orders_c_routine_at_0xd3590(g_viewTeam, &g_igiSelectedUnits, level);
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
