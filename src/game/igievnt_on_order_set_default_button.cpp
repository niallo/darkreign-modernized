// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xb7340, 0xb737b).
// Callback registered for zone 0x38 (default behavior order preset).
#include "igievnt_orders.h"

extern "C" void __fastcall IgiEvnt_OnOrderSetDefaultButton(int event)
{
    if (IgiEvnt_HandleButtonEvent(0x38, event, 0) == 1 && g_igiSelectedUnit)
        Orders_QueueDefaultBehavior(g_viewTeam, g_igiSelectionBehaviorA,
                                    g_igiSelectionBehaviorC, g_igiSelectionBehaviorB);
}
