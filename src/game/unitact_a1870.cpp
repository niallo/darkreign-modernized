// Independent reconstruction of GOG 2.1.0.46 decoded DKREIGN.EXE
// RVA [0xa1870, 0xa1948) (216 bytes), provisional queue symbol
// provisional_sub_a1870.
//
// Callers (0xa1c7d, 0xa24d5, 0xa2584, 0xc9f21) pass unit in ECX with no stack
// arguments and test EAX as a boolean return; plain RET at 0xa193f and 0xa1947
// confirms a single-argument __fastcall free function returning int.
//
// Semantics: ejects an infiltrating unit from the building referenced by
// unit+0x60 (`BuildId`). Searches within radius 4 around the saved entry tile
// (unit+0x78, unit+0x7c) for a free passable tile; if found, places the unit
// back on the map, resets/advances its order, clears the building's per-team
// infiltrator slot (building+0x98 + teamIndex*8) and infiltrated flag
// (building+0x150), decrements the corresponding team spy/infiltration counter
// based on building->type+0x278 (kind 2 -> provisional_Team_001de0; kind 1 ->
// g_teamData[unit->teamIndex].values44[building->teamIndex] plus relation
// refreshes), and returns 1. Returns 0 if the building no longer resolves or
// no free tile is available.
//
// Original routine name remains unknown; semantic name
// UnitAct_ExitInfiltratedBuilding follows UnitAct conventions.

#include "building_id.h"
#include "team_data.h"
#include "unit_id_handle.h"

namespace {
struct InfiltratedBuildingType {
    unsigned char unknown00[0x278];
    int specialKind; // +0x278 (1: radar/intel building, 2: resource/spy building)
};

struct InfiltratedBuilding {
    InfiltratedBuildingType *type; // +0x00
    unsigned char unknown04[0x4c]; // +0x04..+0x4f
    int teamIndex;                 // +0x50
    unsigned char unknown54[0x44]; // +0x54..+0x97
    UnitId infiltrators[9];        // +0x98..+0xdf
    unsigned char unknownE0[0x70]; // +0xe0..+0x14f
    unsigned char infiltratedFlag; // +0x150
};

struct InfiltratingUnit {
    unsigned char unknown00[0x10]; // +0x00..+0x0f
    unsigned char teamIndex;       // +0x10
    unsigned char unknown11[0x4f]; // +0x11..+0x5f
    BuildId infiltratedBuilding;   // +0x60..+0x67
    unsigned char unknown68[0x10]; // +0x68..+0x77
    int entryX;                    // +0x78
    int entryY;                    // +0x7c
};
} // namespace

extern "C" {
int __fastcall provisional_sub_6d5f0(InfiltratingUnit *unit, int x, int y,
                                            int *outX, int *outY, int radius);
void __fastcall Unit_SetTilePosition(InfiltratingUnit *unit, int x, int y);
void __fastcall Unit_AddToTile(InfiltratingUnit *unit);
void __fastcall provisional_sub_a0d50(InfiltratingUnit *unit);
void __fastcall provisional_Team_001de0(int sourceTeam, int destinationTeam);
void __fastcall Units_RefreshTeamRelations(int team);
void __fastcall Build_RefreshTeamRelations(int team);

int __fastcall UnitAct_ExitInfiltratedBuilding(InfiltratingUnit *unit) {
    int outX, outY;
    InfiltratedBuilding *building =
        reinterpret_cast<InfiltratedBuilding *>(BuildId_Get(&unit->infiltratedBuilding));
    if (building &&
        provisional_sub_6d5f0(unit, unit->entryX, unit->entryY, &outX, &outY, 4)) {
        Unit_SetTilePosition(unit, outX, outY);
        Unit_AddToTile(unit);
        provisional_sub_a0d50(unit);
        UnitId_Clear(&building->infiltrators[unit->teamIndex]);
        building->infiltratedFlag = 0;
        if (building->type->specialKind == 2) {
            provisional_Team_001de0(unit->teamIndex, building->teamIndex);
        }
        if (building->type->specialKind == 1) {
            --g_teamData[unit->teamIndex].values44[building->teamIndex];
            Units_RefreshTeamRelations(building->teamIndex);
            Build_RefreshTeamRelations(building->teamIndex);
        }
        return 1;
    }
    return 0;
}
}
