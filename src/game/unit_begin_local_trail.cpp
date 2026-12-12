// Retail RVA 0xa1e00 [0xa1e00, 0xa1e3f) (63 B)
// Source unit: Unit order/trail startup (related to Unit_AssignTransport)
// Symbol: @Unit_BeginLocalTrail@8 (Unit_BeginLocalTrail)

#include "trail.h"

struct TrailOrderUnit {
    unsigned char unknownPrefix[0x54]; // +0x00..+0x53



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_84_0[8];
#endif
    TrailList *localTrail;             // +0x54


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_3[8];
#endif
    int order;                         // +0x58
    unsigned orderTick;                // +0x5c

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_4[8];
#endif
    unsigned char orderActive;         // +0x60
    unsigned char pad61[3];            // +0x61..+0x63


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_100_1[4];
#endif
    int trailState;                    // +0x64


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_104_2[4];
#endif
    int trailMode;                     // +0x68

    TrailList *orderTrail;             // +0x6c
    TrailWaypoint *orderWaypoint;      // +0x70
};

extern "C" {

extern unsigned g_gameTick; // RVA 0x3275bc

void __fastcall Unit_StopMotion(TrailOrderUnit *unit); // RVA 0x42430

void __fastcall Unit_BeginLocalTrail(TrailOrderUnit *unit, int mode)
{
    unit->order = 9;
    unit->trailState = 0;
    unit->trailMode = mode;
    unit->orderTrail = unit->localTrail;
    unit->orderWaypoint = provisional_sub_56630(unit->localTrail, 0, 0, 0, 0);
    unit->orderActive = 1;
    Unit_StopMotion(unit);
    unit->orderTick = g_gameTick;
}

}
