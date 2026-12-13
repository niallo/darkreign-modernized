#pragma once

struct Squad;
struct UnitType;
struct UnitPart;
struct Building;

struct UnitBuildId {
    Building *building;
    int id;
};

struct SquadMember {
    UnitType *type;
    int id;
    int field08;
    int moveLevel;

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[4];
#endif
    unsigned char teamIndex;
    unsigned char unknown11[7];
    unsigned flags;
    unsigned char unknown1c[0x24 - 0x1c];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_36_1[4];
#endif
    unsigned char visibleToTeam[9];
    unsigned char unknown2d[0x36 - 0x2d];
    unsigned char displayTeamForViewer[9];
    unsigned char unknown3f[0x54 - 0x3f];
    struct Trail *trail;

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_7[8];
#endif
    int order;
    unsigned orderTick;


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_100_2[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_10[4];
#endif
    // Orders 15 and 16 reuse the first movement argument for a native pointer.
    union {
        int destinationX;
        struct OverlayType *disguiseOverlay;
        UnitType *disguiseUnit;
    };
    int destinationY;


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_104_3[4];
#endif
    unsigned moveRequest;


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_108_4[4];
#endif
    unsigned field6c;
    union {
        unsigned char unknown70[0xc8 - 0x70];
        struct {
            struct TrailWaypoint *trailWaypoint;
            unsigned char unknown74[0x90 - 0x74];
            union {
                int queuedOrderType;
                unsigned char pendingOrder[56];
            };
        };
    };
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_5[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_8[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_12[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_15[4];
#endif
    union {
        unsigned char unknownc8[0xe0 - 0xc8];
        struct {
            unsigned char unknownc8Pad[4];
            int specialOrderFlag;
        };
    };
    int health;
    union {
        unsigned char unknowne4[0x10c - 0xe4];
        struct {
            unsigned char unknowne4Pad[0xfc - 0xe4];
            void *morphUnitType;
            int specialMode;
            int disguiseTeam;
        };
    };

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_6[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_13[4];
#endif
    int fireState;
    unsigned char unknown110[0x12c - 0x110];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_14[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_19[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_22[4];
#endif
    int x;
    int y;
    unsigned char unknown134[8];
    unsigned char fogCoverageStorage[0x168 - 0x13c];
    union {
        unsigned char buildIdStorage[8];
        UnitBuildId sourceBuilding;
    };

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_368_16[4];
#endif
    UnitBuildId destinationBuilding;
    unsigned char unknown178[0x188 - 0x178];
    unsigned motionState;
    int pendingAction;
    unsigned char unknown190[4];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_404_17[4];
#endif
    unsigned pendingDelayOrX;
    int pendingY;
    unsigned pendingMoveRequest;
    unsigned char unknown1a0[0x1bc - 0x1a0];
    unsigned activeMoveRequest;
    int moveDestinationX;
    int moveDestinationY;
    unsigned char unknown1c8[0x1e4 - 0x1c8];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_484_9[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_484_21[4];
#endif
    unsigned waitUntil;
    unsigned char unknown1e8[4];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_492_18[4];
#endif
    Squad *squad;
    int travelEstimate;
    unsigned char unknown1f4[0x218 - 0x1f4];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_20[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_23[4];
#endif
    UnitPart *parts;
};

extern "C" {
unsigned char __fastcall SquadMember_CanShootFlyers(SquadMember *member);
unsigned char __fastcall SquadMember_CanShootGround(SquadMember *member);
}
