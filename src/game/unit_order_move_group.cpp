#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA [0xa6a70, 0xa6d04) (660 bytes).
// Previously queued as provisional_sub_a6a70. Descriptive name, not original.
// Processes the Saboteur Power Spike unit order: approaches the target
// building's nearest footprint tile, channels the Power Spike animation and
// timer, then disables power across all buildings owned by the target team
// (cancelling in-progress unit production with AI notification or human
// credit refund) and plays the local/attacker Power Spike game messages.

#include <stddef.h>

struct PowerSpikeUnitType {
    unsigned char unknown00[0x1a8];
    unsigned short cost;              // +0x1a8
    unsigned char unknown1aa[0xdf0 - 0x1aa];
    int powerSpikeTime;               // +0xdf0
    int powerSpikeAnimSection;        // +0xdf4
    int powerSpikeCooldown;           // +0xdf8
    int powerSpikeDisableTime;        // +0xdfc
    unsigned char unknownE00[0xfa2 - 0xe00];
    unsigned short prereqId;          // +0xfa2
};

struct PowerSpikeBuildingType;
struct PowerSpikePartView;

struct PowerSpikeBuilding {
    PowerSpikeBuildingType *type;         // +0x00
    unsigned char unknown04[0x40 - 0x04];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_64_0[56];
#endif
    PowerSpikeUnitType *producingUnitType; // +0x40
    unsigned char unknown44[0x50 - 0x44];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_1[4];
#endif
    int team;                             // +0x50
    int state;                            // +0x54
    unsigned char unknown58[0x64 - 0x58];
    int pendingCost;                      // +0x64
    unsigned char unknown68[0x70 - 0x68];
    int tileX;                            // +0x70
    int tileY;                            // +0x74
};

struct PowerSpikeBuildId {
    PowerSpikeBuilding *building;
    int id;
};

struct PowerSpikeBuildIterator {
    unsigned storage[16];
};

