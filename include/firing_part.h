#pragma once
#include "projectile.h"
#include "part_type.h"
struct SquadMember;
// Partial PART view shared with Parts.c; unknown storage retains its extent.
struct FiringState {
    int state;
    ProjectileTarget target;
    int frame, weapon, clearAfterShot;
};
struct ShotTimer { int remaining; unsigned next; };
// Partial view of PART, using the asserted state and observed field accesses.
struct FiringPart {
    PartType *type;
    int id;



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_44_1[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_8_0[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_8_4[4];
#endif
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_44_0[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_8_8[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_8_9[4];
#endif
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_fix_44[4];
#endif
    FiringState current, pending;

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_2[4];
#endif
    unsigned char drawInfo[8];
    int frame, animation;
    unsigned char useWeaponAnimation;
    unsigned char unknown61[7];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_104_3[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_104_6[4];
#endif
    int reset, mode, stopFrame;
    unsigned char unknown74[12];
    unsigned direction;
    int unknown84;
    ShotTimer timers[4];
    unsigned char unknownA8[12];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_180_7[4];
#endif
    SquadMember *unit;
};

