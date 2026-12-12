#include "state_views.h"
// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0xa66c0, 0xa680b) (331 bytes).
// Decoded SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Queue symbol: provisional_sub_a66c0
// Semantic symbol: UnitAct_MoveToBuilding (@UnitAct_MoveToBuilding@4)
// Source unit: Unitact.c
//
// Order handler that moves a unit to its target building's entry tile
// (tileX + assocOffsetX, tileY + assocOffsetY) and, once stopped on ground
// level (moveLevel == 1) at that tile, enters the building if its state
// permits friendly/enemy entry and the building has hold capacity. If the
// building cannot hold the unit, searches for a nearby free tile (offset +4
// in Y, radius 4) and moves there. Retries moving up to 5 times before
// advancing to the follow-up order or idle.

#include "building_full.h"
#include "team.h"
#include "unit.h"

extern "C" {

// Existing claims / bindings:
int __fastcall Unit_IsStopped(SquadMember *unit);                    // RVA 0x42490
Building *__fastcall BuildId_Get(BuildingIdSlot *ref);               // RVA 0x64160
void __fastcall provisional_sub_a0d50(SquadMember *unit);         // RVA 0xa0d50
int __fastcall provisional_sub_6d5f0(
    SquadMember *unit, int x, int y, int *outX, int *outY, int radius); // RVA 0x6d5f0
unsigned __fastcall PathRequest_NextId(void);                        // RVA 0x6cb80
void __fastcall Unit_RequestMove(
    SquadMember *unit, int x, int y, unsigned requestId);            // RVA 0x41d70

// Proposed new bindings:
int __fastcall Build_CanHoldUnit(Building *building, SquadMember *unit);   // RVA 0xc9cf0
void __fastcall Build_AddHeldUnit(Building *building, SquadMember *unit);  // RVA 0xc9d80

}  // extern "C"

extern "C" void __fastcall UnitAct_MoveToBuilding(SquadMember *unit) {
    Building *building;
    int targetX;
    int targetY;
    int freeX;
    int freeY;

    if (!Unit_IsStopped(unit)) {
        return;
    }

    building = BuildId_Get(reinterpret_cast<BuildingIdSlot *>(&unit->destinationX));
    if (building) {
        targetX = building->tileX + building->type->assocOffsetX;
        targetY = building->tileY + building->type->assocOffsetY;

        if (unit->moveLevel == 1 && unit->x == targetX && unit->y == targetY) {
            if (Team_HasMutualRelationship(unit->teamIndex, building->team, 4)) {
                if (!g_buildingStateAllowFriendlyEnter[building->state]) {
                    return;
                }
            } else {
                if (!g_buildingStateAllowEnemyEnter[building->state]) {
                    return;
                }
            }

            provisional_sub_a0d50(unit);
            if (Build_CanHoldUnit(building, unit)) {
                Build_AddHeldUnit(building, unit);
                return;
            }

            if (provisional_sub_6d5f0(unit, targetX, targetY + 4, &freeX, &freeY, 4)) {
                Unit_RequestMove(unit, freeX, freeY, PathRequest_NextId());
            }
            return;
        }

        if (static_cast<int>(unit->moveRequest) <= 5) {
            Unit_RequestMove(unit, targetX, targetY, PathRequest_NextId());
            unit->moveRequest++;
            return;
        }

        provisional_sub_a0d50(unit);
        return;
    }

    provisional_sub_a0d50(unit);
}