struct PowerSpikeUnit {
    PowerSpikeUnitType *type;         // +0x00
    unsigned char unknown04[0x0c - 0x04];
    int moveState;                    // +0x0c

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[4];
#endif
    unsigned char teamIndex;          // +0x10
    unsigned char unknown11[0x60 - 0x11];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_1[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_6[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_10[8];
#endif
    PowerSpikeBuildId target;         // +0x60
    int channelTimer;                 // +0x68


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_108_2[4];
#endif
    int approachRetries;              // +0x6c
    unsigned char unknown70[0x12c - 0x70];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_3[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_7[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_11[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_12[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_15[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_18[8];
#endif
    int tileX;                        // +0x12c
    int tileY;                        // +0x130
    unsigned char unknown134[0x218 - 0x134];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_4[20];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_8[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_13[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_14[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_16[8];
#endif
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_fix2_536[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_19[8];
#endif
    PowerSpikePartView *partView;     // +0x218
    unsigned char unknown21c[0x2d8 - 0x21c];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_728_5[20];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_728_9[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_728_17[8];
#endif
    int powerSpikeCooldown;           // +0x2d8
};

struct PowerSpikeTeamData {
    int type;                         // +0x00 (1 = human, 2 = AI)
    unsigned char unknown04[0x8c - 0x04];
    int funds;                        // +0x8c
#ifdef DR_PORT_LP64
    unsigned char unknown90[892 - 0x90];
    int powerSpikeDisableTimer;       // +0x26c (LP64: 892)
    int expansionPermission;          // +0x270 (LP64: 896)
    int pad_tail;                     // -> 904
#else
    unsigned char unknown90[0x26c - 0x90];
    int powerSpikeDisableTimer;       // +0x26c (0x36140c for team 0)
    int expansionPermission;          // +0x270
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(PowerSpikeTeamData) == 904, "PowerSpikeTeamData LP64 stride");
#endif

DR_I386_SIZE_CHECK(CheckUnitTypeCost, offsetof(PowerSpikeUnitType, cost) == 0x1a8);
DR_I386_SIZE_CHECK(CheckUnitTypeTime, offsetof(PowerSpikeUnitType, powerSpikeTime) == 0xdf0);
DR_I386_SIZE_CHECK(CheckUnitTypePrereq, offsetof(PowerSpikeUnitType, prereqId) == 0xfa2);
DR_I386_SIZE_CHECK(CheckBuildingTeam, offsetof(PowerSpikeBuilding, team) == 0x50);
DR_I386_SIZE_CHECK(CheckBuildingTileX, offsetof(PowerSpikeBuilding, tileX) == 0x70);
DR_I386_SIZE_CHECK(CheckUnitTarget, offsetof(PowerSpikeUnit, target) == 0x60);
DR_I386_SIZE_CHECK(CheckUnitTileX, offsetof(PowerSpikeUnit, tileX) == 0x12c);
DR_I386_SIZE_CHECK(CheckUnitPartView, offsetof(PowerSpikeUnit, partView) == 0x218);
DR_I386_SIZE_CHECK(CheckUnitCooldown, offsetof(PowerSpikeUnit, powerSpikeCooldown) == 0x2d8);
DR_I386_SIZE_CHECK(CheckTeamFunds, offsetof(PowerSpikeTeamData, funds) == 0x8c);
DR_I386_SIZE_CHECK(CheckTeamPsTimer, offsetof(PowerSpikeTeamData, powerSpikeDisableTimer) == 0x26c);
DR_I386_SIZE_CHECK(CheckTeamStride, sizeof(PowerSpikeTeamData) == 0x274);

extern "C" {
PowerSpikeBuilding *__fastcall BuildId_Get(PowerSpikeBuildId *id);                           // RVA 0x64160
void __fastcall provisional_sub_a0d50(PowerSpikeUnit *unit);                              // RVA 0xa0d50
void __fastcall Part_RestartDefaultAnim(PowerSpikePartView *partView);                               // RVA 0x68e10
void __fastcall BuildTeamIterator_Start(PowerSpikeBuildIterator *iterator, int team, int relationshipMask); // RVA 0x6bf30
PowerSpikeBuilding *__fastcall BuildTeamIterator_Next(PowerSpikeBuildIterator *iterator);    // RVA 0x6c0a0
void __fastcall Build_RestorePower(PowerSpikeBuilding *building);                            // RVA 0xcd9e0
void __fastcall Build_DisablePower(PowerSpikeBuilding *building);                            // RVA 0xcd670
void __fastcall Aibuild_CompletePendingUnit(int team, int prereqId);                         // RVA 0x4a4f0
int __fastcall Gamemsg_Play(void *message);                                                  // RVA 0x63940
int __fastcall Effect_PlayAt(void *message, int tileX, int tileY);                          // RVA 0x639c0
int __fastcall Unit_IsStopped(PowerSpikeUnit *unit);                                         // RVA 0x42490
int __fastcall Build_FindNearestFootprintTile(
    PowerSpikeBuildingType *buildingType, int buildingX, int buildingY,
    PowerSpikeUnit *unit, int unitX, int unitY, int allowOccupied, int maxDist,
    int *outX, int *outY);                                                                   // RVA 0xcbb90
void __fastcall Unit_StartPartOperation(PowerSpikeUnit *unit, int animSection, int mode);    // RVA 0x704a0
unsigned __fastcall PathRequest_NextId(void);                                                // RVA 0x6cb80
void __fastcall Unit_RequestMove(PowerSpikeUnit *unit, int tileX, int tileY, unsigned requestId); // RVA 0x41d70

extern PowerSpikeTeamData g_teamData[9]; // RVA 0x3611a0 (stride 0x274)
extern int g_viewTeam;                   // RVA 0x34d664
extern void *g_msgPsDetected;            // RVA 0x3183fc
extern void *g_msgPsEnemyPowerDisabled;  // RVA 0x318400
extern void *g_msgPsPowerSystemsOffline; // RVA 0x318404
extern void *g_msgPsPowerDown;           // RVA 0x318408
}

extern "C" void __fastcall UnitAct_ProcessPowerSpike(PowerSpikeUnit *unit) {
    PowerSpikeBuilding *target = BuildId_Get(&unit->target);
    if (!target) {
        if (unit->channelTimer)
            unit->powerSpikeCooldown = unit->type->powerSpikeCooldown;
        else
            unit->powerSpikeCooldown = 0;
        provisional_sub_a0d50(unit);
        return;
    }

    if (unit->channelTimer) {
        if (--unit->channelTimer != 0)
            return;

        Part_RestartDefaultAnim(unit->partView);
        provisional_sub_a0d50(unit);
        unit->powerSpikeCooldown = unit->type->powerSpikeCooldown;

        if (g_teamData[target->team].powerSpikeDisableTimer)
            return;

        PowerSpikeBuildIterator iterator;
        int attackerTeam = unit->teamIndex;
        int targetTeam = target->team;
        BuildTeamIterator_Start(&iterator, targetTeam, 0);

        PowerSpikeBuilding *building;
        while ((building = BuildTeamIterator_Next(&iterator)) != 0) {
            int state = building->state;
            if (state == 11) {
                building->state = 0;
            } else if (state == 10) {
                building->state = 0;
                Build_RestorePower(building);
            } else if (state == 6) {
                int teamType = g_teamData[building->team].type;
                if (teamType == 2) {
                    Aibuild_CompletePendingUnit(building->team, building->producingUnitType->prereqId);
                } else if (teamType == 1) {
                    g_teamData[building->team].funds +=
                        building->producingUnitType->cost - building->pendingCost;
                }
                building->state = 0;
            }

            if (building->state == 0)
                Build_DisablePower(building);
        }

        if (g_viewTeam == targetTeam) {
            Gamemsg_Play(g_msgPsPowerDown);
            Gamemsg_Play(g_msgPsPowerSystemsOffline);
        }
        if (g_viewTeam == attackerTeam)
            Gamemsg_Play(g_msgPsEnemyPowerDisabled);

        g_teamData[target->team].powerSpikeDisableTimer = unit->type->powerSpikeDisableTime;
    } else {
        if (!Unit_IsStopped(unit))
            return;

        int approachX;
        int approachY;
        if (!Build_FindNearestFootprintTile(
                target->type, target->tileX, target->tileY,
                unit, unit->tileX, unit->tileY, 1, -1,
                &approachX, &approachY))
            return;

        if (unit->moveState == 1 && unit->tileX == approachX && unit->tileY == approachY) {
            Unit_StartPartOperation(unit, unit->type->powerSpikeAnimSection, 1);
            Effect_PlayAt(g_msgPsDetected, target->tileX, target->tileY);
            unit->channelTimer = unit->type->powerSpikeTime;
            if (unit->channelTimer < 1)
                unit->channelTimer = 1;
            return;
        }

        if (unit->approachRetries <= 5) {
            unsigned requestId = PathRequest_NextId();
            Unit_RequestMove(unit, approachX, approachY, requestId);
            ++unit->approachRetries;
            return;
        }

        provisional_sub_a0d50(unit);
    }
}
