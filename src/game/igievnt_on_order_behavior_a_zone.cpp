// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xb7200, 0xb7296), 150 retail bytes.
// Callback registered for zone 0x36 (order behavior A selector).
#include "igizone.h"
#include "igievnt_button_callbacks.h"

extern "C" void __fastcall IgiEvnt_OnOrderBehaviorAZone(int eventCode)
{
    switch (eventCode) {
    case 0:
        IgiZone_Invalidate(0x36);
        Igidisp_DrawZone(0x36);
        break;
    case 2:
        if (g_igiInputEventType == 0x200) {
            if (g_igiSelectedUnit) {
                int choice = (g_igiInputMouseX - zones[0x36].lx) / 30;
                if (g_igiSelectedUnit) {
                    if (choice >= 2)
                        choice = 2;
                    if (choice <= 0)
                        choice = 0;
                    provisional_Orders_c_routine_at_0xd3210(g_viewTeam, &g_igiSelectedUnits, choice);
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
