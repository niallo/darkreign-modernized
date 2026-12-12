// GOG 2.1.0.46 DKREIGN.EXE: RVA [0xb7870, 0xb7a5d) (493 bytes).
// Button callback for trail zone 0x40 ("IGI_TRGLOB", registered in
// IgiEvnt_InitTrailZones at RVA 0xbeef4).
#include <stdio.h>
#include <string.h>

#include "igievnt_button_callbacks.h"
#include "igizone.h"
#include "team_data_trails.h"
#include "trail.h"

extern "C" {
void __fastcall Slist_AddItem(void *list, int key, const char *text,
                              void *data, int itemId, int maxWidth);

// Format string for auto-named global trails (RVA 0x343cb8, .data).
extern const char *g_igiGlobalTrailNameFormat;
// Sequence number incremented when creating a new global trail (RVA 0x347270, .data).
extern unsigned short g_igiGlobalTrailSeqNum;
// Currently selected waypoint in the pending trail (RVA 0x347278, .data).
extern TrailWaypoint *g_igiSelectedWaypoint;
// Pending trail waypoint list (RVA 0x347284, .data).
extern TrailList g_igiPendingTrail;
// Currently selected unit/global trail pointer (RVA 0x34728c, .data).
extern TrailList *g_igiSelectedTrail;
// Game message handle for MSG_NOPATHAVAIL (RVA 0x318344, .data).
extern void *g_msgNoPathAvail;
}

static inline int FindFreeGlobalTrail(int team)
{
    int i = 0;
    TrailList *globalTrails = g_teamData[team].globalTrails;
    for (; i < TACTICS_GLOBALTRAILS; ++i) {
        if (!provisional_sub_56630(&globalTrails[i], 0, 0, 0, 0)) {
            return i;
        }
    }
    return -1;
}

extern "C" void __fastcall IgiEvnt_OnTrailGlobalButton(int event)
{
    if (IgiEvnt_HandleButtonEvent(0x40, event, 0) == 1) {
        TrailList *trail;

        if (provisional_sub_56630(&g_igiPendingTrail, 0, 0, 0, 0)) {
            trail = &g_igiPendingTrail;
        } else {
            trail = (g_igiSelectedTrailIndex == -1) ? g_igiSelectedTrail : 0;
        }

        if (trail && trail->head) {
            if (g_igiSelectedTrailIndex != -1) {
                Orders_QueueGlobalTrailWaypoints(g_viewTeam,
                                                 g_igiSelectedGlobalTrailNum,
                                                 trail);
                g_igiSelectedWaypoint = 0;
                provisional_sub_56590(&g_igiPendingTrail);
            } else {
                int slot = FindFreeGlobalTrail(g_viewTeam);

                if (slot != -1) {
                    char trailName[256];
                    sprintf(trailName, g_igiGlobalTrailNameFormat,
                            g_igiGlobalTrailSeqNum++);
                    Slist_AddItem(g_igiTrailListBox, -3, trailName, 0, slot,
                                  zones[0x42].rx - zones[0x42].lx + 1);
                    Orders_QueueGlobalTrailWaypoints(g_viewTeam, slot, trail);

                    ListBox_SetSelectedIndex(g_igiTrailListBox, 0);
                    g_igiSelectedTrailIndex = ListBox_GetSelectedItem(
                        g_igiTrailListBox, 0, 0, &g_igiSelectedGlobalTrailNum);
                    if (g_igiSelectedTrailIndex == -1) {
                        strcpy(g_igiTrailNameBuf, g_igiDefaultTrailName);
                    } else {
                        char *selectedTrailName;
                        if (ListBox_GetSelectedItem(g_igiTrailListBox,
                                                    &selectedTrailName,
                                                    0, 0) != -1) {
                            strcpy(g_igiTrailNameBuf, selectedTrailName);
                        }
                    }

                    IgiZone_Invalidate(0x42);
                    g_igiSelectedWaypoint = 0;
                    provisional_sub_56590(&g_igiPendingTrail);
                }
            }
        } else {
            Gamemsg_Play(g_msgNoPathAvail);
        }

        IgiEvnt_SetMode(0);
    }
}
