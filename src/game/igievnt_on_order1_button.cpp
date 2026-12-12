// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xb6e00, 0xb6e54).
// Callback registered for IGI_ORORD1 by IgiEvnt_InitOrderZones.
#include "igievnt_orders.h"

extern "C" void __fastcall IgiEvnt_OnOrder1Button(int event)
{
    if (IgiEvnt_HandleButtonEvent(0x2f, event, 0) == 1) {
        if (g_igiSelectedUnit) {
            if (g_igiSelectionCommonOrderParam == 0)
                provisional_Orders_c_routine_at_0xd6440(g_viewTeam, &g_igiSelectedUnits);
            else
                provisional_Orders_c_routine_at_0xd6280(g_viewTeam, &g_igiSelectedUnits, 0);
        } else {
            Gamemsg_Play(g_igiTrailErrorEffect);
        }
    }
}
