#pragma once

#include "dr_types.h"
#include "building_id.h"
#include "building_id.h"

struct Squad;
struct Trail;
struct UnitType;
struct UnitPart;

// Reconciled full SquadMember / Unit layout (0x21c bytes, matching include/unit.h)
// promoting proven visibility, behavior, trail, and building-ref fields
// without perturbing VC4.2 symbol-table hashes in legacy include/unit.h callers.
struct SquadMember {
    UnitType *type;                                   // +0x00
    int id;                                           // +0x04

    int field08;                                      // +0x08

    int moveLevel;                                    // +0x0c

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[4];
#endif
    unsigned char teamIndex;                          // +0x10
    unsigned char unknown11[7];                       // +0x11..+0x17

    unsigned flags;                                   // +0x18
    unsigned char unknown1c[0x24 - 0x1c];             // +0x1c..+0x23


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_36_1[4];
#endif
    unsigned char visibleToTeam[9];                   // +0x24..+0x2c
    unsigned char unknown2d[0x36 - 0x2d];             // +0x2d..+0x35
    unsigned char displayTeamForViewer[9];            // +0x36..+0x3e
    unsigned char unknown3f[0x54 - 0x3f];             // +0x3f..+0x53
    Trail *trail;                                     // +0x54


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_8[8];
#endif
    int order;                                        // +0x58
    unsigned orderTick;                               // +0x5c


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_100_2[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_10[4];
#endif
    int destinationX;                                 // +0x60

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_100_11[4];
#endif
    int destinationY;                                 // +0x64


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_104_3[4];
#endif
    unsigned moveRequest;                             // +0x68


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_108_4[4];
#endif
    unsigned field6c;                                 // +0x6c
    union {
        unsigned char unknown70[0xc8 - 0x70];         // +0x70..+0xc7
        struct {
            struct TrailWaypoint *trailWaypoint;      // +0x70
            unsigned char unknown74[0x90 - 0x74];     // +0x74..+0x8f
            unsigned char pendingOrder[56];           // +0x90..+0xc7
        };
    };
    unsigned char unknownc8[0xd4 - 0xc8];             // +0xc8..+0xd3


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_212_5[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_212_9[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_212_12[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_212_14[4];
#endif
    int tenacity;
    int autonomy;
    int selfPreservation;         // +0xd4, +0xd8, +0xdc
    int health;                                       // +0xe0
    unsigned char unknowne4[0x100 - 0xe4];            // +0xe4..+0xff


#ifdef DR_PORT_LP64
    // The full-width alternate type pointer occupies bytes 328..335.
    unsigned char _dr_lp64_align_256_6[8];
#endif
    int specialMode;                                  // +0x100
    unsigned char unknown104[0x12c - 0x104];          // +0x104..+0x12b

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_13[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_19[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_22[8];
#endif
    int x;
    int y;                                         // +0x12c, +0x130
    unsigned char unknown134[0x168 - 0x134];          // +0x134..+0x167


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_360_7[4];
#endif
    BuildId sourceBuilding;

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_368_16[8];
#endif
    BuildId destinationBuilding;      // +0x168, +0x170
    unsigned char unknown178[0x188 - 0x178];          // +0x178..+0x187
    unsigned motionState;                             // +0x188
    int pendingAction;                                // +0x18c
    unsigned char unknown190[4];                      // +0x190..+0x193

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_404_17[4];
#endif
    unsigned pendingDelayOrX;                         // +0x194
    int pendingY;                                     // +0x198
    unsigned pendingMoveRequest;                      // +0x19c
    unsigned char unknown1a0[0x1bc - 0x1a0];          // +0x1a0..+0x1bb
    unsigned activeMoveRequest;                       // +0x1bc
    int moveDestinationX;
    int moveDestinationY;           // +0x1c0, +0x1c4
    unsigned char unknown1c8[0x1e4 - 0x1c8];          // +0x1c8..+0x1e3

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_484_15[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_484_21[4];
#endif
    unsigned waitUntil;                               // +0x1e4
    unsigned char unknown1e8[4];                      // +0x1e8..+0x1eb

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_492_18[4];
#endif
    Squad *squad;                                     // +0x1ec
    int travelEstimate;                               // +0x1f0
    unsigned char unknown1f4[0x218 - 0x1f4];          // +0x1f4..+0x217

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_20[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_23[8];
#endif
    UnitPart *parts;                                  // +0x218
};

typedef SquadMember Unit;
DR_I386_SIZE_CHECK(DrSquadMemberFullSizeCheck, sizeof(SquadMember) == 0x21c);

extern "C" {
unsigned char __fastcall SquadMember_CanShootFlyers(SquadMember *member);
unsigned char __fastcall SquadMember_CanShootGround(SquadMember *member);
}
