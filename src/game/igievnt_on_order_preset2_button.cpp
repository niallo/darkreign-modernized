// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xb6fb0, 0xb7039).
// Callback registered for zone 0x33 / IGI_ORPRE2.
#include "igievnt_orders.h"

extern "C" void __fastcall IgiEvnt_OnOrderPreset2Button(int event)
{
    if (IgiEvnt_HandleButtonEvent(0x33, event, 0) != 1)
        return;
    if (g_igiSelectedUnit) {
        provisional_Orders_c_routine_at_0xd3590(g_viewTeam, &g_igiSelectedUnits, 2);
        if (g_igiSelectedUnit)
            provisional_Orders_c_routine_at_0xd33d0(g_viewTeam, &g_igiSelectedUnits, 0);
        else
            Gamemsg_Play(g_igiTrailErrorEffect);
        if (g_igiSelectedUnit)
            provisional_Orders_c_routine_at_0xd3210(g_viewTeam, &g_igiSelectedUnits, 1);
        else
            Gamemsg_Play(g_igiTrailErrorEffect);
    } else {
        Gamemsg_Play(g_igiTrailErrorEffect);
    }
}
