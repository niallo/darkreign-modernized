#pragma once

#include "dr_types.h"
#include <stddef.h>

// Shared Trail.c waypoint/list layout (GOG 2.1.0.46 DKREIGN.EXE).
// Reconciled across Orders_QueueGlobalTrailWaypoints (0xd1600, src/game_d1600.cpp),
// Trail_Clear (0x56590, src/trail_clear.cpp), Trail_GetHead (0x56630, src/trail_read_head.cpp),
// IgiEvnt_OnTrailGlobalButton (0xb7870), and TeamData::globalTrails[30] (+0x120, RVA 0x3612c0).

enum {
    TACTICS_GLOBALTRAILS = 30
};

struct TrailWaypoint {
    int kind;                // +0x00
    int param;               // +0x04
    int x;                   // +0x08
    int y;                   // +0x0c
    TrailWaypoint *next;     // +0x10
    TrailWaypoint *previous; // +0x14
};

struct TrailList {
    TrailWaypoint *head;     // +0x00
    TrailWaypoint *tail;     // +0x04
};

DR_I386_SIZE_CHECK(DrTrailWaypointSizeCheck, sizeof(TrailWaypoint) == 0x18);
DR_I386_SIZE_CHECK(DrTrailListSizeCheck, sizeof(TrailList) == 0x08);
DR_I386_SIZE_CHECK(DrTrailGlobalArraySizeCheck, sizeof(TrailList) * TACTICS_GLOBALTRAILS == 0xf0);

#ifdef __cplusplus
extern "C" {
#endif
void __fastcall provisional_sub_56590(TrailList *trail); // RVA 0x56590
TrailWaypoint *__fastcall provisional_sub_56630(TrailList *trail, int *outKind,
                                        int *outX, int *outY, int *outGroup); // RVA 0x56630
TrailWaypoint *__fastcall provisional_Trail_GetTail(TrailList *trail, int *, int *, int *, int *);
void __fastcall Orders_QueueGlobalTrailWaypoints(unsigned owner, int trailnum,
                                                 const TrailList *trail); // RVA 0xd1600
#ifdef __cplusplus
}
#endif
