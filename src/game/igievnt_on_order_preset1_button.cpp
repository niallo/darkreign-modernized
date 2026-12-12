// GOG 2.1.0.46 DKREIGN.EXE, RVA 0xb6f20, 137 retail bytes.
#include "unitlist_layout.h"

#include "igievnt_button_callbacks.h"

extern "C" void __fastcall IgiEvnt_OnOrderPreset1Button(int event)
{
    if (IgiEvnt_HandleButtonEvent(0x32, event, 0) != 1)
        return;
    if (g_igiSelectedUnit) {
        provisional_Orders_c_routine_at_0xd3590(g_viewTeam, &g_igiSelectedUnits, 0);
        if (g_igiSelectedUnit)
            provisional_Orders_c_routine_at_0xd33d0(g_viewTeam, &g_igiSelectedUnits, 0);
        else
            Gamemsg_Play(g_igiTrailErrorEffect);
        if (g_igiSelectedUnit)
            provisional_Orders_c_routine_at_0xd3210(g_viewTeam, &g_igiSelectedUnits, 2);
        else
            Gamemsg_Play(g_igiTrailErrorEffect);
    } else {
        Gamemsg_Play(g_igiTrailErrorEffect);
    }
}
