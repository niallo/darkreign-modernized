// GOG 2.1.0.46 DKREIGN.EXE: RVA [0xb7550, 0xb7585) (53 bytes).
// Button callback for trail zone 0x3d ("IGI_TRDELO", registered in
// IgiEvnt_InitTrailZones at RVA 0xbeeb7).
#include "igievnt_button_callbacks.h"

struct TrailWaypoint;
struct TrailList;

extern "C" {
TrailWaypoint *__fastcall Trail_RemoveWaypointGroup(TrailList *trail,
                                                    TrailWaypoint *waypoint);
// Selected waypoint in the pending trail (RVA 0x347278, .data; canonical
// binding _igi_347278).
extern TrailWaypoint *g_igiSelectedWaypoint;
// Pending trail head/tail list (RVA 0x347284, .data; canonical binding
// _g_igiPendingTrail, legacy alias _igi_347284).
extern TrailList g_igiPendingTrail;
}

extern "C" void __fastcall IgiEvnt_OnTrailDeleteOneButton(int event)
{
    if (IgiEvnt_HandleButtonEvent(0x3d, event, 0) == 1) {
        if (g_igiSelectedWaypoint) {
            g_igiSelectedWaypoint = Trail_RemoveWaypointGroup(&g_igiPendingTrail,
                                                   g_igiSelectedWaypoint);
        }
        IgiEvnt_SetMode(0);
    }
}
