#pragma once

#include "linklist.h"

struct Squad;
struct MatchProfile;

struct SquadOwner {
    int index;
    unsigned char unknown04[0x30 - 4];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_48_0[40];
#endif
    LinkList squads;
    unsigned char unknown44[4];
    MatchProfile *profile;
};

struct SquadPartner {
    unsigned char unknown00[0x48];
    int assignedAirWeight, assignedGroundWeight;
    int desiredAirWeight, desiredGroundWeight;
    unsigned char unknown58[0x60 - 0x58];
    Squad *squad;
};

struct Squad {
    unsigned char unknown00[4];
    short centerX, centerY;
    LinkList members;
    unsigned char unknown1c[0x10];
    SquadPartner *partner;
    int field30, totalWeight, flyerAttackWeight, groundAttackWeight;
    unsigned char unknown40[8];
    SquadOwner *owner;
};

struct SquadMatchEntry {
    Squad *squad;
    unsigned char unknown04[4];
    SquadPartner *partner;
    unsigned char unknown0c[0x14];
    int onSelectedList;
};

extern "C" {
Squad *__fastcall Squad_Create(SquadOwner *owner);
void __fastcall SquadMatchEntry_Delete(SquadMatchEntry *entry);
void __fastcall Squad_Delete(Squad *squad);
void __fastcall Squad_Attach(Squad *squad, SquadPartner *partner);
void __fastcall Squad_UpdateCenter(Squad *squad);
}
