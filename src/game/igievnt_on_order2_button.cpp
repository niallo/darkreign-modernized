// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xb6e60, 0xb6eb4).
// Callback registered for IGI_ORORD2 by IgiEvnt_InitOrderZones.
#include "igievnt_orders.h"

extern "C" void __fastcall IgiEvnt_OnOrder2Button(int event)
{
    if (IgiEvnt_HandleButtonEvent(0x30, event, 0) == 1) {
        if (g_igiSelectedUnit) {
            if (g_igiSelectionCommonOrderParam == 1)
                provisional_Orders_c_routine_at_0xd6440(g_viewTeam, &g_igiSelectedUnits);
            else
                provisional_Orders_c_routine_at_0xd6280(g_viewTeam, &g_igiSelectedUnits, 1);
        } else {
            Gamemsg_Play(g_igiTrailErrorEffect);
        }
    }
}
