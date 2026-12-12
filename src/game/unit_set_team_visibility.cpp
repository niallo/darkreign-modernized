// GOG 2.1.0.46 DKREIGN.EXE (decoded sha256
// c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA 0x707f0 (VA 0x4707f0), 24 bytes, profile vc42-squad.
// Existing binding: @Unit_SetTeamVisibility@12.
//
// Updates a unit's visibility state for a given team index: when visible != 0,
// latches unit->everVisibleToTeam[team] = 1 (+0x2d), and always records
// unit->visibleToTeam[team] = (unsigned char)visible (+0x24).
// Called at RVA 0x17e6c from Unit_UpdateTeamVisibility (RVA 0x17dc0).

#include "unit_state.h"

extern "C" void __fastcall Unit_SetTeamVisibility(SquadMember *unit, int team, int Fog_IsTileRectVisible) {
    if (Fog_IsTileRectVisible) {
        unit->everVisibleToTeam[team] = 1;
    }
    unit->visibleToTeam[team] = static_cast<unsigned char>(Fog_IsTileRectVisible);
}
