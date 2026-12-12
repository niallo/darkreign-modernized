// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0xa6940, 0xa6a6c) (300 bytes).
// Decoded SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Queue symbol: provisional_sub_a6940
// Semantic symbol: UnitAct_SabotageBuilding (@UnitAct_SabotageBuilding@4)
// Source unit: Unitact.c
//
// Order handler that moves a saboteur unit to the nearest adjacent footprint
// tile of its target building. Once stopped on ground level (moveLevel == 1)
// at that tile, it plays the unit's sabotage part animation and decrements the
// sabotage timer at +0x70. When the timer reaches zero, it advances to the
// follow-up order or idle, plays the building-sabotaged message effect at the
// unit's tile, caps the building's health to at most (maxHealth + 1) >> 1 via
// Build_SetHealth, and restarts the unit's default part animation. If not yet
// at the target tile, it retries moving up to 5 times (counter at +0x74)
// before advancing to the follow-up order or idle.

#include <stddef.h>
#include "building_full.h"

struct UnitPart;

struct SabotageUnitType {
    unsigned char unknown00[0xdec];
    int sabotageAnimSection;                          // +0xdec
};

struct SabotageUnit {
    SabotageUnitType *type;                           // +0x00
    unsigned char unknown04[0x0c - 0x04];
    int moveLevel;                                    // +0x0c
    unsigned char unknown10[0x60 - 0x10];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_0[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_4[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_7[8];
#endif
    BuildingIdSlot targetBuilding;                    // +0x60
    unsigned char unknown68[0x70 - 0x68];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_112_1[8];
#endif
    int sabotageTimer;                                // +0x70
    int moveRetryCount;                               // +0x74
    unsigned char unknown78[0x12c - 0x78];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_2[12];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_5[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_8[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_9[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_12[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_14[8];
#endif
    int x;                                            // +0x12c
    int y;                                            // +0x130
    unsigned char unknown134[0x218 - 0x134];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_3[20];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_6[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_10[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_11[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_13[8];
#endif
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_fix3_536[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_15[8];
#endif
    UnitPart *parts;                                  // +0x218
};

extern "C" {

// Existing claims / bindings:
int __fastcall Unit_IsStopped(SabotageUnit *unit);                         // RVA 0x42490
Building *__fastcall BuildId_Get(BuildingIdSlot *ref);                     // RVA 0x64160
int __fastcall Build_FindNearestFootprintTile(
    BuildingType *definition,
    int buildingTileX,
    int buildingTileY,
    SabotageUnit *unit,
    int fromTileX,
    int fromTileY,
    int adjacentMode,
    int team,
    int *outX,
    int *outY);                                                            // RVA 0xcbb90
void __fastcall Unit_StartPartOperation(
    SabotageUnit *unit, int animSection, int mode);                        // RVA 0x704a0
void __fastcall provisional_sub_a0d50(SabotageUnit *unit);              // RVA 0xa0d50
void __fastcall Effect_PlayAt(void *effect, int x, int y);                 // RVA 0x639c0
void __fastcall Build_SetHealth(Building *building, int health);           // RVA 0xc93d0
unsigned __fastcall PathRequest_NextId(void);                              // RVA 0x6cb80
void __fastcall Unit_RequestMove(
    SabotageUnit *unit, int x, int y, unsigned requestId);                 // RVA 0x41d70

extern void *g_msgBuildingSabotaged;                                       // RVA 0x3183e8

// Proposed semantic binding alias for Parts.c helper at RVA 0x68e10
// (existing placeholder bindings: @callee_68e10@4, @provisional_sub_68e10@4):
void __fastcall Part_RestartDefaultAnim(UnitPart *part);                   // RVA 0x68e10

}  // extern "C"

extern "C" void __fastcall UnitAct_SabotageBuilding(SabotageUnit *unit) {
    Building *building;
    int targetX;
    int targetY;

    if (!Unit_IsStopped(unit)) {
        return;
    }

    building = BuildId_Get(&unit->targetBuilding);
    if (building) {
        if (Build_FindNearestFootprintTile(
                building->type,
                building->tileX,
                building->tileY,
                unit,
                unit->x,
                unit->y,
                1,
                -1,
                &targetX,
                &targetY)) {
            if (unit->moveLevel == 1 && unit->x == targetX && unit->y == targetY) {
                Unit_StartPartOperation(unit, unit->type->sabotageAnimSection, 1);
                if (--unit->sabotageTimer == 0) {
                    int halfHealth;
                    provisional_sub_a0d50(unit);
                    Effect_PlayAt(g_msgBuildingSabotaged, unit->x, unit->y);
                    halfHealth = (building->type->maxHealth + 1) >> 1;
                    if (halfHealth >= building->health) {
                        halfHealth = building->health;
                    }
                    Build_SetHealth(building, halfHealth);
                    Part_RestartDefaultAnim(unit->parts);
                }
                return;
            }

            if (unit->moveRetryCount <= 5) {
                Unit_RequestMove(unit, targetX, targetY, PathRequest_NextId());
                unit->moveRetryCount++;
                return;
            }

            provisional_sub_a0d50(unit);
        }
        return;
    }

    provisional_sub_a0d50(unit);
}
