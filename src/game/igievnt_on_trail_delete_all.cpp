#include "trail.h"
// GOG 2.1.0.46 DKREIGN.EXE: RVA [0xb7410, 0xb7545) (309 bytes).
// Button callback for trail zone 0x3c ("IGI_TRDELA", registered in
// IgiEvnt_InitTrailZones at RVA 0xbee98).
#include <string.h>
#include "igievnt_button_callbacks.h"

struct TrailWaypoint;
struct TrailList;

extern "C" {
void __fastcall provisional_sub_56590(TrailList *trail);
// Unbound callee at RVA 0x35950 (removes item at index from Slist/ListBox).
void __fastcall ListBox_RemoveItem(void *listBox, int index);
void __fastcall Orders_QueueGlobalTrailWaypoints(unsigned owner, int trailNum,
                                                 const TrailList *trail);
void __fastcall Orders_QueueTrail(unsigned owner, UnitList *selectedUnits,
                                  const TrailList *trail);

// Selected waypoint in the pending trail (RVA 0x347278, .data; canonical
// binding _igi_347278).
TrailWaypoint *g_igiSelectedWaypoint = {};
// Pending trail head/tail list (RVA 0x347284, .data; canonical binding
// _g_igiPendingTrail, legacy alias _igi_347284).
TrailList g_igiPendingTrail = {};
}

extern "C" void __fastcall IgiEvnt_OnTrailDeleteAllButton(int event)
{
    if (IgiEvnt_HandleButtonEvent(0x3c, event, 0) == 1) {
        if (provisional_sub_56630(&g_igiPendingTrail, 0, 0, 0, 0)) {
            g_igiSelectedWaypoint = 0;
            provisional_sub_56590(&g_igiPendingTrail);
        } else if (g_igiSelectedTrailIndex != -1) {
            ListBox_RemoveItem(g_igiTrailListBox, g_igiSelectedTrailIndex);
            Orders_QueueGlobalTrailWaypoints(g_viewTeam,
                                             g_igiSelectedGlobalTrailNum, 0);
            ListBox_SetSelectedIndex(g_igiTrailListBox, -1);
            g_igiSelectedTrailIndex = ListBox_GetSelectedItem(
                g_igiTrailListBox, 0, 0, &g_igiSelectedGlobalTrailNum);
            if (g_igiSelectedTrailIndex == -1) {
                // Mutable pointer global, not an external string literal.
                strcpy(g_igiTrailNameBuf, g_igiDefaultTrailName);
            } else {
                char *selectedTrailName;
                if (ListBox_GetSelectedItem(g_igiTrailListBox,
                                            &selectedTrailName, 0, 0) != -1) {
                    strcpy(g_igiTrailNameBuf, selectedTrailName);
                }
            }
            IgiZone_Invalidate(0x42);
        } else if (g_igiSelectedUnit) {
            Orders_QueueTrail(g_viewTeam, &g_igiSelectedUnits, 0);
        }
        IgiEvnt_SetMode(0);
    }
}
